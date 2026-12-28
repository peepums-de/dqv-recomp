// PC host: the DS's ARM7 as the game's SDK sees it over the PXI FIFO (the
// IPC between the two CPUs): the services the ARM9 asks for, done on the PC.
//   tag 5   RTC: the date and time from the PC's local clock
//   tag 6   touch panel: samples from the window's pointer (pcvideo::touch)
//   tag 7   sound: pcarm7_sound (the native sound driver's entry)
//   tag 8   power management: LCD, backlights, LED, the PMIC's registers
//   tag 11  card: the backup memory (the save), dqv.sav in the data folder
//   tag 12  OS (reset), tag 13 cartridge (the GBA slot: empty), tag 14 card pull-out
//   tag 10  wireless (WM): not registered, so the SDK reports it unavailable
// The ARM7 answers later, as on the DS: a reply is queued and the IPC
// receive interrupt requested; the game takes it at the next point it takes
// interrupts (OS_RestoreIRQ, a wait, the frame boundary), never inside
// PC_PxiSend. The ARM7's own share of the system area (its services' ready
// bits, the firmware's touch calibration, the GBA slot's state, the VBlank
// counter) is kept here too.
#include "pc_host.h"
#include "pc_video.h"

#include "pc_plat.h"
#include "rt.h"

#include <cstdlib>
#include <cstring>
#include <deque>
#include <vector>

// the native sound driver's entry: a word the ARM9 sent on the sound tag
// (a command list's address, or 0: process the commands now)
void pcarm7_sound(u32 data, bool err);

