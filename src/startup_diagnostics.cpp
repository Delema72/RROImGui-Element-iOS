#include "startup_diagnostics.hpp"
#include "../vendor/dobby/external/logging/logging/logging.h"
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <fcntl.h>
#include <mutex>
#include <atomic>
#include <initializer_list>
#include <signal.h>
#include <sys/stat.h>
#include <unistd.h>

extern "C" int DobbyHook(void*, void*, void**);

namespace {
volatile sig_atomic_t logFd = -1;
std::once_flag startOnce;
std::once_flag dobbyLogOnce;
char dobbyLogPath[1152] = {};
std::atomic<bool> hookBackendFailed{false};

char* appendText(char* out, const char* text) {
    while (*text) *out++ = *text++;
    return out;
}

char* appendHex(char* out, uintptr_t value) {
    static const char digits[] = "0123456789abcdef";
    out = appendText(out, "0x");
    for (int shift = int(sizeof(value) * 8) - 4; shift >= 0; shift -= 4)
        *out++ = digits[(value >> shift) & 15];
    return out;
}

void fatalSignal(int signalNumber, siginfo_t* info, void*) {
    const int savedErrno = errno;
    char record[128];
    char* end = appendText(record, "FATAL signal=");
    end = appendHex(end, static_cast<uintptr_t>(signalNumber));
    end = appendText(end, " address=");
    end = appendHex(end, info ? reinterpret_cast<uintptr_t>(info->si_addr) : 0);
    *end++ = '\n';
    const int fd = logFd;
    if (fd >= 0) {
        (void)write(fd, record, static_cast<size_t>(end - record));
        (void)fsync(fd);
    }
    // SA_RESETHAND restores the default disposition before entering this handler.
    // Re-raise on the faulting thread so normal OS crash reporting can continue.
    errno = savedErrno;
    (void)raise(signalNumber);
}
}

void RRO_DiagnosticsStart() {
    std::call_once(startOnce, [] {
        const char* home = std::getenv("HOME");
        if (!home || !*home) return;
        char directory[1024];
        int n = std::snprintf(directory, sizeof(directory), "%s/Documents/рро", home);
        if (n < 0 || static_cast<size_t>(n) >= sizeof(directory)) return;
        if (mkdir(directory, 0700) != 0 && errno != EEXIST) return;
        char path[1152];
        n = std::snprintf(path, sizeof(path), "%s/launch-%ld.log", directory, static_cast<long>(getpid()));
        if (n < 0 || static_cast<size_t>(n) >= sizeof(path)) return;
        std::snprintf(dobbyLogPath, sizeof(dobbyLogPath), "%s/dobby-%ld.log", directory, static_cast<long>(getpid()));
        logFd = open(path, O_WRONLY | O_CREAT | O_APPEND | O_CLOEXEC, 0600);
        if (logFd < 0) return;
        struct sigaction action{};
        action.sa_sigaction = fatalSignal;
        action.sa_flags = SA_SIGINFO | SA_RESETHAND;
        sigemptyset(&action.sa_mask);
        for (int sig : {SIGSEGV, SIGABRT, SIGBUS, SIGILL, SIGFPE})
            (void)sigaction(sig, &action, nullptr);
        RRO_DiagnosticsStage("diagnostics opened; build=launch-diagnostics-v4-no-patch");
    });
}

void RRO_DiagnosticsStage(const char* stage) {
    const int fd = logFd;
    if (fd < 0 || !stage) return;
    // Bound a single launch log; never remove earlier diagnostic records.
    struct stat status{};
    if (fstat(fd, &status) != 0 || status.st_size >= 4 * 1024 * 1024) return;
    char record[768];
    int n = std::snprintf(record, sizeof(record), "%s\n", stage);
    if (n <= 0) return;
    const size_t count = static_cast<size_t>(n) < sizeof(record) ? static_cast<size_t>(n) : sizeof(record) - 1;
    (void)write(fd, record, count);
    (void)fsync(fd);
}

bool RRO_HookBackendFailed() {
    return hookBackendFailed.load(std::memory_order_acquire);
}

int RRO_DiagnosticHook(void* address, void* replacement, void** original, int sourceLine) {
#if RRO_DIAGNOSTIC_NO_PATCH
    (void)sourceLine;
    if (original) *original = nullptr;
    if (!address || !replacement) return -1;
    hookBackendFailed.store(true, std::memory_order_release);
    RRO_DiagnosticsStage("CONTROL: inline hooks disabled; Dobby was not called; code pages unchanged by this hook request");
    return -4;
#else
    if (RRO_HookBackendFailed()) {
        RRO_DiagnosticsStage("hook skipped: backend previously failed");
        return -3;
    }
    std::call_once(dobbyLogOnce, [] {
        if (dobbyLogPath[0]) {
            logger_set_options(nullptr, "Dobby", dobbyLogPath, LOG_LEVEL_DEBUG, false, false);
            RRO_DiagnosticsStage("Dobby internal trace enabled: dobby-<PID>.log");
        }
    });
    char record[192];
    std::snprintf(record, sizeof(record), "hook begin line=%d target=%p", sourceLine, address);
    RRO_DiagnosticsStage(record);
    int result = (!address || !replacement) ? -1 : DobbyHook(address, replacement, original);
    if (address && replacement && result != 0) {
        hookBackendFailed.store(true, std::memory_order_release);
        RRO_DiagnosticsStage("hook backend failed; stopping further installation attempts");
    }
    std::snprintf(record, sizeof(record), "hook end line=%d result=%d original=%p", sourceLine, result, original ? *original : nullptr);
    RRO_DiagnosticsStage(record);
    return result;
#endif
}
