#pragma once
#include <cstdint>
#include <cstddef>
#include <cstring>
#include <string>
#include <vector>
#include <cstdarg>
#include <cstdio>

#ifdef __APPLE__
#include <mach/mach.h>
#include <mach-o/dyld.h>
#include <mach-o/loader.h>
#include <dlfcn.h>
#include <unistd.h>
#include <pthread.h>

// Keep Android-style call sites while writing diagnostics to the iOS stderr stream.
enum { ANDROID_LOG_INFO = 4, ANDROID_LOG_ERROR = 6 };
inline int __android_log_vprint(int priority, const char* tag, const char* format, va_list args) {
    if (!format) return -1;
    std::fprintf(stderr, "[%s][%d] ", tag ? tag : "RROImGui", priority);
    const int written = std::vfprintf(stderr, format, args);
    std::fputc('\n', stderr);
    return written;
}
inline int __android_log_print(int priority, const char* tag, const char* format, ...) {
    va_list args;
    va_start(args, format);
    const int written = __android_log_vprint(priority, tag, format, args);
    va_end(args);
    return written;
}

extern "C" {
    // Provided by CydiaSubstrate / ElleKit at runtime in Theos
    void MSHookFunction(void* symbol, void* replace, void** result);
}

// Metal texture & iOS path helpers implemented in ios_bridge.mm
void* RRO_CreateMetalTextureFromRGBA(const unsigned char* rgba, int width, int height);
void  RRO_DestroyMetalTexture(void* texPtr);
const char* RRO_GetDocumentsDir();
const char* RRO_GetCacheDir();
const char* RRO_GetBundlePath();
bool RRO_HttpGetBytes(const std::string& url, std::vector<uint8_t>& outRaw, int& outHttpCode);
bool RRO_HttpPostJson(const std::string& url, const std::string& xAuthTicket, const std::string& jsonBody, int& outHttpCode, std::string& outResp);
bool RRO_HttpRequest(const std::string& url, const std::string& method, const std::vector<std::pair<std::string, std::string>>& headers, const std::string& body, int& outHttpCode, std::string& outResp);
bool RRO_HttpDownloadToFile(const std::string& url, const std::string& destPath);

// iOS AVAudioPlayer + UIDocumentPicker + WKWebView music helpers (implemented in net/ios_music.mm)
bool RRO_Mp3Play(const std::string& path, float volume01);
void RRO_Mp3Pause();
void RRO_Mp3Stop();
void RRO_Mp3SetVolume(float volume01);
bool RRO_Mp3IsPlaying();
bool RRO_Mp3DidFinish();
void RRO_Mp3OpenPicker(const std::string& destDir);
bool RRO_Mp3PollPicked(std::string& outPath, std::string& outName);

bool RRO_YmPlayFile(const std::string& path, float volume01);
void RRO_YmPauseOrResume(bool pause);
void RRO_YmStop();
void RRO_YmSetVolume(float volume01);
void RRO_YmSeekMs(int ms);
bool RRO_YmIsPlaying();
int  RRO_YmGetPositionMs();
int  RRO_YmGetDurationMs();
bool RRO_YmDidFinish();

void RRO_VkMusicOpen();
void RRO_VkMusicStop();
bool RRO_VkMusicIsOpen();

// Drop-in DobbyHook wrapper on iOS using Substrate/ElleKit
inline int DobbyHook(void* address, void* replace_call, void** origin_call) {
    if (!address || !replace_call) return -1;
    MSHookFunction(address, replace_call, origin_call);
    return 0;
}

namespace KittyMemory {
    enum Status {
        FAILED = 0,
        SUCCESS = 1
    };

    struct ProcMap {
        uintptr_t startAddress = 0;
        uintptr_t endAddress   = 0;
        size_t    length       = 0;
        std::string pathname;
        bool isValid() const { return startAddress != 0 && endAddress > startAddress; }
    };

    inline int memRead(void* destination, const void* source, size_t len) {
        if (!destination || !source || len == 0) return FAILED;
        uintptr_t srcAddr = reinterpret_cast<uintptr_t>(source) & 0x00007FFFFFFFFFFFULL;
        if (srcAddr < 0x10000ULL) return FAILED;
        vm_size_t outSize = 0;
        kern_return_t kr = vm_read_overwrite(
            mach_task_self(),
            static_cast<vm_address_t>(srcAddr),
            static_cast<vm_size_t>(len),
            reinterpret_cast<vm_address_t>(destination),
            &outSize
        );
        return (kr == KERN_SUCCESS && outSize == len) ? SUCCESS : FAILED;
    }

    inline int memWrite(void* destination, const void* source, size_t len) {
        if (!destination || !source || len == 0) return FAILED;
        uintptr_t dstAddr = reinterpret_cast<uintptr_t>(destination) & 0x00007FFFFFFFFFFFULL;
        if (dstAddr < 0x10000ULL) return FAILED;
        kern_return_t kr = vm_write(
            mach_task_self(),
            static_cast<vm_address_t>(dstAddr),
            reinterpret_cast<vm_offset_t>(source),
            static_cast<mach_msg_type_number_t>(len)
        );
        return (kr == KERN_SUCCESS) ? SUCCESS : FAILED;
    }

    inline ProcMap getLibraryMap(const char* libraryName) {
        ProcMap map{};
        if (!libraryName || !*libraryName) return map;
        uint32_t count = _dyld_image_count();
        for (uint32_t i = 0; i < count; ++i) {
            const char* name = _dyld_get_image_name(i);
            if (!name) continue;
            if (strstr(name, libraryName) != nullptr ||
                (strcmp(libraryName, "libil2cpp.so") == 0 && strstr(name, "UnityFramework") != nullptr)) {
                const struct mach_header_64* hdr =
                    reinterpret_cast<const struct mach_header_64*>(_dyld_get_image_header(i));
                if (!hdr) continue;
                intptr_t slide = _dyld_get_image_vmaddr_slide(i);
                uintptr_t minAddr = UINTPTR_MAX;
                uintptr_t maxAddr = 0;
                const uint8_t* ptr = reinterpret_cast<const uint8_t*>(hdr + 1);
                for (uint32_t cmdIdx = 0; cmdIdx < hdr->ncmds; ++cmdIdx) {
                    const struct load_command* lc = reinterpret_cast<const struct load_command*>(ptr);
                    if (lc->cmd == LC_SEGMENT_64) {
                        const struct segment_command_64* seg = reinterpret_cast<const struct segment_command_64*>(ptr);
                        if (strcmp(seg->segname, "__PAGEZERO") != 0 && seg->vmsize > 0) {
                            uintptr_t s = static_cast<uintptr_t>(seg->vmaddr + slide);
                            uintptr_t e = s + static_cast<uintptr_t>(seg->vmsize);
                            if (s < minAddr) minAddr = s;
                            if (e > maxAddr) maxAddr = e;
                        }
                    }
                    ptr += lc->cmdsize;
                }
                if (minAddr < maxAddr) {
                    map.startAddress = minAddr;
                    map.endAddress = maxAddr;
                    map.length = maxAddr - minAddr;
                    map.pathname = name;
                    return map;
                }
            }
        }
        return map;
    }
} // namespace KittyMemory

struct MemoryPatch {
    static MemoryPatch createWithHex(const char*, uintptr_t, const std::string&) { return {}; }
    bool Modify() { return false; }
    bool Restore() { return false; }
};

#endif // __APPLE__