namespace pcarm7 {
namespace {

constexpr u32 REG_IF = 0x04000214;
constexpr u32 IRQ_IPC_RECV = 1u << 18;

enum : u32 {
    TAG_RTC = 5,
    TAG_TP = 6,
    TAG_SOUND = 7,
    TAG_PM = 8,
    TAG_WM = 10,
    TAG_CARD = 11,
    TAG_OS = 12,
    TAG_CTRDG = 13,
    TAG_PULLOUT = 14,
};

// the tags whose ARM7 side is registered (PXI_IsCallbackReady(tag, PXI_PROC_ARM7))
constexpr u32 READY_TAGS = (1u << TAG_RTC) | (1u << TAG_TP) | (1u << TAG_SOUND) | (1u << TAG_PM) | (1u << TAG_CARD) |
                           (1u << TAG_OS) | (1u << TAG_CTRDG);
constexpr u32 PXI_READY_ARM7 = 0x027FFC00 + 0x38C;

std::deque<u32> g_recv;
u64 g_frame;

int g_logged;
#define ARM7_LOG(...)                  \
    do {                               \
        if (g_logged < 400) {          \
            g_logged++;                \
            pc_log("ARM7: " __VA_ARGS__); \
        }                              \
    } while (0)

// DS memory the ARM9 hands over by address: main RAM, DTCM, the system area
bool ram_ok(u32 addr, u32 len) {
    u64 end = static_cast<u64>(addr) + len;
    if (addr >= pcmem::MAIN && end <= pcmem::MAIN + pcmem::MAIN_SIZE) return true;
    if (addr >= pcmem::DTCM && end <= pcmem::DTCM + 0x4000) return true;
    if (addr >= pcmem::SYS && end <= pcmem::SYS + 0x10000) return true;
    return false;
}

// the SPI services' words (touch panel, PM): a command's first word has the
// start bit, its last the end bit; the index counts the words, data bits 0-15
constexpr u32 SPI_START = 0x02000000, SPI_END = 0x01000000;

// ------------------------------------------------------------------ RTC
// The ARM9 sends (command << 8); the ARM7 reads or writes the clock through
// the raw buffer in the system area and answers (command << 8) | result.
constexpr u32 RTC_RAW = 0x027FFDE8;  // date word, time word (or status1/status2, alarm)
u16 g_rtc_status2;
u32 g_rtc_alarm[2];

u32 bcd(u32 v) { return ((v / 10) % 10) << 4 | (v % 10); }

// the clock in the RTC's registers' format (BCD; 24-hour mode with the PM flag)
void rtc_now(u32& date, u32& time) {
    pcplat::LocalTime t = pcplat::local_time();
    u32 year = t.year >= 2000 ? t.year - 2000u : 0u;
    if (year > 99) year = 99;
    date = bcd(year) | bcd(t.month) << 8 | bcd(t.day) << 16 | (t.wday & 7u) << 24;
    time = bcd(t.hour) | (t.hour >= 12 ? 0x40u : 0u) | bcd(t.minute) << 8 | bcd(t.second) << 16;
}

void rtc(u32 data) {
    u32 cmd = (data >> 8) & 0x7F, result = 0, date, time;
    switch (cmd) {
    case 0x00:  // reset
    case 0x01:  // hour format
        break;
    case 0x10:  // date and time
        rtc_now(date, time);
        pcmem::at<u32>(RTC_RAW) = date;
        pcmem::at<u32>(RTC_RAW + 4) = time;
        break;
    case 0x11:  // date
        rtc_now(date, time);
        pcmem::at<u32>(RTC_RAW) = date;
        break;
    case 0x12:  // time
        rtc_now(date, time);
        pcmem::at<u32>(RTC_RAW + 4) = time;
        break;
    case 0x13:  // pulse
    case 0x18:  // clock adjust
    case 0x19:  // free register
        pcmem::at<u32>(RTC_RAW + 4) = 0;
        break;
    case 0x14:  // alarm 1, 2
    case 0x15:
        pcmem::at<u32>(RTC_RAW + 4) = g_rtc_alarm[cmd - 0x14];
        break;
    case 0x16:  // status 1: 24-hour mode
        pcmem::at<u16>(RTC_RAW) = 0x02;
        break;
    case 0x17:  // status 2
        pcmem::at<u16>(RTC_RAW + 2) = g_rtc_status2;
        break;
    case 0x20:  // the game sets the clock: the PC's stays
    case 0x21:
    case 0x22:
        ARM7_LOG("RTC: the game set the clock (command %02x), ignored", cmd);
        break;
    case 0x24:
    case 0x25:
        g_rtc_alarm[cmd - 0x24] = pcmem::at<u32>(RTC_RAW + 4);
        break;
    case 0x27:
        g_rtc_status2 = pcmem::at<u16>(RTC_RAW + 2);
        break;
    case 0x23:
    case 0x26:
    case 0x28:
    case 0x29:
        break;
    default:
        ARM7_LOG("RTC: unknown command %02x", cmd);
        result = 1;  // RTC_PXI_RESULT_INVALID_COMMAND
        break;
    }
    post(TAG_RTC, cmd << 8 | result);
}

// ----------------------------------------------------------- touch panel
// A sample is written to the system area (0x027FFFAA: x 12 bits, y 12 bits,
// touch, validity) and the command answered. Raw values are 16 x the pixel:
// the firmware calibration set in PC_PxiStart maps them back exactly.
constexpr u32 TP_RAW = 0x027FFFAA;
constexpr u32 TP_SCALE = 16;
u32 g_tp_cmd;

void tp_sample() {
    int x, y;
    u32 raw = 0;
    if (pcvideo::touch(x, y)) {
        x = x < 0 ? 0 : x > 255 ? 255 : x;
        y = y < 0 ? 0 : y > 191 ? 191 : y;
        raw = static_cast<u32>(x) * TP_SCALE | (static_cast<u32>(y) * TP_SCALE) << 12 | 1u << 24;
    }
    pcmem::at<u16>(TP_RAW) = static_cast<u16>(raw);
    pcmem::at<u16>(TP_RAW + 2) = static_cast<u16>(raw >> 16);
}

void tp(u32 data) {
    if (data & SPI_START) g_tp_cmd = (data >> 8) & 0x7F;
    if (!(data & SPI_END)) return;
    u32 cmd = g_tp_cmd, result = 0;
    switch (cmd) {
    case 0:  // one sample now
        tp_sample();
        break;
    case 1:  // auto sampling on/off, stability: the SDK DQV links never asks for them
    case 2:
    case 3:
        ARM7_LOG("touch panel: command %u (auto sampling not done)", cmd);
        break;
    default:
        ARM7_LOG("touch panel: unknown command %u", cmd);
        result = 3;  // SPI_PXI_RESULT_ILLEGAL_STATUS (an error, not a terminate)
        break;
    }
    post(TAG_TP, SPI_END | cmd << 8 | result);
}

// ------------------------------------------------------------------- PM
// Commands: 0x60 sleep start, 0x61 sleep (trigger, keys), 0x63 utility
// (LCD, backlights, LED, sound amp, power off), 0x64 write a PMIC register,
// 0x65 read one (answered as 0x70 + register, the value in the low byte).
u32 g_pm_cmd, g_pm_param, g_pm_value;
// PMIC registers: 0 control (bit 0 sound amp, 2 bottom backlight, 3 top
// backlight, 4-5 LED, 6 power off), 1 battery (bit 0: low), 2 amp gain, 3-4
u8 g_pmic[5] = {0x0D, 0x00, 0x00, 0x00, 0x00};

void pm_utility(u32 u) {
    switch (u) {
    case 1:  // LED patterns
    case 2:
    case 3:
        break;
    case 4: g_pmic[0] |= 0x04; break;   // bottom backlight on
    case 5: g_pmic[0] &= ~0x04; break;  // off
    case 6: g_pmic[0] |= 0x08; break;   // top backlight on
    case 7: g_pmic[0] &= ~0x08; break;  // off
    case 8: g_pmic[0] |= 0x01; break;   // sound amp on
    case 9: g_pmic[0] &= ~0x01; break;  // off
    case 14:
        ARM7_LOG("PM: the game asked to power off (ignored)");
        break;
    default:
        ARM7_LOG("PM: utility %u", u);
        break;
    }
}

void pm(u32 data) {
    u32 index = (data >> 16) & 0xFF;
    if (data & SPI_START) {
        g_pm_cmd = (data >> 8) & 0x7F;
        g_pm_param = data & 0xFF;
        g_pm_value = 0;
    } else if (index == 1) {
        g_pm_value = data & 0xFFFF;
    }
    if (!(data & SPI_END)) return;
    u32 cmd = g_pm_cmd;
    switch (cmd) {
    case 0x60:  // ready to sleep
        break;
    case 0x61:  // sleep: the PC does not; woken at once (0x62 also releases the PM lock)
        ARM7_LOG("PM: sleep requested (trigger %02x), woken at once", g_pm_param);
        post(TAG_PM, 0x62u << 8);
        return;
    case 0x63:
        pm_utility(g_pm_param << 16 | g_pm_value);
        break;
    case 0x64:
        if (g_pm_param < 5) g_pmic[g_pm_param] = static_cast<u8>(g_pm_value);
        break;
    case 0x65:
        if (g_pm_param < 5) {
            post(TAG_PM, (0x70 + g_pm_param) << 8 | g_pmic[g_pm_param]);
            return;
        }
        ARM7_LOG("PM: read of register %u", g_pm_param);
        break;
    default:
        ARM7_LOG("PM: unknown command %02x", cmd);
        break;
    }
    post(TAG_PM, cmd << 8);
}

// ----------------------------------------------------------------- card
// The backup memory. The ARM9 sends a request number (the first one, INIT,
// followed by the address of its command block, data_0210bf00); the
// request's operands and result are in that block; the answer is the tag
// with the error bit (the SDK's "done"). DQV's backup is a 512 kbit EEPROM
// (CARD_BACKUP_TYPE_EEPROM_512KBITS in src/main/profile/SaveLoad.cpp):
// 64 KB, and dqv.sav is those bytes, nothing more (a raw backup dump).
enum : u32 {
    CARD_REQ_INIT = 0,
    CARD_REQ_ACK,
    CARD_REQ_IDENTIFY,
    CARD_REQ_READ_ID,
    CARD_REQ_READ_ROM,
    CARD_REQ_WRITE_ROM,
    CARD_REQ_READ_BACKUP,
    CARD_REQ_WRITE_BACKUP,
    CARD_REQ_PROGRAM_BACKUP,
    CARD_REQ_VERIFY_BACKUP,
    CARD_REQ_ERASE_PAGE_BACKUP,
    CARD_REQ_ERASE_SECTOR_BACKUP,
    CARD_REQ_ERASE_CHIP_BACKUP,
    CARD_REQ_READ_STATUS,
    CARD_REQ_WRITE_STATUS,
    CARD_REQ_ERASE_SUBSECTOR_BACKUP,
};
enum : u32 {
    CARD_RESULT_SUCCESS = 0,
    CARD_RESULT_FAILURE = 1,
    CARD_RESULT_INVALID_PARAM = 2,
    CARD_RESULT_UNSUPPORTED = 3,
};
// the command block (UnkCardCmd in libs/NitroSDK/src/card/card_internal.h)
constexpr u32 CMD_RESULT = 0x00, CMD_TYPE = 0x04, CMD_SRC = 0x0C, CMD_DST = 0x10, CMD_LEN = 0x14,
              CMD_TOTAL = 0x18, CMD_CAPS = 0x58;
constexpr u32 SAVE_SIZE = 0x10000;  // EEPROM 512 kbit

u32 g_card_cmd;           // the command block's address (from INIT)
bool g_card_wait_cmd;     // INIT received: its next word is the address
std::vector<u8> g_save;   // the backup memory
u32 g_save_size = SAVE_SIZE;  // the device's size (the game's identify)
bool g_save_dirty;
u64 g_save_dirty_frame;
int g_save_failed;         // tries in a row that could not write it
u64 g_save_retry_at;       // the next try while no frames run (pcplat::ticks)
u64 g_save_first_frame;    // the first write not in the file yet
std::wstring g_save_path;

bool save_flush();  // false: it could not be written
}  // namespace
}  // namespace pcarm7

