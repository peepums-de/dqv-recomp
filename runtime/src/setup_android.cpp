// libdq5.so: JNI for SetupActivity (docs/RELEASE.md 5.1, 5.2), the Android
// side of the first-run setup: the owner's ROM checked and put in place as
// files/dqv.nds with its manifest (files/build.txt), a save brought in as
// files/dqv.sav. The checks are the Windows launcher's (romcheck, saves); the
// files come from the system's file picker as open file descriptors, read to
// their end. The game is not running meanwhile (the setup comes before it, or
// after a restart into it).
#include "romcheck.h"
#include "saves.h"

#include <jni.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>

#include <algorithm>
#include <atomic>
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>
#include <vector>

namespace {

using u8 = uint8_t;
using u64 = uint64_t;

std::string rom_path(const std::string& dir) { return dir + "/dqv.nds"; }
std::string manifest_path(const std::string& dir) { return dir + "/build.txt"; }
std::string save_path(const std::string& dir) { return dir + "/dqv.sav"; }

bool exists(const std::string& p) { return access(p.c_str(), F_OK) == 0; }

struct Stamp {
    u64 size = 0, time = 0;  // bytes; last write in ns since 1970
};

bool stamp(const std::string& path, Stamp& s) {
    struct stat st;
    if (stat(path.c_str(), &st) != 0) return false;
    s.size = static_cast<u64>(st.st_size);
    s.time = static_cast<u64>(st.st_mtim.tv_sec) * 1000000000ull + static_cast<u64>(st.st_mtim.tv_nsec);
    return true;
}

// data into path through path.part and a rename (a cut-off write leaves the old file)
bool replace_file(const std::string& path, const void* data, size_t n) {
    const std::string part = path + ".part";
    FILE* f = fopen(part.c_str(), "wb");
    if (!f) return false;
    bool ok = fwrite(data, 1, n, f) == n;
    ok = fflush(f) == 0 && ok;
    ok = fsync(fileno(f)) == 0 && ok;
    ok = fclose(f) == 0 && ok;
    if (ok && rename(part.c_str(), path.c_str()) == 0) return true;
    unlink(part.c_str());
    return false;
}

// build.txt as the Windows launcher writes it: "sha1 <hex>", "size <bytes>",
// "time <last write of dqv.nds>" (here in ns since 1970)
bool read_manifest(const std::string& dir, std::string& sha1, Stamp& s) {
    FILE* f = fopen(manifest_path(dir).c_str(), "r");
    if (!f) return false;
    char line[256];
    bool have_size = false, have_time = false;
    sha1.clear();
    while (fgets(line, sizeof(line), f)) {
        line[strcspn(line, "\r\n")] = 0;
        char* sp = strchr(line, ' ');
        if (!sp) continue;
        *sp = 0;
        const char* v = sp + 1;
        if (!strcmp(line, "sha1")) sha1 = v;
        else if (!strcmp(line, "size")) s.size = strtoull(v, nullptr, 10), have_size = true;
        else if (!strcmp(line, "time")) s.time = strtoull(v, nullptr, 10), have_time = true;
    }
    fclose(f);
    return !sha1.empty() && have_size && have_time;
}

bool write_manifest(const std::string& dir, const Stamp& s) {
    std::string t = "# Dragon Quest V Recompiled: the ROM the setup checked and copied to dqv.nds.\n"
                    "# Delete this file to have the setup check dqv.nds again.\n";
    t += "sha1 " + std::string(romcheck::ROM_SHA1) + "\n";
    t += "size " + std::to_string(s.size) + "\n";
    t += "time " + std::to_string(s.time) + "\n";
    return replace_file(manifest_path(dir), t.data(), t.size());
}

// dqv.nds is there and is the file the manifest describes
bool rom_ready(const std::string& dir) {
    std::string sha1;
    Stamp m, f;
    return read_manifest(dir, sha1, m) && sha1 == romcheck::ROM_SHA1 && stamp(rom_path(dir), f) &&
           f.size == romcheck::ROM_SIZE && f.size == m.size && f.time == m.time;
}

// The work's progress and phase, polled by the setup's screen
struct Reporter : romcheck::Progress {
    std::atomic<int> value{0};
    std::atomic<bool> cancel{false};
    std::mutex lock;
    std::string text;
    int lo = 0, hi = 1000;
    void range(int a, int b) { lo = a, hi = b; }
    void phase(const char* t) override {
        std::lock_guard<std::mutex> l(lock);
        text = t;
    }
    void progress(int permille) override { value = lo + (hi - lo) * permille / 1000; }
    bool cancelled() override { return cancel; }
};
Reporter g_rep;

std::string str(JNIEnv* env, jstring s) {
    if (!s) return std::string();
    const char* c = env->GetStringUTFChars(s, nullptr);
    std::string r = c;
    env->ReleaseStringUTFChars(s, c);
    return r;
}

jstring jstr(JNIEnv* env, const std::string& s) { return env->NewStringUTF(s.c_str()); }

// The whole of fd into data (closed after); size: its length when known, else -1
bool read_all(int fd, long long size, std::vector<u8>& data, long long limit, std::string& message) {
    data.clear();
    if (size > 0) data.reserve(static_cast<size_t>(size));
    std::vector<u8> chunk(1u << 20);
    bool ok = true;
    for (;;) {
        if (g_rep.cancelled()) {
            ok = false;
            break;
        }
        ssize_t got = read(fd, chunk.data(), chunk.size());
        if (got < 0 && errno == EINTR) continue;
        if (got < 0) {
            message = "Could not read the file.";
            ok = false;
            break;
        }
        if (got == 0) break;
        if (static_cast<long long>(data.size()) + got > limit) {
            message = "TOO_LARGE";
            ok = false;
            break;
        }
        data.insert(data.end(), chunk.data(), chunk.data() + got);
        if (size > 0) g_rep.progress(static_cast<int>(1000 * std::min<long long>(size, data.size()) / size));
    }
    close(fd);
    return ok;
}

}  // namespace

