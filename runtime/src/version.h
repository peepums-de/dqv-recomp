// The version and the release switch (docs/RELEASE.md 3.1 and 3.2), shared by
// the Windows and Android builds.
//
// The version is set here only: Settings shows it, the log's first line names
// it, and runtime/build_android.sh reads the three numbers for the APK's
// versionName and versionCode (major * 10000 + minor * 100 + patch).
//
// DQV_RELEASE (tools/configure_pc.py and configure_thor.py --release) leaves
// out what testers use: the Travel list's "Test:" rows, the Thor's debug
// files, the Windows test channel and the testing environment switches. The
// log stays (bug reports), and so does the hd/ loader.
#pragma once

#include <cstdlib>

#define DQV_VERSION_MAJOR 0
#define DQV_VERSION_MINOR 1
#define DQV_VERSION_PATCH 1

#define DQV_STR2(x) #x
#define DQV_STR(x) DQV_STR2(x)
#define DQV_VERSION DQV_STR(DQV_VERSION_MAJOR) "." DQV_STR(DQV_VERSION_MINOR) "." DQV_STR(DQV_VERSION_PATCH)

#ifdef DQV_RELEASE
constexpr bool kRelease = true;
#define DQV_VERSION_TEXT DQV_VERSION
#else
constexpr bool kRelease = false;
#define DQV_VERSION_TEXT DQV_VERSION " (test build)"
#endif

// A testing switch from the environment (DQV_KEYS, DQV_SHOT, ...): never set
// in a release build
inline const char* test_env(const char* name) { return kRelease ? nullptr : getenv(name); }