void pc_quit(int code) {
    // (a program that holds the file for a moment: a second's patience, then the player is asked)
    for (int tries = 1; !pcarm7::save_flush(); tries++) {
        if (tries % 5) pcplat::sleep_ms(200);
        else if (!pcplat::ask_save_again()) break;
    }
    pcplat::exit_process(code);
}

namespace pcarm7 {
namespace {
// The player is told from the second failure on (a second later: a backup
// program's short look at the file needs no words), again every ten seconds
bool save_flush() {
    if (!g_save_dirty || g_save_path.empty()) return true;
    if (pcplat::write_file(g_save_path, g_save)) {
        g_save_dirty = false;
        pc_log("ARM7: save written (%u bytes; the game wrote it in frames %llu to %llu)", static_cast<u32>(g_save.size()),
               static_cast<unsigned long long>(g_save_first_frame), static_cast<unsigned long long>(g_save_dirty_frame));
        if (g_save_failed > 1) party::post_result("Your save is written now");
        g_save_failed = 0;
        return true;
    }
    if (!g_save_failed) pc_log("ARM7: could not write the save, retrying");
    if (g_save_failed++ % 10 == 1) party::post_result("Your save could not be written! Do not close the game: it keeps trying");
    g_save_retry_at = pcplat::ticks() + pcplat::ticks_per_second();
    return false;
}

void backup_changed();

void save_load() {
    g_save_path = pc_data_dir() + L"/dqv.sav";
    pcplat::Read r = pcplat::read_file_or_why(g_save_path, g_save);
    // there, but not readable: another program may hold it for a moment (3 s). Never taken
    // for "no save": the blank one written then would replace the player's
    for (int i = 0; r == pcplat::Read::FAILED && i < 15; i++) {
        pcplat::sleep_ms(200);
        r = pcplat::read_file_or_why(g_save_path, g_save);
    }
    if (r == pcplat::Read::FAILED) {
        g_save_path.clear();  // (nothing is written from here on)
        pc_stop("Your save is there, but it could not be read, so the game did not start. Your save was not changed.\n\n"
                "Another program may be using dqv.sav, such as a backup program or a save editor. Close that program "
                "or restart the device, then start the game again.");
    }
    if (r == pcplat::Read::OK) {
        pc_log("ARM7: save loaded (%u bytes)", static_cast<u32>(g_save.size()));
        if (g_save.size() != SAVE_SIZE) pc_log("ARM7: the save is not %u bytes; kept as it is", SAVE_SIZE);
        if (g_save.size() < SAVE_SIZE) g_save.resize(SAVE_SIZE, 0xFF);  // (written back only after a game write)
    } else {
        g_save.assign(SAVE_SIZE, 0xFF);  // an erased EEPROM
        backup_changed();
        save_flush();
    }
}

u32 backup_size() {
    u32 n = g_save_size ? g_save_size : static_cast<u32>(g_save.size());
    return n <= g_save.size() ? n : static_cast<u32>(g_save.size());
}

// the device's addresses wrap at its size, as the EEPROM's do
u8& backup_at(u32 offset) { return g_save[offset % backup_size()]; }

void backup_changed() {
    if (!g_save_dirty) g_save_first_frame = g_frame;
    g_save_dirty = true;
    g_save_dirty_frame = g_frame;
}

u32 card_request(u32 req) {
    u32 c = g_card_cmd;
    u32 src = pcmem::at<u32>(c + CMD_SRC), dst = pcmem::at<u32>(c + CMD_DST), len = pcmem::at<u32>(c + CMD_LEN);
    u32 caps = pcmem::at<u32>(c + CMD_CAPS);
    if (req >= CARD_REQ_IDENTIFY && req < 32 && !(caps & (1u << req))) return CARD_RESULT_UNSUPPORTED;
    switch (req) {
    case CARD_REQ_ACK:
        return CARD_RESULT_SUCCESS;
    case CARD_REQ_IDENTIFY: {
        u32 type = pcmem::at<u32>(c + CMD_TYPE), total = pcmem::at<u32>(c + CMD_TOTAL);
        if (type == 0 || total == 0) return CARD_RESULT_UNSUPPORTED;
        if (total != g_save_size) {
            pc_log("ARM7: backup identified as type %06x, %u bytes", type, total);
            if (g_save.size() < total) g_save.resize(total, 0xFF);
        }
        g_save_size = total;
        return CARD_RESULT_SUCCESS;
    }
    case CARD_REQ_READ_ID:
        return CARD_RESULT_SUCCESS;
    case CARD_REQ_READ_BACKUP:
        if (!ram_ok(dst, len)) return CARD_RESULT_INVALID_PARAM;
        for (u32 i = 0; i < len; i++) pcmem::at<u8>(dst + i) = backup_at(src + i);
        return CARD_RESULT_SUCCESS;
    case CARD_REQ_WRITE_BACKUP:    // (flash: erase and program)
    case CARD_REQ_PROGRAM_BACKUP:  // (EEPROM: write)
        if (!ram_ok(src, len)) return CARD_RESULT_INVALID_PARAM;
        for (u32 i = 0; i < len; i++) backup_at(dst + i) = pcmem::at<u8>(src + i);
        if (len) backup_changed();
        return CARD_RESULT_SUCCESS;
    case CARD_REQ_VERIFY_BACKUP:
        if (!ram_ok(src, len)) return CARD_RESULT_INVALID_PARAM;
        for (u32 i = 0; i < len; i++)
            if (backup_at(dst + i) != pcmem::at<u8>(src + i)) return CARD_RESULT_FAILURE;
        return CARD_RESULT_SUCCESS;
    case CARD_REQ_ERASE_PAGE_BACKUP:
    case CARD_REQ_ERASE_SECTOR_BACKUP:
    case CARD_REQ_ERASE_SUBSECTOR_BACKUP:
        for (u32 i = 0; i < len; i++) backup_at(dst + i) = 0xFF;
        if (len) backup_changed();
        return CARD_RESULT_SUCCESS;
    case CARD_REQ_ERASE_CHIP_BACKUP:
        for (u32 i = 0; i < backup_size(); i++) g_save[i] = 0xFF;
        backup_changed();
        return CARD_RESULT_SUCCESS;
    case CARD_REQ_READ_STATUS:  // not busy, not write-protected
        if (ram_ok(dst, 1)) pcmem::at<u8>(dst) = 0;
        return CARD_RESULT_SUCCESS;
    case CARD_REQ_WRITE_STATUS:
        return CARD_RESULT_SUCCESS;
    default:  // the ROM is read on the ARM9's side (card_rom.c)
        ARM7_LOG("card: request %u not done", req);
        return CARD_RESULT_UNSUPPORTED;
    }
}

void card(u32 data) {
    if (g_card_wait_cmd) {
        g_card_wait_cmd = false;
        if (ram_ok(data, 0x60)) {
            g_card_cmd = data;
            pcmem::at<u32>(g_card_cmd + CMD_RESULT) = CARD_RESULT_SUCCESS;
        } else {
            ARM7_LOG("card: command block at %08x not in RAM", data);
        }
        post(TAG_CARD, CARD_REQ_INIT, true);
        return;
    }
    if (data == CARD_REQ_INIT) {
        g_card_wait_cmd = true;
        return;
    }
    if (!g_card_cmd) {
        ARM7_LOG("card: request %u before INIT", data);
        post(TAG_CARD, data, true);
        return;
    }
    pcmem::at<u32>(g_card_cmd + CMD_RESULT) = card_request(data);
    post(TAG_CARD, data, true);
}

// ----------------------------------------------------------- the others

void ctrdg(u32 data) {
    if ((data & 0x3F) == 1) {  // the cartridge header handed over (only with a cartridge)
        post(TAG_CTRDG, 1);
        return;
    }
    ARM7_LOG("cartridge: word %07x", data);
}

}  // namespace

void load_save() { save_load(); }

bool save_pending() { return g_save_dirty && !g_save_failed; }

void save_retry() {
    if (g_save_dirty && g_save_failed && pcplat::ticks() >= g_save_retry_at) save_flush();
}

void init() {
    std::atexit([] { save_flush(); });  // (an exit through exit(); ExitProcess skips it)
}

bool recv(u32& word) {
    if (g_recv.empty()) return false;
    word = g_recv.front();
    g_recv.pop_front();
    return true;
}

// The interrupt is requested, not serviced: the game takes it at its next
// point (the ARM7 answers after the ARM9's send returns, as on the DS)
void post(u32 tag, u32 data, bool err) {
    g_recv.push_back((tag & 0x1F) | (err ? 0x20 : 0) | (data << 6));
    pcmem::reg32(REG_IF) |= IRQ_IPC_RECV;
}

void frame() {
    g_frame++;
    // the VBlank counter the ARM7 keeps (OS_GetVBlankCount, PM's LCD wait)
    pcmem::at<u32>(0x027FFC3C) += 1;
    // the save, once the game's writes have settled
    if (g_save_dirty && g_frame >= g_save_dirty_frame + 3) {
        if (g_save_failed) save_retry();
        else save_flush();
    }
}

}  // namespace pcarm7