extern "C" {

// "READY" (dqv.nds checked), "UNCHECKED" (a dqv.nds without its manifest: an
// install from before the setup, or a file copied in by hand) or "NONE"
JNIEXPORT jstring JNICALL Java_com_dq5thor_app_SetupActivity_nativeRomState(JNIEnv* env, jclass, jstring jdir) {
    const std::string dir = str(env, jdir);
    return jstr(env, rom_ready(dir) ? "READY" : exists(rom_path(dir)) ? "UNCHECKED" : "NONE");
}

// Checks the file (fd >= 0: from the file picker, closed here; else dir's own
// dqv.nds) and puts the cartridge's image in place as dqv.nds with its
// manifest. "READY\t<note>", "WRONG\t<why>", "FAILED\t<why>" or "CANCELLED\t"
JNIEXPORT jstring JNICALL Java_com_dq5thor_app_SetupActivity_nativeSetupRom(JNIEnv* env, jclass, jint fd, jstring jname,
                                                                            jlong size, jstring jdir) {
    const std::string dir = str(env, jdir), name = str(env, jname), dst = rom_path(dir);
    const bool same = fd < 0;
    g_rep.cancel = false;
    g_rep.value = 0;
    g_rep.range(0, 250);
    g_rep.phase("Reading the file...");
    std::string message;
    std::vector<u8> data;
    int in = same ? open(dst.c_str(), O_RDONLY | O_CLOEXEC) : fd;
    if (in < 0) return jstr(env, "FAILED\tCould not open " + name + ".");
    if (same) {
        struct stat st;
        size = fstat(in, &st) == 0 ? static_cast<jlong>(st.st_size) : -1;
    }
    if (!read_all(in, size, data, 512ll << 20, message)) {
        if (g_rep.cancelled()) return jstr(env, "CANCELLED\t");
        if (message == "TOO_LARGE")
            return jstr(env, "WRONG\tThis is not the Dragon Quest V (Europe) ROM: " + name +
                                 " is larger than any DS game.\n\nPlease choose another file.");
        return jstr(env, "FAILED\t" + message);
    }
    std::string why, note;
    if (romcheck::is_zip(data.data(), data.size())) {
        std::vector<u8> nds;
        g_rep.range(250, 500);
        if (!romcheck::unzip_nds(data.data(), data.size(), nds, why, &g_rep)) {
            if (g_rep.cancelled()) return jstr(env, "CANCELLED\t");
            return jstr(env, "WRONG\t" + why);
        }
        data.swap(nds);
    }
    g_rep.range(0, 1000);
    const romcheck::Outcome r = romcheck::check(data, name, why, note, &g_rep, 500, 800);
    if (r == romcheck::CANCELLED) return jstr(env, "CANCELLED\t");
    if (r != romcheck::READY) {
        if (same) unlink(manifest_path(dir).c_str());
        return jstr(env, "WRONG\t" + why);
    }

    if (!same || !note.empty()) {
        g_rep.phase("Copying the ROM into the game's folder...");
        unlink(manifest_path(dir).c_str());
        const std::string part = dst + ".part";
        int out = open(part.c_str(), O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0644);
        if (out < 0) return jstr(env, "FAILED\tCould not write the game file into the app's folder.");
        const size_t chunk = 1u << 20;
        bool ok = true;
        for (u64 done = 0; ok && done < romcheck::ROM_SIZE; done += chunk) {
            if (g_rep.cancelled()) {
                ok = false;
                break;
            }
            for (size_t put = 0; ok && put < chunk;) {
                ssize_t w = write(out, data.data() + done + put, chunk - put);
                if (w < 0 && errno == EINTR) continue;
                if (w <= 0) {
                    message = errno == ENOSPC ? "There is not enough free space on the device. The game needs 128 MB."
                                              : "Could not write the game file into the app's folder.";
                    ok = false;
                } else {
                    put += static_cast<size_t>(w);
                }
            }
            g_rep.progress(800 + static_cast<int>(200 * (done + chunk) / romcheck::ROM_SIZE));
        }
        if (ok && fsync(out) != 0) {
            message = errno == ENOSPC ? "There is not enough free space on the device. The game needs 128 MB."
                                      : "Could not write the game file into the app's folder.";
            ok = false;
        }
        close(out);
        if (!ok) {
            unlink(part.c_str());
            return jstr(env, g_rep.cancelled() ? std::string("CANCELLED\t") : "FAILED\t" + message);
        }
        if (rename(part.c_str(), dst.c_str()) != 0) {
            unlink(part.c_str());
            return jstr(env, "FAILED\tCould not put the game file in place in the app's folder.");
        }
    }
    Stamp s;
    if (!stamp(dst, s) || !write_manifest(dir, s)) return jstr(env, "FAILED\tCould not write the game's files into the app's folder.");
    g_rep.progress(1000);
    return jstr(env, "READY\t" + note);
}

JNIEXPORT jint JNICALL Java_com_dq5thor_app_SetupActivity_nativeSetupProgress(JNIEnv*, jclass) { return g_rep.value; }

JNIEXPORT jstring JNICALL Java_com_dq5thor_app_SetupActivity_nativeSetupPhase(JNIEnv* env, jclass) {
    std::lock_guard<std::mutex> l(g_rep.lock);
    return jstr(env, g_rep.text);
}

JNIEXPORT void JNICALL Java_com_dq5thor_app_SetupActivity_nativeSetupCancel(JNIEnv*, jclass) { g_rep.cancel = true; }

// "dqv_YYYYMMDD_HHMMSS.sav" for now (local time): an exported save's name
JNIEXPORT jstring JNICALL Java_com_dq5thor_app_SetupActivity_nativeSaveName(JNIEnv* env, jclass) {
    time_t now = time(nullptr);
    struct tm t;
    localtime_r(&now, &t);
    return jstr(env, saves::dated_name(t.tm_year + 1900, t.tm_mon + 1, t.tm_mday, t.tm_hour, t.tm_min, t.tm_sec));
}

// Puts the save read from fd (closed here) in place as dqv.sav, converted
// (runtime/src/saves), the old one kept in saves/. "OK\t<what happened>" or
// "FAILED\t<why>"
JNIEXPORT jstring JNICALL Java_com_dq5thor_app_SetupActivity_nativeImportSave(JNIEnv* env, jclass, jint fd, jstring jname,
                                                                              jstring jdir) {
    const std::string dir = str(env, jdir), name = str(env, jname);
    g_rep.cancel = false;
    std::vector<u8> data;
    std::string message;
    if (!read_all(fd, -1, data, 4ll << 20, message)) {
        if (message == "TOO_LARGE") return jstr(env, "FAILED\t" + name + " is too large to be a save.\n\nNothing was changed.");
        return jstr(env, "FAILED\tCould not read " + name + ". Nothing was changed.");
    }
    std::vector<u8> save;
    std::string kind, why;
    if (!saves::convert(data.data(), data.size(), save, kind, why)) return jstr(env, "FAILED\t" + why + "\n\nNothing was changed.");

    const std::string dst = save_path(dir);
    std::string kept;
    if (exists(dst)) {
        const std::string folder = dir + "/saves";
        mkdir(folder.c_str(), 0755);
        time_t now = time(nullptr);
        struct tm t;
        localtime_r(&now, &t);
        std::string base = saves::dated_name(t.tm_year + 1900, t.tm_mon + 1, t.tm_mday, t.tm_hour, t.tm_min, t.tm_sec);
        base.resize(base.size() - 4);  // (".sav")
        kept = base + ".sav";
        for (int n = 2; exists(folder + "/" + kept); n++) kept = base + "_" + std::to_string(n) + ".sav";
        std::vector<u8> old;
        int o = open(dst.c_str(), O_RDONLY | O_CLOEXEC);
        std::string m;
        if (o < 0 || !read_all(o, -1, old, 4ll << 20, m) || !replace_file(folder + "/" + kept, old.data(), old.size()))
            return jstr(env, "FAILED\tCould not keep a copy of your current save, so nothing was changed.");
    }
    if (!replace_file(dst, save.data(), save.size()))
        return jstr(env, "FAILED\tCould not write the save into the app's folder. Your current save is unchanged.");
    message = "Save imported (" + kind + ").";
    if (!kept.empty()) message += " Your previous save was kept as saves/" + kept + " in the app's folder.";
    return jstr(env, "OK\t" + message);
}

}  // extern "C"