// ---------------------------------------------------------------- sound
// The ARM9's sound library sends the address of a list of commands
// (SNDCommand: next, id, arg[4]) and waits for the ARM7 to count it done
// in the shared work's finishCommandTag (snd_command.c, func_0207a818); the
// ARM7's own answers on this tag are alarm callbacks (no | id << 8,
// pcarm7::post(7, ...)). The Thor runtime's native sound driver takes them.

void pcarm7_sound(u32 data, bool err) {
    // the Thor runtime's native sound driver (runtime/src/snd_native.cpp)
    HookFrame f = {};
    f.r[0] = 7;
    f.r[1] = data;
    f.r[2] = err;
    snd::pxi_send(&f);
}

// ------------------------------------------------------------ the FIFO

extern "C" int PC_PxiSend(pc_u32 word) {
    using namespace pcarm7;
    u32 tag = word & 0x1F, data = word >> 6;
    bool err = (word & 0x20) != 0;
    switch (tag) {
    case TAG_RTC: rtc(data); break;
    case TAG_TP: tp(data); break;
    case TAG_SOUND: pcarm7_sound(data, err); break;
    case TAG_PM: pm(data); break;
    case TAG_CARD: card(data); break;
    case TAG_CTRDG: ctrdg(data); break;
    case TAG_OS: ARM7_LOG("OS: word %07x (reset/terminate), ignored", data); break;
    case TAG_PULLOUT: ARM7_LOG("card pull-out: word %07x (shutdown), ignored", data); break;
    default: ARM7_LOG("tag %u: word %07x%s, no service", tag, data, err ? " err" : ""); break;
    }
    return 0;
}

extern "C" int PC_PxiRecv(pc_u32* word) {
    u32 w;
    if (!pcarm7::recv(w)) return 0;
    *word = w;
    return 1;
}

// PXI_Init's handshake: the ARM7 is up and has registered its side of the
// services (the boot cleared the system area before; the ARM9 checks these
// bits before it uses a tag), and its share of the system area is set
extern "C" void PC_PxiStart(void) {
    pcmem::at<u32>(pcarm7::PXI_READY_ARM7) |= pcarm7::READY_TAGS;

    // the firmware's touch calibration (user settings +0x58: raw x1, y1,
    // screen x1, y1, raw x2, y2, screen x2, y2), when there is none: raw = 16 x pixel
    u8* cal = pcmem::ptr(0x027FFC80 + 0x58);
    bool empty = true;
    for (int i = 0; i < 12; i++)
        if (cal[i]) empty = false;
    if (empty) {
        const u32 x1 = 32, y1 = 24, x2 = 224, y2 = 168;
        pcmem::at<u16>(0x027FFC80 + 0x58) = static_cast<u16>(x1 * pcarm7::TP_SCALE);
        pcmem::at<u16>(0x027FFC80 + 0x5A) = static_cast<u16>(y1 * pcarm7::TP_SCALE);
        cal[4] = x1;
        cal[5] = y1;
        pcmem::at<u16>(0x027FFC80 + 0x5E) = static_cast<u16>(x2 * pcarm7::TP_SCALE);
        pcmem::at<u16>(0x027FFC80 + 0x60) = static_cast<u16>(y2 * pcarm7::TP_SCALE);
        cal[10] = x2;
        cal[11] = y2;
    }

    // the GBA slot: nothing inserted (game ID 0xFFFF; 0x027FFC30-0x027FFC3B)
    pcmem::at<u16>(0x027FFC30) = 0xFFFF;
    memset(pcmem::ptr(0x027FFC32), 0, 10);

    // the clock as the ARM7 leaves it at boot
    u32 date, time;
    pcarm7::rtc_now(date, time);
    pcmem::at<u32>(pcarm7::RTC_RAW) = date;
    pcmem::at<u32>(pcarm7::RTC_RAW + 4) = time;
}
