#pragma once
#include <string>
#include <vector>
#include <cstring>
#include <sstream>
#include <iomanip>
#include <chrono>
#include <cmath>
#include <thread>
#include <atomic>
#include <mutex>
#include <unordered_map>
#include <cstdint>
#include <ctime>
#include <type_traits>
#include <unistd.h>
#include <fcntl.h>
#include <dlfcn.h>
#include <pthread.h>
#include <sys/mman.h>
#ifdef __APPLE__
#include <sys/mount.h>
#include <sys/sysctl.h>
#include <mach/mach.h>
#include <mach-o/dyld.h>
#include <mach-o/loader.h>
#else
#include <link.h>
#include <elf.h>
#include <sys/syscall.h>
#include <sys/system_properties.h>
#include <sys/vfs.h>
#endif

#include "../obfuscate.h"
#include "config.hpp"
#include "ed25519_verify.hpp"

std::string getDeviceHWID();

namespace auth_guard {

__attribute__((always_inline)) inline void secureZero(void* ptr, size_t len) noexcept {
    ay::secure_wipe(ptr, len);
}

inline void secureZeroStr(std::string& s) noexcept {
    if (!s.empty()) {
        ay::secure_wipe(&s[0], s.size());
        s.clear();
    }
    s.shrink_to_fit();
}

#if defined(__aarch64__) && !defined(__APPLE__)
static inline long raw_openat(int dirfd, const char* path, int flags, int mode) {
    register long x0 __asm__("x0") = dirfd;
    register long x1 __asm__("x1") = (long)path;
    register long x2 __asm__("x2") = flags;
    register long x3 __asm__("x3") = mode;
    register long x8 __asm__("x8") = __NR_openat;
    __asm__ __volatile__("svc #0" : "+r"(x0) : "r"(x1), "r"(x2), "r"(x3), "r"(x8) : "memory", "cc");
    return x0;
}

static inline long raw_read(int fd, void* buf, size_t count) {
    register long x0 __asm__("x0") = fd;
    register long x1 __asm__("x1") = (long)buf;
    register long x2 __asm__("x2") = (long)count;
    register long x8 __asm__("x8") = __NR_read;
    __asm__ __volatile__("svc #0" : "+r"(x0) : "r"(x1), "r"(x2), "r"(x8) : "memory", "cc");
    return x0;
}

static inline long raw_close(int fd) {
    register long x0 __asm__("x0") = fd;
    register long x8 __asm__("x8") = __NR_close;
    __asm__ __volatile__("svc #0" : "+r"(x0) : "r"(x8) : "memory", "cc");
    return x0;
}

static inline long raw_getdents64(int fd, void* dirp, size_t count) {
    register long x0 __asm__("x0") = fd;
    register long x1 __asm__("x1") = (long)dirp;
    register long x2 __asm__("x2") = (long)count;
    register long x8 __asm__("x8") = __NR_getdents64;
    __asm__ __volatile__("svc #0" : "+r"(x0) : "r"(x1), "r"(x2), "r"(x8) : "memory", "cc");
    return x0;
}

static inline long raw_statfs(const char* path, struct statfs* buf) {
    register long x0 __asm__("x0") = (long)path;
    register long x1 __asm__("x1") = (long)buf;
    register long x8 __asm__("x8") = __NR3264_statfs;
    __asm__ __volatile__("svc #0" : "+r"(x0) : "r"(x1), "r"(x8) : "memory", "cc");
    return x0;
}

static inline void* raw_mmap(void* addr, size_t len, int prot, int flags, int fd, off_t offset) {
    register long x0 __asm__("x0") = (long)addr;
    register long x1 __asm__("x1") = (long)len;
    register long x2 __asm__("x2") = prot;
    register long x3 __asm__("x3") = flags;
    register long x4 __asm__("x4") = fd;
    register long x5 __asm__("x5") = (long)offset;
    register long x8 __asm__("x8") = __NR_mmap;
    __asm__ __volatile__("svc #0" : "+r"(x0) : "r"(x1), "r"(x2), "r"(x3), "r"(x4), "r"(x5), "r"(x8) : "memory", "cc");
    if (x0 < 0 && x0 >= -4095) return MAP_FAILED;
    return reinterpret_cast<void*>(x0);
}

static inline long raw_mprotect(void* addr, size_t len, int prot) {
    register long x0 __asm__("x0") = (long)addr;
    register long x1 __asm__("x1") = (long)len;
    register long x2 __asm__("x2") = prot;
    register long x8 __asm__("x8") = __NR_mprotect;
    __asm__ __volatile__("svc #0" : "+r"(x0) : "r"(x1), "r"(x2), "r"(x8) : "memory", "cc");
    return x0;
}

static inline long raw_clock_gettime(clockid_t clk_id, struct timespec* tp) {
    register long x0 __asm__("x0") = (long)clk_id;
    register long x1 __asm__("x1") = (long)tp;
    register long x8 __asm__("x8") = __NR_clock_gettime;
    __asm__ __volatile__("svc #0" : "+r"(x0) : "r"(x1), "r"(x8) : "memory", "cc");
    return x0;
}
#else
static inline long raw_openat(int dirfd, const char* path, int flags, int mode) { return openat(dirfd, path, flags, mode); }
static inline long raw_read(int fd, void* buf, size_t count) { return read(fd, buf, count); }
static inline long raw_close(int fd) { return close(fd); }
static inline long raw_getdents64(int fd, void* dirp, size_t count) { (void)fd; (void)dirp; (void)count; return -1; }
static inline long raw_statfs(const char* path, struct statfs* buf) { return statfs(path, buf); }
static inline void* raw_mmap(void* addr, size_t len, int prot, int flags, int fd, off_t offset) { return mmap(addr, len, prot, flags, fd, offset); }
static inline long raw_mprotect(void* addr, size_t len, int prot) { return mprotect(addr, len, prot); }
static inline long raw_clock_gettime(clockid_t clk_id, struct timespec* tp) { return clock_gettime(clk_id, tp); }
#endif

inline int64_t rawMonoSec() noexcept {
    struct timespec ts{};
    if (raw_clock_gettime(CLOCK_MONOTONIC, &ts) == 0) {
        return static_cast<int64_t>(ts.tv_sec);
    }
    return std::chrono::duration_cast<std::chrono::seconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count();
}

inline int64_t rawMonoMs() noexcept {
    struct timespec ts{};
    if (raw_clock_gettime(CLOCK_MONOTONIC, &ts) == 0) {
        return static_cast<int64_t>(ts.tv_sec) * 1000LL + static_cast<int64_t>(ts.tv_nsec / 1000000L);
    }
    return std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count();
}

inline uint64_t rawMonoNs() noexcept {
    struct timespec ts{};
    if (raw_clock_gettime(CLOCK_MONOTONIC, &ts) == 0) {
        return static_cast<uint64_t>(ts.tv_sec) * 1000000000ULL + static_cast<uint64_t>(ts.tv_nsec);
    }
    return static_cast<uint64_t>(std::chrono::steady_clock::now().time_since_epoch().count());
}

inline int64_t rawRealSec() noexcept {
    struct timespec ts{};
    if (raw_clock_gettime(CLOCK_REALTIME, &ts) == 0) {
        return static_cast<int64_t>(ts.tv_sec);
    }
    return std::chrono::duration_cast<std::chrono::seconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
}

inline void readRandomBytes(void* dst, size_t len) noexcept {
    uint8_t* out = reinterpret_cast<uint8_t*>(dst);
    memset(out, 0, len);
    long fd = raw_openat(AT_FDCWD, OBF_STACK("/dev/urandom").c_str(), O_RDONLY, 0);
    if (fd >= 0) {
        size_t got = 0;
        while (got < len) {
            long r = raw_read((int)fd, out + got, len - got);
            if (r <= 0) break;
            got += (size_t)r;
        }
        raw_close((int)fd);
    }
    uint64_t ns = rawMonoNs();
    uint64_t rt = (uint64_t)rawRealSec();
    uint64_t mix = ns ^ (rt * 0x9E3779B97F4A7C15ULL) ^ ((uint64_t)getpid() << 32) ^ reinterpret_cast<uintptr_t>(dst);
    for (size_t i = 0; i < len; ++i) {
        mix ^= (mix >> 12);
        mix ^= (mix << 25);
        mix ^= (mix >> 27);
        uint64_t k = mix * 0x2545F4914F6CDD1DULL;
        out[i] ^= static_cast<uint8_t>((k >> ((i & 7u) * 8u)) & 0xFFu);
    }
}

struct linux_dirent64_min {
    uint64_t d_ino;
    int64_t  d_off;
    uint16_t d_reclen;
    uint8_t  d_type;
    char     d_name[1];
};

class SHA256 {
public:
    SHA256() { reset(); }

    void reset() {
        m_len = 0;
        m_tot_len = 0;
        m_h[0] = 0x6a09e667;
        m_h[1] = 0xbb67ae85;
        m_h[2] = 0x3c6ef372;
        m_h[3] = 0xa54ff53a;
        m_h[4] = 0x510e527f;
        m_h[5] = 0x9b05688c;
        m_h[6] = 0x1f83d9ab;
        m_h[7] = 0x5be0cd19;
    }

    void update(const unsigned char* input, size_t len) {
        for (size_t i = 0; i < len; i++) {
            m_block[m_len++] = input[i];
            if (m_len == 64) {
                transform(m_block);
                m_tot_len += 64;
                m_len = 0;
            }
        }
    }

    void final(unsigned char digest[32]) {
        unsigned int block_nb = (1 + ((64 - 9) < (m_len % 64)));
        uint64_t len_b = (m_tot_len + (uint64_t)m_len) * 8ULL;
        size_t pm_len = block_nb * 64;

        unsigned char p[128] = {0};
        memcpy(p, m_block, m_len);
        p[m_len] = 0x80;
        for (int i = 0; i < 8; i++) {
            p[pm_len - 1 - i] = (unsigned char)((len_b >> (i * 8)) & 0xFF);
        }

        transform(p);
        if (block_nb == 2) {
            transform(&p[64]);
        }

        for (int i = 0; i < 8; i++) {
            digest[i * 4 + 0] = (unsigned char)((m_h[i] >> 24) & 0xFF);
            digest[i * 4 + 1] = (unsigned char)((m_h[i] >> 16) & 0xFF);
            digest[i * 4 + 2] = (unsigned char)((m_h[i] >> 8) & 0xFF);
            digest[i * 4 + 3] = (unsigned char)((m_h[i]) & 0xFF);
        }
        secureZero(p, sizeof(p));
        secureZero(m_block, sizeof(m_block));
    }

private:
    uint64_t m_tot_len;
    unsigned int m_len;
    unsigned char m_block[64];
    unsigned int m_h[8];

    static inline unsigned int rotr(unsigned int x, unsigned int n) { return (x >> n) | (x << (32 - n)); }
    static inline unsigned int ch(unsigned int x, unsigned int y, unsigned int z) { return (x & y) ^ (~x & z); }
    static inline unsigned int maj(unsigned int x, unsigned int y, unsigned int z) { return (x & y) ^ (x & z) ^ (y & z); }
    static inline unsigned int sig0(unsigned int x) { return rotr(x, 2) ^ rotr(x, 13) ^ rotr(x, 22); }
    static inline unsigned int sig1(unsigned int x) { return rotr(x, 6) ^ rotr(x, 11) ^ rotr(x, 25); }
    static inline unsigned int gam0(unsigned int x) { return rotr(x, 7) ^ rotr(x, 18) ^ (x >> 3); }
    static inline unsigned int gam1(unsigned int x) { return rotr(x, 17) ^ rotr(x, 19) ^ (x >> 10); }

    void transform(const unsigned char* block) {
        static const unsigned int K[64] = {
            0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
            0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
            0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
            0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
            0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
            0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
            0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
            0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2
        };

        unsigned int w[64];
        for (int i = 0; i < 16; i++) {
            w[i] = (block[i * 4] << 24) | (block[i * 4 + 1] << 16) | (block[i * 4 + 2] << 8) | (block[i * 4 + 3]);
        }
        for (int i = 16; i < 64; i++) {
            w[i] = gam1(w[i - 2]) + w[i - 7] + gam0(w[i - 15]) + w[i - 16];
        }

        unsigned int a = m_h[0], b = m_h[1], c = m_h[2], d = m_h[3];
        unsigned int e = m_h[4], f = m_h[5], g = m_h[6], h = m_h[7];

        for (int i = 0; i < 64; i++) {
            unsigned int t1 = h + sig1(e) + ch(e, f, g) + K[i] + w[i];
            unsigned int t2 = sig0(a) + maj(a, b, c);
            h = g; g = f; f = e; e = d + t1;
            d = c; c = b; b = a; a = t1 + t2;
        }

        m_h[0] += a; m_h[1] += b; m_h[2] += c; m_h[3] += d;
        m_h[4] += e; m_h[5] += f; m_h[6] += g; m_h[7] += h;
        secureZero(w, sizeof(w));
    }
};

inline void sha256_bytes(const void* data, size_t len, uint8_t out[32]) {
    SHA256 s;
    if (data && len > 0) {
        s.update(reinterpret_cast<const unsigned char*>(data), len);
    }
    s.final(out);
}

inline std::string sha256_hex(const void* data, size_t len) {
    uint8_t dig[32];
    sha256_bytes(data, len, dig);
    char hex[65];
    for (int i = 0; i < 32; i++) {
        snprintf(&hex[i * 2], 3, "%02x", dig[i]);
    }
    hex[64] = '\0';
    secureZero(dig, sizeof(dig));
    std::string out(hex, 64);
    secureZero(hex, sizeof(hex));
    return out;
}

inline void hmac_sha256_bytes(const void* key, size_t keyLen, const void* data, size_t dataLen, uint8_t out[32]) {
    unsigned char k_pad[64] = {0};
    if (keyLen > 64) {
        SHA256 k_sha;
        k_sha.update(reinterpret_cast<const unsigned char*>(key), keyLen);
        k_sha.final(k_pad);
    } else if (key && keyLen > 0) {
        memcpy(k_pad, key, keyLen);
    }

    unsigned char i_pad[64];
    unsigned char o_pad[64];
    for (int i = 0; i < 64; i++) {
        i_pad[i] = k_pad[i] ^ 0x36;
        o_pad[i] = k_pad[i] ^ 0x5c;
    }

    unsigned char inner_hash[32];
    SHA256 inner;
    inner.update(i_pad, 64);
    if (data && dataLen > 0) {
        inner.update(reinterpret_cast<const unsigned char*>(data), dataLen);
    }
    inner.final(inner_hash);

    SHA256 outer;
    outer.update(o_pad, 64);
    outer.update(inner_hash, 32);
    outer.final(out);

    secureZero(k_pad, sizeof(k_pad));
    secureZero(i_pad, sizeof(i_pad));
    secureZero(o_pad, sizeof(o_pad));
    secureZero(inner_hash, sizeof(inner_hash));
}

inline std::string hmac_sha256(const std::string& key, const std::string& data) {
    uint8_t dig[32];
    hmac_sha256_bytes(key.data(), key.size(), data.data(), data.size(), dig);
    char hex[65];
    for (int i = 0; i < 32; i++) {
        snprintf(&hex[i * 2], 3, "%02x", dig[i]);
    }
    hex[64] = '\0';
    secureZero(dig, sizeof(dig));
    std::string out(hex, 64);
    secureZero(hex, sizeof(hex));
    return out;
}

inline bool ct_memeq(const void* a, const void* b, size_t len) noexcept {
    const volatile uint8_t* pa = reinterpret_cast<const volatile uint8_t*>(a);
    const volatile uint8_t* pb = reinterpret_cast<const volatile uint8_t*>(b);
    uint8_t diff = 0;
    for (size_t i = 0; i < len; ++i) {
        diff |= static_cast<uint8_t>(pa[i] ^ pb[i]);
    }
    return diff == 0;
}

inline uint64_t fold256To64(const uint8_t dig[32]) noexcept {
    uint64_t q0 = 0, q1 = 0, q2 = 0, q3 = 0;
    memcpy(&q0, dig + 0,  8);
    memcpy(&q1, dig + 8,  8);
    memcpy(&q2, dig + 16, 8);
    memcpy(&q3, dig + 24, 8);
    return (q0 ^ q2) + (q1 ^ q3);
}

inline std::string getAuthSecretV5() {
    volatile uint64_t m0 = 0x755299B48639B678ULL;
    volatile uint64_t m1 = 0x15A1E25FE4C15573ULL;
    volatile uint64_t m2 = 0x18E66E54670C95A0ULL;
    volatile uint64_t m3 = 0x4C14AC4F83F64ABCULL;
    volatile uint64_t m4 = 0x21B55AADA87AF435ULL;
    volatile uint64_t m5 = 0xEB58CB9BFC0AAF2CULL;
    volatile uint64_t m6 = 0xD5BC42D97BE7B445ULL;
    volatile uint64_t m7 = 0x4C122D9FD47287EBULL;

    volatile uint64_t w[8];
    w[0] = 0x4623EAF3EC5FF12CULL ^ m0;
    w[1] = 0x4DE3D10BD6AA1D39ULL ^ m1;
    w[2] = 0x5AB10B0B0B67C5E4ULL ^ m2;
    w[3] = 0x61479D38D6B83EF0ULL ^ m3;
    w[4] = 0x50DF3E9CFE03BD43ULL ^ m4;
    w[5] = 0xA13AA5DCC865D51FULL ^ m5;
    w[6] = 0xE1D133EA4CB6C41DULL ^ m6;
    w[7] = 0x2F2A72ECBF0BF199ULL ^ m7;

    char buf[64];
    for (int i = 0; i < 8; i++) {
        uint64_t val = w[i];
        memcpy(buf + i * 8, &val, 8);
        w[i] = 0;
    }
    std::string out(buf, 64);
    secureZero(buf, sizeof(buf));
    return out;
}

inline void getEd25519PubKey(uint8_t out[32]) {
    volatile uint64_t m0 = 0x91C4A7E253B80D6FULL;
    volatile uint64_t m1 = 0x3E7B19D4C2058A13ULL;
    volatile uint64_t m2 = 0xF5206C8E1A94B7D1ULL;
    volatile uint64_t m3 = 0x6A83E10F4D7295C7ULL;

    volatile uint64_t w[4];
    w[0] = 0xF423EAF66A70267FULL ^ m0;
    w[1] = 0xA08BFC2625753663ULL ^ m1;
    w[2] = 0xBF2BDE83DBE0DECFULL ^ m2;
    w[3] = 0x50E053B5CDA23E39ULL ^ m3;

    for (int i = 0; i < 4; i++) {
        uint64_t val = w[i];
        memcpy(out + i * 8, &val, 8);
        w[i] = 0;
    }
}

inline void getCodeSignPubKey(uint8_t out[32]) {
    volatile uint64_t m0 = 0xCBD7370A56885043ULL;
    volatile uint64_t m1 = 0x6F30EA533A526B8EULL;
    volatile uint64_t m2 = 0x3A062B2B55717657ULL;
    volatile uint64_t m3 = 0xF74FB2277CDCE296ULL;

    volatile uint64_t w[4];
    w[0] = 0xB163F2E67E6FBBE4ULL ^ m0;
    w[1] = 0x4AC2FA46D3466944ULL ^ m1;
    w[2] = 0x69092E251D19F240ULL ^ m2;
    w[3] = 0x4DE0BB2CF117C57EULL ^ m3;

    for (int i = 0; i < 4; i++) {
        uint64_t val = w[i];
        memcpy(out + i * 8, &val, 8);
        w[i] = 0;
    }
}

inline std::string getHwidSecretV1() {
    volatile uint64_t m0 = 0x7A4E19D3B8C205F1ULL;
    volatile uint64_t m1 = 0xD2608C4F93A1E7B5ULL;
    volatile uint64_t m2 = 0x4F91B3E6207DC8A9ULL;
    volatile uint64_t m3 = 0x83C75A1E6B29F40DULL;
    volatile uint64_t m4 = 0x1E94F7C05D83A26BULL;
    volatile uint64_t m5 = 0xB628D0A574E19C3FULL;
    volatile uint64_t m6 = 0x59A3E812C7046FD1ULL;
    volatile uint64_t m7 = 0xE07549B8A163D287ULL;

    volatile uint64_t w[8];
    w[0] = 0x3F224887EDF34CB4ULL ^ m0;
    w[1] = 0x9E21C20FC0F6A8C7ULL ^ m1;
    w[2] = 0x16DFEEBE6933A8FDULL ^ m2;
    w[3] = 0xDE821A403F6DE952ULL ^ m3;
    w[4] = 0x5BCEAA8E08C7ED34ULL ^ m4;
    w[5] = 0xEE718EED24A2D172ULL ^ m5;
    w[6] = 0x0CF9A96EE9453B88ULL ^ m6;
    w[7] = 0xB92E05E5FE2886DCULL ^ m7;

    char buf[64];
    for (int i = 0; i < 8; i++) {
        uint64_t val = w[i];
        memcpy(buf + i * 8, &val, 8);
        w[i] = 0;
    }
    std::string out(buf, 64);
    secureZero(buf, sizeof(buf));
    return out;
}

inline bool secure_compare(const std::string& a, const std::string& b) {
    if (a.length() != b.length()) return false;
    unsigned char result = 0;
    for (size_t i = 0; i < a.length(); i++) {
        result |= (unsigned char)(a[i] ^ b[i]);
    }
    return (result == 0);
}

inline uint64_t fnv1a64(const void* data, size_t len) noexcept {
    const uint8_t* bytes = reinterpret_cast<const uint8_t*>(data);
    uint64_t h = 14695981039346656037ULL;
    for (size_t i = 0; i < len; i++) {
        h ^= (uint64_t)bytes[i];
        h *= 1099511628211ULL;
    }
    return h;
}

inline uint64_t fnv1a64_str(const char* s) noexcept {
    if (!s) return 0ULL;
    uint64_t h = 14695981039346656037ULL;
    for (size_t i = 0; s[i] != '\0'; i++) {
        h ^= (uint64_t)(uint8_t)s[i];
        h *= 1099511628211ULL;
    }
    return h;
}

constexpr uint64_t rotr64_ce(uint64_t x, unsigned n) noexcept {
    return (x >> n) | (x << (64u - n));
}

constexpr uint64_t hash64_ce(uint64_t x) noexcept {
    x = (x ^ rotr64_ce(x, 17)) * 0xBF58476D1CE4E5B9ULL;
    x = (x ^ rotr64_ce(x, 31)) * 0x94D049BB133111EBULL;
    x = (x ^ rotr64_ce(x, 23)) * 0xD6E8FEB86659FD93ULL;
    x ^= (x >> 29);
    return x;
}

constexpr uint32_t rotl32_ce(uint32_t x, unsigned n) noexcept {
    return (x << n) | (x >> (32u - n));
}

constexpr void chacha_qr_ce(uint32_t& a, uint32_t& b, uint32_t& c, uint32_t& d) noexcept {
    a += b; d ^= a; d = rotl32_ce(d, 16u);
    c += d; b ^= c; b = rotl32_ce(b, 12u);
    a += b; d ^= a; d = rotl32_ce(d, 8u);
    c += d; b ^= c; b = rotl32_ce(b, 7u);
}

constexpr uint64_t crypto_prf64_ce(uint64_t k_lo, uint64_t k_hi, uint64_t salt) noexcept {
    uint32_t in[8] = {
        0x61707865u,
        0x3320646eu,
        static_cast<uint32_t>(k_lo & 0xFFFFFFFFULL),
        static_cast<uint32_t>(k_lo >> 32),
        static_cast<uint32_t>(k_hi & 0xFFFFFFFFULL),
        static_cast<uint32_t>(k_hi >> 32),
        static_cast<uint32_t>(salt & 0xFFFFFFFFULL) ^ 0x79622d32u,
        static_cast<uint32_t>(salt >> 32) ^ 0x6b206574u
    };
    uint32_t s[8] = { in[0], in[1], in[2], in[3], in[4], in[5], in[6], in[7] };
    for (int r = 0; r < 6; r++) {
        chacha_qr_ce(s[0], s[2], s[4], s[6]);
        chacha_qr_ce(s[1], s[3], s[5], s[7]);
        chacha_qr_ce(s[0], s[3], s[5], s[6]);
        chacha_qr_ce(s[1], s[2], s[4], s[7]);
    }
    uint32_t w[8] = {
        s[0] + in[0], s[1] + in[1], s[2] + in[2], s[3] + in[3],
        s[4] + in[4], s[5] + in[5], s[6] + in[6], s[7] + in[7]
    };
    uint64_t out_lo = static_cast<uint64_t>(w[0]) | (static_cast<uint64_t>(w[4]) << 32);
    uint64_t out_hi = static_cast<uint64_t>(w[1]) | (static_cast<uint64_t>(w[5]) << 32);
    uint64_t out_m  = static_cast<uint64_t>(w[2]) | (static_cast<uint64_t>(w[6]) << 32);
    uint64_t out_n  = static_cast<uint64_t>(w[3]) | (static_cast<uint64_t>(w[7]) << 32);
    return (out_lo ^ out_m) + (out_hi ^ out_n);
}

inline bool hexToBytes(const std::string& hex, uint8_t* out, size_t outLen) {
    if (hex.length() != outLen * 2) return false;
    for (size_t i = 0; i < outLen; i++) {
        auto hv = [](char c) -> int {
            if (c >= '0' && c <= '9') return c - '0';
            if (c >= 'a' && c <= 'f') return c - 'a' + 10;
            if (c >= 'A' && c <= 'F') return c - 'A' + 10;
            return -1;
        };
        int hi = hv(hex[2 * i]);
        int lo = hv(hex[2 * i + 1]);
        if (hi < 0 || lo < 0) return false;
        out[i] = (uint8_t)((hi << 4) | lo);
    }
    return true;
}

inline std::string bytesToHexLower(const uint8_t* data, size_t len) {
    static const char* kHex = "0123456789abcdef";
    std::string out;
    out.resize(len * 2);
    for (size_t i = 0; i < len; ++i) {
        out[i * 2]     = kHex[(data[i] >> 4) & 0xF];
        out[i * 2 + 1] = kHex[data[i] & 0xF];
    }
    return out;
}

inline std::string base64EncodeBytes(const uint8_t* data, size_t len) {
    static const char* kTbl = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string out;
    out.reserve(((len + 2) / 3) * 4);
    for (size_t i = 0; i < len; i += 3) {
        uint32_t b0 = data[i];
        uint32_t b1 = (i + 1 < len) ? data[i + 1] : 0u;
        uint32_t b2 = (i + 2 < len) ? data[i + 2] : 0u;
        uint32_t trip = (b0 << 16) | (b1 << 8) | b2;
        out.push_back(kTbl[(trip >> 18) & 0x3F]);
        out.push_back(kTbl[(trip >> 12) & 0x3F]);
        out.push_back((i + 1 < len) ? kTbl[(trip >> 6) & 0x3F] : '=');
        out.push_back((i + 2 < len) ? kTbl[trip & 0x3F] : '=');
    }
    return out;
}

inline bool base64DecodeBytes(const std::string& in, std::vector<uint8_t>& out) {
    static const int8_t T[256] = {
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,62,-1,-1,-1,63,
        52,53,54,55,56,57,58,59,60,61,-1,-1,-1,-1,-1,-1,
        -1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9,10,11,12,13,14,
        15,16,17,18,19,20,21,22,23,24,25,-1,-1,-1,-1,-1,
        -1,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,
        41,42,43,44,45,46,47,48,49,50,51,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1
    };
    out.clear();
    if (in.empty()) return false;
    int val = 0, valb = -8;
    for (unsigned char c : in) {
        if (c == '=') break;
        int d = T[c];
        if (d == -1) return false;
        val = (val << 6) + d;
        valb += 6;
        if (valb >= 0) {
            out.push_back(static_cast<uint8_t>((val >> valb) & 0xFF));
            valb -= 8;
        }
    }
    return !out.empty();
}

struct __attribute__((packed)) TextSealBlockV5 {
    volatile uint64_t magic_head;
    volatile uint32_t pt0_filesz;
    volatile uint32_t init_offset;
    volatile uint32_t init_size;
    volatile uint32_t reserved_pad;
    volatile uint64_t expected_init_hash;
    volatile uint64_t chunk_hashes[64];
    volatile uint8_t  elf_ed25519_sig[64];
    volatile uint64_t magic_tail;
};

static_assert(sizeof(TextSealBlockV5) == 616, "TextSealBlockV5 must be 616 bytes");

inline TextSealBlockV5 g_seal_block = {
    0x5345414C5F5A4F56ULL, 0u, 0u, 0u, 0u, 0ULL, {}, {}, 0x564F5A5F4C414553ULL
};

inline constexpr uint64_t kTargetProLo = 0xA0F5E252FC1A94ABULL;
inline constexpr uint64_t kTargetProHi = 0xE20DEE7D06C15051ULL;
inline constexpr uint64_t kTargetPpLo  = 0x12B4B5DFD26D4E6FULL;
inline constexpr uint64_t kTargetPpHi  = 0xE3DEF054BC84E710ULL;

inline constexpr uintptr_t kMaskedPtrTag    = 0x0040000000000000ULL;
inline constexpr uintptr_t kMaskedParityBit = 0x0020000000000000ULL;
inline constexpr uintptr_t kMaskedTagMask   = kMaskedPtrTag | kMaskedParityBit;

inline constexpr uint16_t kFlagActive    = 0x0001u;
inline constexpr uint16_t kFlagPro       = 0x0002u;
inline constexpr uint16_t kFlagProPlus   = 0x0004u;
inline constexpr uint16_t kFlagLifetime  = 0x0008u;
inline constexpr uint16_t kFlagCertValid = 0x0010u;
inline constexpr uint16_t kFlagRvasBound = 0x0020u;
inline constexpr uint16_t kFlagSealOk    = 0x0040u;

inline constexpr uint16_t kReqProFlags = kFlagActive | kFlagPro | kFlagSealOk;
inline constexpr uint16_t kReqPpFlags  = kFlagActive | kFlagPro | kFlagProPlus | kFlagCertValid | kFlagSealOk;

inline std::atomic<uint32_t> g_render_frames_since_wd{ 0u };
inline std::atomic<uint64_t> g_text_integrity_delta{ 0ULL };
inline std::atomic<uint64_t> g_author_tag_delta{ 0ULL };
inline std::atomic<int64_t>  g_tamper_first_seen_sec{ 0 };
inline std::atomic<int64_t>  g_last_gate_full_hmac_ms{ 0 };
inline std::atomic<int64_t>  g_last_gate_pp_ed_ms{ 0 };
inline std::atomic<int64_t>  g_last_render_timer_sec{ 0 };
inline std::atomic<int64_t>  g_last_render_ed_sec{ 0 };
inline std::atomic<bool>     g_rotation_in_progress{ false };

inline void (*g_onProRvasLoaded)(const uint32_t rvas[12]) = nullptr;
inline void (*g_applyMaskedProPtrs)(const uintptr_t maskedPtrs[12]) = nullptr;
inline void (*g_onProRvasCleared)() = nullptr;
inline uintptr_t (*g_getIl2cppBase)() = nullptr;
inline uint64_t (*g_hashCriticalBss)() = nullptr;
inline void (*g_heartbeatCallback)(const std::string& key) = nullptr;
inline void (*g_pollMessagesCallback)(const std::string& key) = nullptr;
inline bool (*g_checkDecoyCanary)() = nullptr;

inline std::atomic<uint64_t> g_hwid_cell_a{ 0ULL };
inline std::atomic<uint64_t> g_hwid_cell_b{ 0ULL };
inline std::atomic<uint64_t> g_hwid_cell_mac{ 0ULL };
inline std::atomic<uint64_t> g_hwid_nonce{ 0ULL };
inline std::atomic<int>      g_hwid_sealed_tier{ 0 };

static inline bool rawStrContains(const char* hay, size_t hayLen, const char* needle) {
    if (!hay || !needle) return false;
    size_t nLen = strlen(needle);
    if (nLen == 0 || nLen > hayLen) return false;
    for (size_t i = 0; i + nLen <= hayLen; i++) {
        if (hay[i] == needle[0] && memcmp(hay + i, needle, nLen) == 0) return true;
    }
    return false;
}

inline bool hasArm64InlineHook(uintptr_t addr, uintptr_t expectedBase, int depth = 0) {
#if defined(__aarch64__) && !defined(__APPLE__)
    if (!addr || addr < 0x10000ULL) return true;
    const uint32_t* insns = reinterpret_cast<const uint32_t*>(addr);
    uint32_t i0 = insns[0];
    uint32_t i1 = insns[1];
    uint32_t i2 = insns[2];
    uint32_t i3 = insns[3];

    uint32_t arr[4] = { i0, i1, i2, i3 };
    for (int k = 0; k < 4; k++) {
        if ((arr[k] & 0xFFE0001Fu) == 0xD4200000u) return true;
    }

    auto isLdrBrStub = [](uint32_t a, uint32_t b) -> bool {
        bool isLdr16 = ((a & 0xFF00001Fu) == 0x58000010u);
        bool isLdr17 = ((a & 0xFF00001Fu) == 0x58000011u);
        if (isLdr16 && b == 0xD61F0200u) return true;
        if (isLdr17 && b == 0xD61F0220u) return true;
        return false;
    };
    auto isMovzMovkStub = [](uint32_t a, uint32_t b, uint32_t c, uint32_t d) -> bool {
        if ((a & 0xFF80001Eu) == 0xD2800010u && (b & 0xFF80001Eu) == 0xF2800010u) return true;
        if ((a & 0xFF800000u) == 0xD2800000u && (b & 0xFF800000u) == 0xF2800000u &&
            ((c & 0xFFFFFC1Fu) == 0xD61F0000u || (d & 0xFFFFFC1Fu) == 0xD61F0000u)) {
            return true;
        }
        return false;
    };

    if (isLdrBrStub(i0, i1) || isLdrBrStub(i1, i2)) return true;
    if (isMovzMovkStub(i0, i1, i2, i3) || isMovzMovkStub(i1, i2, i3, 0u)) return true;

    if (depth == 0) {
        uintptr_t b_pc = 0;
        uint32_t b_insn = 0;
        if ((i0 & 0xFC000000u) == 0x14000000u) {
            b_pc = addr;
            b_insn = i0;
        } else if (i0 == 0xD503245Fu && (i1 & 0xFC000000u) == 0x14000000u) {
            b_pc = addr + 4;
            b_insn = i1;
        }
        if (b_insn != 0) {
            int32_t simm26 = static_cast<int32_t>(b_insn & 0x03FFFFFFu);
            if (simm26 & 0x02000000) simm26 -= 0x04000000;
            uintptr_t target = static_cast<uintptr_t>(static_cast<int64_t>(b_pc) + static_cast<int64_t>(simm26) * 4LL);
            Dl_info tinfo{};
            if (!dladdr(reinterpret_cast<const void*>(target), &tinfo) ||
                reinterpret_cast<uintptr_t>(tinfo.dli_fbase) != expectedBase) {
                return true;
            }
            return hasArm64InlineHook(target, expectedBase, 1);
        }
    }
    return false;
#else
    (void)addr; (void)expectedBase; (void)depth;
    return false;
#endif
}

inline bool verifySystemFuncIntegrity(const void* fn) {
    if (!fn) return false;
    Dl_info info{};
    if (!dladdr(fn, &info) || !info.dli_fname || !info.dli_fbase) return false;
    auto sSys  = OBF_STACK("/system/");
    auto sApex = OBF_STACK("/apex/");
    if (strncmp(info.dli_fname, sSys.c_str(), 8) != 0 && strncmp(info.dli_fname, sApex.c_str(), 6) != 0) {
        return false;
    }
    return !hasArm64InlineHook(reinterpret_cast<uintptr_t>(fn), reinterpret_cast<uintptr_t>(info.dli_fbase), 0);
}

inline bool readNativeDrmUniqueId(std::string& outHex, bool& outTampered) {
    outHex.clear();
    outTampered = false;

    static void* s_drm_lib = nullptr;
    if (!s_drm_lib) {
        s_drm_lib = dlopen(OBF_STACK("/system/lib64/libmediandk.so").c_str(), RTLD_NOW);
        if (!s_drm_lib) {
            s_drm_lib = dlopen(OBF_STACK("libmediandk.so").c_str(), RTLD_NOW);
        }
    }
    if (!s_drm_lib) return false;

    struct LocalDrmByteArray {
        const uint8_t* ptr;
        size_t length;
    };

    typedef bool (*FnIsSupp)(const uint8_t*, const char*);
    typedef void* (*FnCreate)(const uint8_t*);
    typedef int (*FnGetProp)(void*, const char*, LocalDrmByteArray*);
    typedef void (*FnRelease)(void*);

    FnIsSupp  pIsSupp  = reinterpret_cast<FnIsSupp>(dlsym(s_drm_lib, OBF_STACK("AMediaDrm_isCryptoSchemeSupported").c_str()));
    FnCreate  pCreate  = reinterpret_cast<FnCreate>(dlsym(s_drm_lib, OBF_STACK("AMediaDrm_createByUUID").c_str()));
    FnGetProp pGetProp = reinterpret_cast<FnGetProp>(dlsym(s_drm_lib, OBF_STACK("AMediaDrm_getPropertyByteArray").c_str()));
    FnRelease pRelease = reinterpret_cast<FnRelease>(dlsym(s_drm_lib, OBF_STACK("AMediaDrm_release").c_str()));

    if (!pIsSupp || !pCreate || !pGetProp || !pRelease) {
        return false;
    }

    if (!verifySystemFuncIntegrity(reinterpret_cast<const void*>(pIsSupp)) ||
        !verifySystemFuncIntegrity(reinterpret_cast<const void*>(pCreate)) ||
        !verifySystemFuncIntegrity(reinterpret_cast<const void*>(pGetProp)) ||
        !verifySystemFuncIntegrity(reinterpret_cast<const void*>(pRelease))) {
        outTampered = true;
        g_text_integrity_delta.fetch_or(0xDEAD44524D484F4FULL, std::memory_order_relaxed);
        return false;
    }

    volatile uint64_t wm0 = 0x5A3C9E1B7482D04FULL;
    volatile uint64_t wm1 = 0x91D46E8A23F05B72ULL;
    volatile uint64_t wv0 = 0xCE4AD679A98BEFEDULL ^ wm0;
    volatile uint64_t wv1 = 0xED211DD5DC27C8A3ULL ^ wm1;

    volatile uint64_t pm0 = 0x3C71E92A8B45D61FULL;
    volatile uint64_t pm1 = 0xA8295F4D7C16E093ULL;
    volatile uint64_t wp0 = 0xE8419A9B356D5E3DULL ^ pm0;
    volatile uint64_t wp1 = 0x2CC4726E3CDD43B8ULL ^ pm1;

    uint8_t uuids[2][16];
    uint64_t tmp0 = wv0 ^ wm0, tmp1 = wv1 ^ wm1;
    memcpy(uuids[0], &tmp0, 8);
    memcpy(uuids[0] + 8, &tmp1, 8);
    tmp0 = wp0 ^ pm0; tmp1 = wp1 ^ pm1;
    memcpy(uuids[1], &tmp0, 8);
    memcpy(uuids[1] + 8, &tmp1, 8);
    tmp0 = 0; tmp1 = 0;
    wv0 = wv1 = wp0 = wp1 = 0;

    bool found = false;
    auto sProp = OBF_STACK("deviceUniqueId");
    for (int idx = 0; idx < 2 && !found; idx++) {
        if (pIsSupp(uuids[idx], nullptr)) {
            void* drm = pCreate(uuids[idx]);
            if (drm) {
                LocalDrmByteArray prop{ nullptr, 0 };
                int rc = pGetProp(drm, sProp.c_str(), &prop);
                if (rc == 0 && prop.ptr != nullptr && prop.length >= 8 && prop.length <= 256) {
                    bool seen[256] = { false };
                    int distinct = 0;
                    std::string hex;
                    hex.reserve(prop.length * 2);
                    char hb[3];
                    for (size_t i = 0; i < prop.length; i++) {
                        uint8_t b = prop.ptr[i];
                        if (!seen[b]) {
                            seen[b] = true;
                            distinct++;
                        }
                        snprintf(hb, sizeof(hb), "%02x", b);
                        hex += hb;
                    }
                    secureZero(hb, sizeof(hb));
                    if (distinct >= 4) {
                        outHex = hex;
                        found = true;
                    }
                }
                pRelease(drm);
            }
        }
    }

    secureZero(uuids, sizeof(uuids));
    return found;
}

inline std::string readImmutableSocAnchor() {
    std::string out;
#ifdef __APPLE__
    char buf[128] = {0};
    size_t sz = sizeof(buf);
    if (sysctlbyname("hw.machine", buf, &sz, nullptr, 0) == 0) out += buf;
    out += '|';
    sz = sizeof(buf);
    memset(buf, 0, sizeof(buf));
    if (sysctlbyname("hw.model", buf, &sz, nullptr, 0) == 0) out += buf;
    secureZero(buf, sizeof(buf));
#else
    auto s0 = OBF_STACK("ro.board.platform");
    auto s1 = OBF_STACK("ro.product.board");
    auto s2 = OBF_STACK("ro.boot.hardware");
    auto s3 = OBF_STACK("ro.hardware.chipname");
    auto s4 = OBF_STACK("ro.soc.model");
    const char* const socProps[5] = { s0.c_str(), s1.c_str(), s2.c_str(), s3.c_str(), s4.c_str() };
    char pbuf[PROP_VALUE_MAX] = { 0 };
    for (int i = 0; i < 5; i++) {
        memset(pbuf, 0, sizeof(pbuf));
        int len = __system_property_get(socProps[i], pbuf);
        if (i > 0) out += '|';
        if (len > 0) out.append(pbuf, (size_t)len);
    }
    secureZero(pbuf, sizeof(pbuf));
#endif
    return out;
}

inline void sealHwid64(uint64_t val64, int tier) {
    uint64_t nonce = g_hwid_nonce.load(std::memory_order_relaxed);
    if (nonce == 0ULL) {
        readRandomBytes(&nonce, sizeof(nonce));
        nonce ^= (rawMonoNs() * 0x9E3779B97F4A7C15ULL) ^ ((uint64_t)getpid() << 24) ^ 0x4B9E2D1A7F3C8503ULL;
        if (nonce == 0ULL) nonce = 0x6D2B79F5B5AD4E81ULL;
        uint64_t expected = 0ULL;
        if (!g_hwid_nonce.compare_exchange_strong(expected, nonce, std::memory_order_relaxed)) {
            nonce = expected;
        }
    }
    g_hwid_cell_a.store(val64 ^ nonce ^ 0xA5C39E71D2846BF1ULL, std::memory_order_relaxed);
    g_hwid_cell_b.store(rotr64_ce(val64, 29) ^ hash64_ce(nonce ^ 0x517CC1B727220A95ULL), std::memory_order_relaxed);
    g_hwid_cell_mac.store(hash64_ce(val64 ^ nonce ^ (uint64_t)tier ^ 0x8E9D4F2A7C1B603DULL), std::memory_order_relaxed);
    g_hwid_sealed_tier.store(tier, std::memory_order_release);
}

inline bool unsealHwid64(uint64_t& outVal64, int& outTier) {
    int tier = g_hwid_sealed_tier.load(std::memory_order_acquire);
    if (tier <= 0) {
        outTier = 0;
        outVal64 = 0ULL;
        return false;
    }
    uint64_t nonce = g_hwid_nonce.load(std::memory_order_relaxed);
    uint64_t ca = g_hwid_cell_a.load(std::memory_order_relaxed);
    uint64_t cb = g_hwid_cell_b.load(std::memory_order_relaxed);
    uint64_t cm = g_hwid_cell_mac.load(std::memory_order_relaxed);

    uint64_t val64 = ca ^ nonce ^ 0xA5C39E71D2846BF1ULL;
    uint64_t exp_b = rotr64_ce(val64, 29) ^ hash64_ce(nonce ^ 0x517CC1B727220A95ULL);
    uint64_t exp_m = hash64_ce(val64 ^ nonce ^ (uint64_t)tier ^ 0x8E9D4F2A7C1B603DULL);
    if ((cb ^ exp_b) != 0ULL || (cm ^ exp_m) != 0ULL) {
        g_text_integrity_delta.fetch_or(0xDEAD485749444D45ULL, std::memory_order_relaxed);
        outTier = 0;
        outVal64 = 0ULL;
        return false;
    }
    outVal64 = val64;
    outTier = tier;
    return true;
}

inline uint64_t currentHwidAnchor64(bool* outIsFullHardware = nullptr) {
    uint64_t v = 0ULL;
    int t = 0;
    if (unsealHwid64(v, t) && t > 0) {
        if (outIsFullHardware) *outIsFullHardware = true;
        return v;
    }
    if (outIsFullHardware) *outIsFullHardware = false;
    static std::atomic<uint64_t> s_soc_fallback{ 0ULL };
    uint64_t fb = s_soc_fallback.load(std::memory_order_relaxed);
    if (fb == 0ULL) {
        std::string soc = readImmutableSocAnchor();
        fb = fnv1a64(soc.data(), soc.size()) ^ 0x534F435F414E4348ULL;
        if (fb == 0ULL) fb = 0x534F435F414E4348ULL;
        secureZeroStr(soc);
        s_soc_fallback.store(fb, std::memory_order_relaxed);
    }
    return fb;
}

inline std::string formatHwid64(uint64_t val64) {
    char buf[17];
    snprintf(buf, sizeof(buf), "%016llX", (unsigned long long)val64);
    std::string out(buf, 16);
    secureZero(buf, sizeof(buf));
    return out;
}

struct SignedAuthSlotV6 {
    uint64_t magic;
    uint64_t seq;
    uint64_t epoch_nonce;
    uint64_t hwid64;
    uint64_t rva_mask64[2];
    uint32_t rva_parity;
    uint32_t hwid_is_full;

    uint64_t enc_state_packed;
    uint64_t enc_server_ts;
    uint64_t enc_activate_mono;
    uint64_t enc_pp_cert_exp;

    uint64_t enc_token_mix_lo;
    uint64_t enc_token_mix_hi;

    uint64_t enc_pro_lo;
    uint64_t enc_pro_hi;
    uint64_t enc_pp_lo;
    uint64_t enc_pp_hi;
    uint64_t pro_state_witness;
    uint64_t pp_state_witness;

    uint64_t vault_cells[16];
    uint64_t pp_cells[16];

    uint8_t  enc_pp_ephem[16];
    uint8_t  enc_pp_cert_sig[64];
    uint8_t  pp_cert_mac[32];
    uint64_t pp_ed_verified_mono;

    uint32_t enc_rvas[12];
    uint32_t rvas_present;

    uint8_t  enc_pro_key[96];
    uint32_t enc_pro_key_len;
    uint32_t reserved_pad;

    uint64_t elf_ed25519_proof;
    uint64_t seal_block_digest;
    uint64_t relro_digest;
    uint64_t callbacks_digest;
    uint64_t prev_callbacks_digest;
    uint64_t last_wd_mono_sec;
    uint64_t state_snapshot_mac64;

    uint8_t  state_hmac[32];
};

struct VaultPageV6 {
    uint64_t page_magic;
    uint64_t boot_nonce[4];
    uint8_t  boot_hmac_key[32];
    uint64_t boot_mono_ns;
    uint64_t elf_base;
    uint64_t relro_base;
    uint64_t relro_size;

    uint8_t  header_hmac[32];

    uint8_t  pending_cn_digest[32];
    uint64_t pending_cn_mono_sec;
    uint32_t pending_cn_active;
    std::atomic<uint32_t> active_idx;

    SignedAuthSlotV6 slots[2];
};

static_assert(sizeof(VaultPageV6) <= 4096, "VaultPageV6 must fit inside a single 4KB/16KB guard-paged mmap page");

inline std::mutex            g_vault_write_mtx;
inline std::atomic<uintptr_t> g_vault_ptr_masked{ 0 };
inline std::atomic<uint64_t>  g_vault_ptr_shadow{ 0 };
inline std::atomic<size_t>    g_vault_page_size{ 4096 };

inline constexpr uint64_t kSlotMagic = 0x5A4F565636534C54ULL;
inline constexpr uint64_t kPageMagic = 0x5A4F565636504147ULL;

__attribute__((always_inline)) inline uintptr_t getVaultPtrMask() noexcept {
    return reinterpret_cast<uintptr_t>(&g_seal_block) ^ static_cast<uintptr_t>(0x6E3C9A51D48F27B3ULL);
}

__attribute__((always_inline)) inline uint64_t packState64(uint8_t tier, uint8_t is_pp, uint16_t flags, int32_t days_left) noexcept {
    return static_cast<uint64_t>(tier) |
           (static_cast<uint64_t>(is_pp) << 8) |
           (static_cast<uint64_t>(flags) << 16) |
           (static_cast<uint64_t>(static_cast<uint32_t>(days_left)) << 32);
}

__attribute__((always_inline)) inline void unpackState64(uint64_t packed, uint8_t& tier, uint8_t& is_pp, uint16_t& flags, int32_t& days_left) noexcept {
    tier      = static_cast<uint8_t>(packed & 0xFFULL);
    is_pp     = static_cast<uint8_t>((packed >> 8) & 0xFFULL);
    flags     = static_cast<uint16_t>((packed >> 16) & 0xFFFFULL);
    days_left = static_cast<int32_t>(static_cast<uint32_t>((packed >> 32) & 0xFFFFFFFFULL));
}

__attribute__((always_inline)) inline uint64_t slotPad(const VaultPageV6* p, uint64_t epoch, uint64_t tag) noexcept {
    return crypto_prf64_ce(p->boot_nonce[0] ^ epoch, p->boot_nonce[1] ^ tag, p->boot_nonce[2] ^ tag);
}

inline uint64_t computeSealBlockDigest() noexcept {
    return fnv1a64(const_cast<const void*>(reinterpret_cast<const volatile void*>(&g_seal_block)), sizeof(TextSealBlockV5));
}

inline uint64_t computeCallbacksDigest() noexcept {
    uintptr_t ptrs[8] = {
        reinterpret_cast<uintptr_t>(g_onProRvasLoaded),
        reinterpret_cast<uintptr_t>(g_applyMaskedProPtrs),
        reinterpret_cast<uintptr_t>(g_onProRvasCleared),
        reinterpret_cast<uintptr_t>(g_getIl2cppBase),
        reinterpret_cast<uintptr_t>(g_hashCriticalBss),
        reinterpret_cast<uintptr_t>(g_heartbeatCallback),
        reinterpret_cast<uintptr_t>(g_pollMessagesCallback),
        reinterpret_cast<uintptr_t>(g_checkDecoyCanary)
    };
    uint64_t h = fnv1a64(ptrs, sizeof(ptrs));
    if (g_hashCriticalBss) {
        h ^= rotr64_ce(g_hashCriticalBss(), 19) * 0x9E3779B97F4A7C15ULL;
    }
    return h;
}

inline void discoverOwnElfAndRelro(uint64_t& outElfBase, uint64_t& outRelroBase, uint64_t& outRelroSize) noexcept {
    outElfBase = 0;
    outRelroBase = 0;
    outRelroSize = 0;
    Dl_info di{};
    if (!dladdr(reinterpret_cast<const void*>(&discoverOwnElfAndRelro), &di) || !di.dli_fbase) {
        return;
    }
    uintptr_t base = reinterpret_cast<uintptr_t>(di.dli_fbase);
    outElfBase = static_cast<uint64_t>(base);

#ifdef __APPLE__
    const struct mach_header_64* mh = reinterpret_cast<const struct mach_header_64*>(base);
    if (mh->magic != MH_MAGIC_64) return;
    intptr_t slide = 0;
    const uint8_t* ptr = reinterpret_cast<const uint8_t*>(mh + 1);
    for (uint32_t i = 0; i < mh->ncmds; ++i) {
        const struct load_command* lc = reinterpret_cast<const struct load_command*>(ptr);
        if (lc->cmd == LC_SEGMENT_64) {
            const struct segment_command_64* seg = reinterpret_cast<const struct segment_command_64*>(ptr);
            if (strcmp(seg->segname, "__TEXT") == 0) {
                slide = static_cast<intptr_t>(base) - static_cast<intptr_t>(seg->vmaddr);
            } else if (strcmp(seg->segname, "__DATA_CONST") == 0 && seg->vmsize >= 16 && seg->vmsize <= 0x400000ULL) {
                outRelroBase = static_cast<uint64_t>(seg->vmaddr + slide);
                outRelroSize = static_cast<uint64_t>(seg->vmsize);
                break;
            }
        }
        ptr += lc->cmdsize;
    }
#else
    const Elf64_Ehdr* eh = reinterpret_cast<const Elf64_Ehdr*>(base);
    if (eh->e_ident[0] != 0x7F || eh->e_ident[1] != 'E' || eh->e_ident[2] != 'L' || eh->e_ident[3] != 'F') {
        return;
    }
    if (eh->e_phoff == 0 || eh->e_phnum == 0 || eh->e_phnum > 64) {
        return;
    }
    const Elf64_Phdr* ph = reinterpret_cast<const Elf64_Phdr*>(base + eh->e_phoff);
    for (uint16_t i = 0; i < eh->e_phnum; ++i) {
        if (ph[i].p_type == PT_GNU_RELRO && ph[i].p_memsz >= 16 && ph[i].p_memsz <= 0x400000ULL) {
            outRelroBase = static_cast<uint64_t>(base + ph[i].p_vaddr);
            outRelroSize = static_cast<uint64_t>(ph[i].p_memsz);
            break;
        }
    }
#endif
}

inline uint64_t computeRelroDigest(uint64_t relroBase, uint64_t relroSize) noexcept {
    if (!relroBase || relroSize < 16 || relroSize > 0x400000ULL) return 0ULL;
    return fnv1a64(reinterpret_cast<const void*>(static_cast<uintptr_t>(relroBase)), static_cast<size_t>(relroSize));
}

inline void computeHeaderHmac(const VaultPageV6* p, uint8_t out[32]) noexcept {
    hmac_sha256_bytes(p->boot_hmac_key, sizeof(p->boot_hmac_key),
                      p, offsetof(VaultPageV6, header_hmac), out);
}

inline void deriveSlotHmacKey(const VaultPageV6* p, const SignedAuthSlotV6& s, uint8_t outKey[32]) noexcept {
    uint64_t padLo = slotPad(p, s.epoch_nonce, 0x1101ULL);
    uint64_t padHi = slotPad(p, s.epoch_nonce, 0x1102ULL);
    uint64_t tLo = s.enc_token_mix_lo ^ padLo;
    uint64_t tHi = s.enc_token_mix_hi ^ padHi;

    uint8_t material[32 + 8 * 5];
    memcpy(material + 0,  p->boot_hmac_key, 32);
    memcpy(material + 32, &s.hwid64, 8);
    memcpy(material + 40, &s.epoch_nonce, 8);
    memcpy(material + 48, &p->boot_mono_ns, 8);
    memcpy(material + 56, &tLo, 8);
    memcpy(material + 64, &tHi, 8);
    sha256_bytes(material, sizeof(material), outKey);
    secureZero(material, sizeof(material));
    tLo = tHi = 0ULL;
}

inline void computeSlotHmac(const VaultPageV6* p, const SignedAuthSlotV6& s, uint8_t out[32]) noexcept {
    uint8_t key[32];
    deriveSlotHmacKey(p, s, key);
    hmac_sha256_bytes(key, sizeof(key), &s, offsetof(SignedAuthSlotV6, state_hmac), out);
    secureZero(key, sizeof(key));
}

__attribute__((always_inline)) inline uint64_t computeFastStateSnapshotMac(const VaultPageV6* p, const SignedAuthSlotV6& s) noexcept {
    uint64_t h = fnv1a64(&s, offsetof(SignedAuthSlotV6, state_snapshot_mac64));
    uint64_t m = crypto_prf64_ce(p->boot_nonce[0] ^ s.epoch_nonce, p->boot_nonce[1] ^ s.hwid64, h ^ s.seq);
    return m ^ crypto_prf64_ce(s.enc_state_packed ^ s.seal_block_digest, s.relro_digest ^ s.callbacks_digest, p->boot_nonce[3]);
}

inline void cryptBytesWithPad(const VaultPageV6* p, uint64_t epoch, uint64_t domainTag, const uint8_t* in, uint8_t* out, size_t len) noexcept {
    for (size_t i = 0; i < len; ) {
        uint64_t blk = crypto_prf64_ce(p->boot_nonce[2] ^ epoch, p->boot_nonce[3] ^ domainTag, static_cast<uint64_t>(i));
        size_t chunk = (len - i < 8) ? (len - i) : 8;
        for (size_t j = 0; j < chunk; ++j) {
            out[i + j] = static_cast<uint8_t>(in[i + j] ^ static_cast<uint8_t>((blk >> (j * 8)) & 0xFFu));
        }
        i += chunk;
    }
}

inline void computeProPlusCertMac(
    const VaultPageV6* p,
    uint64_t epoch,
    uint64_t hwid64,
    uint64_t statePacked,
    int64_t certExp,
    const uint8_t ephemRaw[16],
    const uint8_t certSig[64],
    uint8_t outMac[32]
) noexcept {
    uint8_t kbuf[32 + 64 + 8];
    memcpy(kbuf, p->boot_hmac_key, 32);
    memcpy(kbuf + 32, certSig, 64);
    memcpy(kbuf + 96, &hwid64, 8);

    uint8_t msg[11 + 16 + 8 * 3];
    auto sDom = OBF_STACK("PP_GATE_V6|");
    memcpy(msg, sDom.c_str(), 11);
    memcpy(msg + 11, ephemRaw, 16);
    memcpy(msg + 27, &certExp, 8);
    memcpy(msg + 35, &statePacked, 8);
    memcpy(msg + 43, &epoch, 8);

    hmac_sha256_bytes(kbuf, sizeof(kbuf), msg, sizeof(msg), outMac);
    secureZero(kbuf, sizeof(kbuf));
    secureZero(msg, sizeof(msg));
}

inline VaultPageV6* getVaultPageUnsafe() noexcept {
    uintptr_t masked = g_vault_ptr_masked.load(std::memory_order_acquire);
    if (!masked) return nullptr;
    uintptr_t raw = masked ^ getVaultPtrMask();
    uint64_t expShadow = hash64_ce(static_cast<uint64_t>(raw) ^ 0x4D4D415056365054ULL);
    if (g_vault_ptr_shadow.load(std::memory_order_acquire) != expShadow) {
        g_text_integrity_delta.fetch_or(0xDEAD5641554C5450ULL, std::memory_order_relaxed);
        return nullptr;
    }
    return reinterpret_cast<VaultPageV6*>(raw);
}

inline void sealSlotAndFinalize(const VaultPageV6* p, SignedAuthSlotV6& s) noexcept {
    s.magic = kSlotMagic;
    s.state_snapshot_mac64 = computeFastStateSnapshotMac(p, s);
    computeSlotHmac(p, s, s.state_hmac);
}

inline VaultPageV6* ensureVaultPage() {
    VaultPageV6* existing = getVaultPageUnsafe();
    if (existing) return existing;

    std::lock_guard<std::mutex> lk(g_vault_write_mtx);
    existing = getVaultPageUnsafe();
    if (existing) return existing;

    long sysPg = sysconf(_SC_PAGESIZE);
    size_t pg = (sysPg >= 4096 && (sysPg & (sysPg - 1)) == 0) ? static_cast<size_t>(sysPg) : 4096u;
    g_vault_page_size.store(pg, std::memory_order_release);

    void* region = raw_mmap(nullptr, 3 * pg, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (region == MAP_FAILED || !region) {
        return nullptr;
    }
    VaultPageV6* page = reinterpret_cast<VaultPageV6*>(reinterpret_cast<uintptr_t>(region) + pg);
    if (raw_mprotect(page, pg, PROT_READ | PROT_WRITE) != 0) {
        return nullptr;
    }

    memset(page, 0, sizeof(VaultPageV6));
    page->page_magic = kPageMagic;
    readRandomBytes(page->boot_nonce, sizeof(page->boot_nonce));
    readRandomBytes(page->boot_hmac_key, sizeof(page->boot_hmac_key));
    page->boot_mono_ns = rawMonoNs();
    for (int i = 0; i < 4; ++i) {
        if (page->boot_nonce[i] == 0ULL) page->boot_nonce[i] = 0x9E3779B97F4A7C15ULL * (uint64_t)(i + 1);
    }

    discoverOwnElfAndRelro(page->elf_base, page->relro_base, page->relro_size);
    page->active_idx.store(0u, std::memory_order_relaxed);
    computeHeaderHmac(page, page->header_hmac);

    SignedAuthSlotV6& s0 = page->slots[0];
    uint64_t initEpoch = 0ULL;
    readRandomBytes(&initEpoch, sizeof(initEpoch));
    if (initEpoch == 0ULL) initEpoch = 0x6D2B79F5B5AD4E81ULL;

    s0.seq = 1ULL;
    s0.epoch_nonce = initEpoch;
    bool fullHw = false;
    s0.hwid64 = currentHwidAnchor64(&fullHw);
    s0.hwid_is_full = fullHw ? 1u : 0u;
    uint64_t packed0 = packState64(0u, 0u, 0u, 0);
    s0.enc_state_packed  = packed0 ^ slotPad(page, initEpoch, 0x2001ULL);
    s0.enc_server_ts     = 0ULL ^ slotPad(page, initEpoch, 0x2002ULL);
    s0.enc_activate_mono = static_cast<uint64_t>(rawMonoSec()) ^ slotPad(page, initEpoch, 0x2003ULL);
    s0.enc_pp_cert_exp   = 0ULL ^ slotPad(page, initEpoch, 0x2004ULL);
    s0.enc_token_mix_lo  = 0ULL ^ slotPad(page, initEpoch, 0x1101ULL);
    s0.enc_token_mix_hi  = 0ULL ^ slotPad(page, initEpoch, 0x1102ULL);
    s0.seal_block_digest = computeSealBlockDigest();
    s0.relro_digest      = computeRelroDigest(page->relro_base, page->relro_size);
    s0.callbacks_digest  = computeCallbacksDigest();
    s0.prev_callbacks_digest = s0.callbacks_digest;
    s0.last_wd_mono_sec  = static_cast<uint64_t>(rawMonoSec());
    sealSlotAndFinalize(page, s0);

    raw_mprotect(page, pg, PROT_READ);

    uintptr_t rawPtr = reinterpret_cast<uintptr_t>(page);
    g_vault_ptr_shadow.store(hash64_ce(static_cast<uint64_t>(rawPtr) ^ 0x4D4D415056365054ULL), std::memory_order_release);
    g_vault_ptr_masked.store(rawPtr ^ getVaultPtrMask(), std::memory_order_release);
    return page;
}

template <typename Fn>
inline bool mutateVaultSlot(Fn&& mutator) {
    VaultPageV6* page = ensureVaultPage();
    if (!page) return false;

    std::lock_guard<std::mutex> lk(g_vault_write_mtx);
    size_t pg = g_vault_page_size.load(std::memory_order_relaxed);
    if (raw_mprotect(page, pg, PROT_READ | PROT_WRITE) != 0) {
        return false;
    }

    uint32_t curIdx = page->active_idx.load(std::memory_order_relaxed) & 1u;
    uint32_t nxtIdx = curIdx ^ 1u;
    SignedAuthSlotV6 draft = page->slots[curIdx];
    draft.seq += 1ULL;

    bool ok = mutator(page, draft);
    if (ok) {
        sealSlotAndFinalize(page, draft);
        page->slots[nxtIdx] = draft;
        std::atomic_thread_fence(std::memory_order_release);
        page->active_idx.store(nxtIdx, std::memory_order_release);
    }
    secureZero(&draft, sizeof(draft));
    raw_mprotect(page, pg, PROT_READ);
    return ok;
}

inline bool verifyVaultHeaderAndSlotFull(const VaultPageV6* page, const SignedAuthSlotV6& s) noexcept {
    if (!page || page->page_magic != kPageMagic || s.magic != kSlotMagic) return false;
    uint8_t expHdr[32];
    computeHeaderHmac(page, expHdr);
    bool hdrOk = ct_memeq(expHdr, page->header_hmac, 32);
    secureZero(expHdr, sizeof(expHdr));
    if (!hdrOk) return false;

    uint64_t expFast = computeFastStateSnapshotMac(page, s);
    if (expFast != s.state_snapshot_mac64) return false;

    uint8_t expMac[32];
    computeSlotHmac(page, s, expMac);
    bool macOk = ct_memeq(expMac, s.state_hmac, 32);
    secureZero(expMac, sizeof(expMac));
    return macOk;
}

inline bool verifyVaultPageReadOnlyInMaps() {
    VaultPageV6* page = getVaultPageUnsafe();
    if (!page) return true;
    std::unique_lock<std::mutex> lk(g_vault_write_mtx, std::try_to_lock);
    if (!lk.owns_lock()) return true;

#ifdef __APPLE__
    vm_address_t addr = reinterpret_cast<vm_address_t>(page);
    vm_size_t size = 0;
    vm_region_basic_info_data_64_t info{};
    mach_msg_type_number_t count = VM_REGION_BASIC_INFO_COUNT_64;
    mach_port_t objName = MACH_PORT_NULL;
    if (vm_region_64(mach_task_self(), &addr, &size, VM_REGION_BASIC_INFO_64,
                     reinterpret_cast<vm_region_info_t>(&info), &count, &objName) == KERN_SUCCESS) {
        if ((info.protection & VM_PROT_WRITE) != 0) return false;
    }
    return true;
#else

    uintptr_t targetAddr = reinterpret_cast<uintptr_t>(page);
    long fd = raw_openat(AT_FDCWD, OBF_STACK("/proc/self/maps").c_str(), O_RDONLY, 0);
    if (fd < 0) return true;

    char buf[4096];
    std::string carry;
    long n = 0;
    bool found = false;
    bool isReadOnly = true;
    while ((n = raw_read((int)fd, buf, sizeof(buf) - 1)) > 0) {
        buf[n] = '\0';
        carry.append(buf, static_cast<size_t>(n));
        size_t nl = 0;
        while ((nl = carry.find('\n')) != std::string::npos) {
            std::string line = carry.substr(0, nl);
            carry.erase(0, nl + 1);
            unsigned long long start = 0, end = 0;
            char perms[8] = {0};
            if (sscanf(line.c_str(), "%llx-%llx %7s", &start, &end, perms) == 3) {
                if (targetAddr >= static_cast<uintptr_t>(start) && targetAddr < static_cast<uintptr_t>(end)) {
                    found = true;

                    if (perms[0] != 'r' || perms[1] != '-' || perms[2] != '-') {
                        isReadOnly = false;
                    }
                    break;
                }
            }
        }
        if (found) break;
        if (carry.size() > 1024) carry.clear();
    }
    raw_close((int)fd);
    secureZero(buf, sizeof(buf));
    secureZeroStr(carry);
    return isReadOnly;
#endif
}

inline bool isDebuggerOrFridaPresent() {
#ifdef __APPLE__
    int mib[4] = { CTL_KERN, KERN_PROC, KERN_PROC_PID, getpid() };
    struct kinfo_proc kp{};
    size_t sz = sizeof(kp);
    if (sysctl(mib, 4, &kp, &sz, nullptr, 0) == 0) {
        if ((kp.kp_proc.p_flag & P_TRACED) != 0) return true;
    }
    uint32_t cnt = _dyld_image_count();
    auto p1 = OBF_STACK("frida");
    for (uint32_t i = 0; i < cnt; ++i) {
        const char* nm = _dyld_get_image_name(i);
        if (nm && strstr(nm, p1.c_str()) != nullptr) return true;
    }
    return false;
#else
    long fd = raw_openat(AT_FDCWD, OBF_STACK("/proc/self/status").c_str(), O_RDONLY, 0);
    if (fd >= 0) {
        char buf[1536];
        long n = raw_read((int)fd, buf, sizeof(buf) - 1);
        raw_close((int)fd);
        if (n > 0) {
            buf[n] = '\0';
            auto sTp = OBF_STACK("TracerPid:");
            char* ptr = strstr(buf, sTp.c_str());
            if (ptr) {
                int pid = 0;
                if (sscanf(ptr + 10, "%d", &pid) == 1 && pid > 0) {
                    secureZero(buf, sizeof(buf));
                    return true;
                }
            }
        }
        secureZero(buf, sizeof(buf));
    }

    long mfd = raw_openat(AT_FDCWD, OBF_STACK("/proc/self/maps").c_str(), O_RDONLY, 0);
    if (mfd >= 0) {
        char mbuf[4096];
        long r = 0;
        auto p1 = OBF_STACK("frida-agent");
        auto p2 = OBF_STACK("frida-gadget");
        auto p3 = OBF_STACK("gum-js-loop");
        auto p4 = OBF_STACK("linjector");
        auto p5 = OBF_STACK("re.frida");
        while ((r = raw_read((int)mfd, mbuf, sizeof(mbuf) - 1)) > 0) {
            mbuf[r] = '\0';
            if (rawStrContains(mbuf, (size_t)r, p1.c_str()) ||
                rawStrContains(mbuf, (size_t)r, p2.c_str()) ||
                rawStrContains(mbuf, (size_t)r, p3.c_str()) ||
                rawStrContains(mbuf, (size_t)r, p4.c_str()) ||
                rawStrContains(mbuf, (size_t)r, p5.c_str())) {
                raw_close((int)mfd);
                secureZero(mbuf, sizeof(mbuf));
                return true;
            }
        }
        raw_close((int)mfd);
        secureZero(mbuf, sizeof(mbuf));
    }

    long dfd = raw_openat(AT_FDCWD, OBF_STACK("/proc/self/task").c_str(), O_RDONLY | O_DIRECTORY, 0);
    if (dfd >= 0) {
        char dbuf[2048];
        long nread = 0;
        auto t1 = OBF_STACK("gum-js-loop");
        auto t2 = OBF_STACK("pool-frida");
        auto t3 = OBF_STACK("gmain");
        auto t4 = OBF_STACK("gdbus");
        auto fmt = OBF_STACK("/proc/self/task/%s/comm");
        while ((nread = raw_getdents64((int)dfd, dbuf, sizeof(dbuf))) > 0) {
            for (long bpos = 0; bpos < nread; ) {
                auto* d = reinterpret_cast<linux_dirent64_min*>(dbuf + bpos);
                if (d->d_reclen == 0) break;
                if (d->d_name[0] >= '0' && d->d_name[0] <= '9') {
                    char commPath[96];
                    snprintf(commPath, sizeof(commPath), fmt.c_str(), d->d_name);
                    long cfd = raw_openat(AT_FDCWD, commPath, O_RDONLY, 0);
                    if (cfd >= 0) {
                        char cbuf[64];
                        long cn = raw_read((int)cfd, cbuf, sizeof(cbuf) - 1);
                        raw_close((int)cfd);
                        if (cn > 0) {
                            cbuf[cn] = '\0';
                            if (rawStrContains(cbuf, (size_t)cn, t1.c_str()) ||
                                rawStrContains(cbuf, (size_t)cn, t2.c_str()) ||
                                rawStrContains(cbuf, (size_t)cn, t3.c_str()) ||
                                rawStrContains(cbuf, (size_t)cn, t4.c_str())) {
                                raw_close((int)dfd);
                                secureZero(cbuf, sizeof(cbuf));
                                secureZero(dbuf, sizeof(dbuf));
                                return true;
                            }
                        }
                        secureZero(cbuf, sizeof(cbuf));
                    }
                    secureZero(commPath, sizeof(commPath));
                }
                bpos += d->d_reclen;
            }
        }
        raw_close((int)dfd);
        secureZero(dbuf, sizeof(dbuf));
    }

    return false;
#endif
}

inline uint64_t computeExpectedElfProof(const VaultPageV6* p, const SignedAuthSlotV6& s, const uint8_t pt0Sha[32]) noexcept {
    uint64_t shLo = 0ULL, shHi = 0ULL;
    memcpy(&shLo, pt0Sha, 8);
    memcpy(&shHi, pt0Sha + 8, 8);
    return crypto_prf64_ce(shLo ^ s.hwid64, shHi ^ p->boot_mono_ns, s.epoch_nonce ^ p->elf_base ^ 0x5EA1ED55C0DE7711ULL);
}

inline bool verifyFullElfEd25519(uintptr_t base, uint8_t outPt0Sha[32] = nullptr) {
    uint64_t mh = g_seal_block.magic_head;
    uint64_t mt = g_seal_block.magic_tail;
    uint32_t pt0_sz = g_seal_block.pt0_filesz;
    uint32_t i_off  = g_seal_block.init_offset;
    uint32_t i_sz   = g_seal_block.init_size;
    uint64_t i_exp  = g_seal_block.expected_init_hash;

    if (!base ||
        mh != 0x4A91F203C8E75B1DULL ||
        mt != 0x9C47E182B5D30F6AULL ||
        pt0_sz < 0x50000u ||
        pt0_sz > 0x04000000u ||
        i_sz < 8u ||
        i_sz > 0x2000u ||
        i_off < 0x1000u) {
        return false;
    }

    uint64_t h_init = 14695981039346656037ULL;
    for (uint32_t k = 0; k + 8 <= i_sz; k += 8) {
        uint64_t slot_val = *reinterpret_cast<const volatile uint64_t*>(base + (uintptr_t)i_off + (uintptr_t)k);
        uint64_t rel = (slot_val >= (uint64_t)base && (slot_val - (uint64_t)base) < 0x10000000ULL)
                       ? (slot_val - (uint64_t)base)
                       : slot_val;
        for (int b = 0; b < 8; b++) {
            h_init ^= ((rel >> (b * 8)) & 0xFFULL);
            h_init *= 1099511628211ULL;
        }
    }
    if (h_init != i_exp) {
        return false;
    }

    uint64_t localChunks[64];
    for (int i = 0; i < 64; i++) {
        localChunks[i] = g_seal_block.chunk_hashes[i];
    }
    uint8_t sig[64];
    for (int i = 0; i < 64; i++) {
        sig[i] = g_seal_block.elf_ed25519_sig[i];
    }

    uint8_t pt0_sha[32] = {0};
    uint8_t chunks_sha[32] = {0};
    sha256_bytes(reinterpret_cast<const void*>(base + 64u), (size_t)(pt0_sz - 64u), pt0_sha);
    sha256_bytes(localChunks, sizeof(localChunks), chunks_sha);

    uint8_t msg[95];
    auto sHdr = OBF_STACK("ZOV_ELF_V5|");
    memcpy(msg, sHdr.c_str(), 11);
    memcpy(msg + 11, pt0_sha, 32);
    memcpy(msg + 43, &pt0_sz, 4);
    memcpy(msg + 47, &i_off, 4);
    memcpy(msg + 51, &i_sz, 4);
    memcpy(msg + 55, &i_exp, 8);
    memcpy(msg + 63, chunks_sha, 32);

    uint8_t pub[32] = {0};
    getCodeSignPubKey(pub);
    bool ok = ed25519_tiny::verify(sig, msg, sizeof(msg), pub);

    if (ok && outPt0Sha) {
        memcpy(outPt0Sha, pt0_sha, 32);
    }

    secureZero(pub, sizeof(pub));
    secureZero(sig, sizeof(sig));
    secureZero(msg, sizeof(msg));
    secureZero(pt0_sha, sizeof(pt0_sha));
    secureZero(chunks_sha, sizeof(chunks_sha));
    secureZero(localChunks, sizeof(localChunks));
    return ok;
}

inline bool verifyProPlusCertEd25519Live(const VaultPageV6* page, const SignedAuthSlotV6& s) {
    if (!page || s.magic != kSlotMagic) return false;
    uint64_t packed = s.enc_state_packed ^ slotPad(page, s.epoch_nonce, 0x2001ULL);
    uint8_t tier = 0, is_pp = 0; uint16_t flags = 0; int32_t days = 0;
    unpackState64(packed, tier, is_pp, flags, days);
    if (tier != 3u || is_pp != 1u || (flags & kReqPpFlags) != kReqPpFlags) return false;

    int64_t certExp = static_cast<int64_t>(s.enc_pp_cert_exp ^ slotPad(page, s.epoch_nonce, 0x2004ULL));
    int64_t srvTs   = static_cast<int64_t>(s.enc_server_ts   ^ slotPad(page, s.epoch_nonce, 0x2002ULL));
    int64_t actMono = static_cast<int64_t>(s.enc_activate_mono ^ slotPad(page, s.epoch_nonce, 0x2003ULL));
    int64_t nowReal = rawRealSec();
    int64_t nowMono = rawMonoSec();

    if (certExp <= 0 || nowReal > certExp + 600) return false;
    if (srvTs > 0 && certExp > srvTs && (nowMono - actMono) > (certExp - srvTs + 600)) return false;

    uint8_t ephemRaw[16] = {0};
    uint8_t certSig[64]  = {0};
    cryptBytesWithPad(page, s.epoch_nonce, 0x3101ULL, s.enc_pp_ephem, ephemRaw, 16);
    cryptBytesWithPad(page, s.epoch_nonce, 0x3102ULL, s.enc_pp_cert_sig, certSig, 64);

    uint8_t expCertMac[32] = {0};
    computeProPlusCertMac(page, s.epoch_nonce, s.hwid64, packed, certExp, ephemRaw, certSig, expCertMac);
    bool macOk = ct_memeq(expCertMac, s.pp_cert_mac, 32);
    secureZero(expCertMac, sizeof(expCertMac));
    if (!macOk) {
        secureZero(ephemRaw, sizeof(ephemRaw));
        secureZero(certSig, sizeof(certSig));
        return false;
    }

    std::string ephemHex = bytesToHexLower(ephemRaw, 16);
    std::string pre = OBF_STACK("ZOV_CN_V5|").str() + ephemHex;
    std::string cn  = sha256_hex(pre.data(), pre.size()).substr(0, 16);
    std::string payload = OBF_STACK("PPCERT_V5|").str() + cn + "|" + std::to_string(certExp);

    uint8_t pubKey[32] = {0};
    getEd25519PubKey(pubKey);
    bool edOk = ed25519_tiny::verify(certSig, reinterpret_cast<const uint8_t*>(payload.data()), payload.size(), pubKey);

    secureZero(pubKey, sizeof(pubKey));
    secureZero(ephemRaw, sizeof(ephemRaw));
    secureZero(certSig, sizeof(certSig));
    secureZeroStr(ephemHex);
    secureZeroStr(pre);
    secureZeroStr(cn);
    secureZeroStr(payload);
    return edOk;
}

inline void flagTamper(uint64_t code) noexcept {
    g_text_integrity_delta.fetch_or(code, std::memory_order_relaxed);
    int64_t nowSec = rawMonoSec();
    int64_t expectedZero = 0;
    g_tamper_first_seen_sec.compare_exchange_strong(expectedZero, nowSec, std::memory_order_relaxed);
}

inline void clearSession();

inline void tickIntegrityCheck(bool forceNow = false) {
    static std::atomic<uint32_t> s_tick_counter{ 0 };
    uint32_t cnt = s_tick_counter.fetch_add(1, std::memory_order_relaxed);
    int64_t nowMonoSec = rawMonoSec();

    int64_t lastTimer = g_last_render_timer_sec.load(std::memory_order_relaxed);
    bool timerDue = (lastTimer == 0) || (nowMonoSec - lastTimer >= 5);
    if (!forceNow && !timerDue && (cnt & 63u) != 0u) {
        return;
    }
    if (timerDue) {
        g_last_render_timer_sec.store(nowMonoSec, std::memory_order_relaxed);
    }

    VaultPageV6* page = ensureVaultPage();
    uint64_t delta = 0ULL;

    if (!page) {
        delta |= 0xDEAD5641554C5430ULL;
    }

    if (g_seal_block.magic_head != 0x4A91F203C8E75B1DULL ||
        g_seal_block.magic_tail != 0x9C47E182B5D30F6AULL ||
        g_seal_block.pt0_filesz < 0x50000u ||
        g_seal_block.pt0_filesz > 0x04000000u) {
        delta |= 0xDEAD5345414C3030ULL;
    }

    Dl_info dl_info{};
    if (dladdr(reinterpret_cast<const void*>(&tickIntegrityCheck), &dl_info) && dl_info.dli_fbase) {
        uintptr_t base = reinterpret_cast<uintptr_t>(dl_info.dli_fbase);
        uint32_t pt0_sz = g_seal_block.pt0_filesz;

        int64_t lastEd = g_last_render_ed_sec.load(std::memory_order_relaxed);
        bool edDue = forceNow || (lastEd == 0) || (nowMonoSec - lastEd >= 25);
        if (edDue) {
            uint8_t pt0Sha[32] = {0};
            if (verifyFullElfEd25519(base, pt0Sha)) {
                g_last_render_ed_sec.store(nowMonoSec, std::memory_order_relaxed);

                if (page) {
                    uint32_t idx = page->active_idx.load(std::memory_order_acquire) & 1u;
                    uint64_t curProof = page->slots[idx].elf_ed25519_proof;
                    uint64_t expProof = computeExpectedElfProof(page, page->slots[idx], pt0Sha);
                    if (curProof == 0ULL) {
                        mutateVaultSlot([&](VaultPageV6* vp, SignedAuthSlotV6& d) -> bool {
                            d.elf_ed25519_proof = computeExpectedElfProof(vp, d, pt0Sha);
                            d.seal_block_digest = computeSealBlockDigest();
                            d.relro_digest = computeRelroDigest(vp->relro_base, vp->relro_size);
                            return true;
                        });
                    } else if (curProof != expProof) {
                        delta |= 0xDEADED25519FA12ULL;
                    }
                }
            } else {
                delta |= 0xDEADED25519FA11ULL;
            }
            secureZero(pt0Sha, sizeof(pt0Sha));
        }

        if (delta == 0ULL && pt0_sz >= 0x50000u && pt0_sz <= 0x04000000u) {

            uint32_t idxA = cnt & 63u;
            uint32_t idxB = (cnt * 13u + 7u) & 63u;
            uint32_t idxs[2] = { idxA, idxB };
            uint64_t body_sz = static_cast<uint64_t>(pt0_sz - 64u);
            for (int j = 0; j < 2; j++) {
                uint32_t idx = idxs[j];
                uint64_t s_start = 64ULL + (static_cast<uint64_t>(idx) * body_sz) / 64ULL;
                uint64_t s_end   = 64ULL + (static_cast<uint64_t>(idx + 1u) * body_sz) / 64ULL;
                if (s_end > s_start && s_end <= pt0_sz) {
                    uint64_t h = fnv1a64(reinterpret_cast<const void*>(base + static_cast<uintptr_t>(s_start)),
                                         static_cast<size_t>(s_end - s_start));
                    delta |= (h ^ g_seal_block.chunk_hashes[idx]);
                } else {
                    delta |= 0xDEAD534C49434530ULL;
                }
            }
        }

        if (hasArm64InlineHook(reinterpret_cast<uintptr_t>(&isDebuggerOrFridaPresent), base, 0) ||
            hasArm64InlineHook(reinterpret_cast<uintptr_t>(&tickIntegrityCheck), base, 0) ||
            hasArm64InlineHook(reinterpret_cast<uintptr_t>(&verifyFullElfEd25519), base, 0)) {
            delta |= 0xDEAD484F4F4B4954ULL;
        }
    } else {
        delta |= 0xDEAD444C41444452ULL;
    }

    if (page && (forceNow || timerDue)) {
        uint32_t idx = page->active_idx.load(std::memory_order_acquire) & 1u;
        const SignedAuthSlotV6& s = page->slots[idx];
        if (!verifyVaultHeaderAndSlotFull(page, s)) {
            delta |= 0xDEAD484D41435636ULL;
        } else {

            if (s.seal_block_digest != 0ULL && computeSealBlockDigest() != s.seal_block_digest) {
                delta |= 0xDEAD5345414C4441ULL;
            }

            if (page->relro_base != 0ULL && s.relro_digest != 0ULL &&
                computeRelroDigest(page->relro_base, page->relro_size) != s.relro_digest) {
                delta |= 0xDEAD52454C524F36ULL;
            }

            uint64_t packed = s.enc_state_packed ^ slotPad(page, s.epoch_nonce, 0x2001ULL);
            uint8_t tier = 0, is_pp = 0; uint16_t flags = 0; int32_t days = 0;
            unpackState64(packed, tier, is_pp, flags, days);

            if (tier >= 2u && !g_rotation_in_progress.load(std::memory_order_acquire) && s.callbacks_digest != 0ULL) {
                uint64_t liveCb = computeCallbacksDigest();
                if (liveCb != s.callbacks_digest && liveCb != s.prev_callbacks_digest) {
                    delta |= 0xDEAD425353505452ULL;
                }
            }

            if (s.last_wd_mono_sec > 0ULL &&
                g_render_frames_since_wd.load(std::memory_order_relaxed) > 600u &&
                nowMonoSec > static_cast<int64_t>(s.last_wd_mono_sec) + 22) {
                delta |= 0xDEAD574454494D45ULL;
            }

            if (tier == 3u || is_pp != 0u) {
                if (!verifyProPlusCertEd25519Live(page, s)) {
                    delta |= 0xDEAD505043455254ULL;
                }
            }
        }
        if (!verifyVaultPageReadOnlyInMaps()) {
            delta |= 0xDEAD4D50524F5457ULL;
        }
    }

    if (!verifySystemFuncIntegrity(reinterpret_cast<const void*>(&dladdr)) ||
        !verifySystemFuncIntegrity(reinterpret_cast<const void*>(&pthread_create))) {
        delta |= 0xDEAD535953484F4FULL;
    }

    if (g_render_frames_since_wd.load(std::memory_order_relaxed) > 3600u) {
        delta |= 0xDEAD574457445744ULL;
    }

    if (isDebuggerOrFridaPresent()) {
        delta |= 0xDEAD1337CAFEBEEFULL;
    }

    if (g_checkDecoyCanary && g_checkDecoyCanary()) {
        delta |= 0xDEAD484F4E455950ULL;
    }

    if (delta != 0ULL) {
        flagTamper(delta);
    } else if (forceNow) {

        if (g_tamper_first_seen_sec.load(std::memory_order_relaxed) == 0) {
            g_text_integrity_delta.store(0ULL, std::memory_order_relaxed);
        }
    }
}

__attribute__((always_inline)) inline uint64_t currentIntegrityDelta() {
    uint64_t d = g_text_integrity_delta.load(std::memory_order_relaxed) |
                 g_author_tag_delta.load(std::memory_order_relaxed);
    if (g_render_frames_since_wd.load(std::memory_order_relaxed) > 3600u) {
        d |= 0xDEAD574457445744ULL;
    }
    return d;
}

inline void notifyRenderFrame() {
    g_render_frames_since_wd.fetch_add(1u, std::memory_order_relaxed);
    OBF_SCRUB_TLS();
}

inline void verifyAuthorWatermark(const char* wmTitle) {
    uint64_t h = fnv1a64_str(wmTitle);

    if (h != 0x730C58934BAFB13EULL && h != 0x2D7BE1499B6140ABULL && h != 0x385663A867667CDDULL) {
        g_author_tag_delta.fetch_or((h ^ 0x730C58934BAFB13EULL) | 0xA001ULL, std::memory_order_relaxed);
    }
}

inline void verifyAuthorTg(const char* tgStr) {
    uint64_t h = fnv1a64_str(tgStr);

    if (h != 0xC51CAE31E99969C8ULL && h != 0x7E4A658AF4B1A3E0ULL) {
        g_author_tag_delta.fetch_or((h ^ 0xC51CAE31E99969C8ULL) | 0xA002ULL, std::memory_order_relaxed);
    }
}

inline bool readVerifiedState(uint8_t& outTier, uint8_t& outIsPp, uint16_t& outFlags, int32_t& outDays) {
    outTier = 0; outIsPp = 0; outFlags = 0; outDays = 0;
    VaultPageV6* page = ensureVaultPage();
    if (!page) return false;
    uint32_t idx = page->active_idx.load(std::memory_order_acquire) & 1u;
    const SignedAuthSlotV6& s = page->slots[idx];
    if (!verifyVaultHeaderAndSlotFull(page, s)) {
        flagTamper(0xDEAD53544154454DULL);
        return false;
    }
    uint64_t packed = s.enc_state_packed ^ slotPad(page, s.epoch_nonce, 0x2001ULL);
    unpackState64(packed, outTier, outIsPp, outFlags, outDays);
    return true;
}

inline int getVersionMode() {
    uint8_t tier = 0, is_pp = 0; uint16_t flags = 0; int32_t days = 0;
    if (!readVerifiedState(tier, is_pp, flags, days)) return 1;
    if (tier == 0u) return 0;
    if (tier == 1u) return 1;
    if ((tier == 2u || tier == 3u) && (flags & kReqProFlags) == kReqProFlags && currentIntegrityDelta() == 0ULL) {
        return 2;
    }
    return 1;
}

inline void setFreeMode() {
    mutateVaultSlot([&](VaultPageV6* vp, SignedAuthSlotV6& d) -> bool {
        uint64_t newEpoch = 0ULL;
        readRandomBytes(&newEpoch, sizeof(newEpoch));
        if (newEpoch == 0ULL) newEpoch = d.epoch_nonce ^ 0x9E3779B97F4A7C15ULL;

        uint8_t keyTmp[96] = {0};
        uint32_t kLen = (d.enc_pro_key_len <= 95u) ? d.enc_pro_key_len : 0u;
        if (kLen > 0u) {
            cryptBytesWithPad(vp, d.epoch_nonce, 0x4101ULL, d.enc_pro_key, keyTmp, kLen);
        }

        uint64_t savedSeal = d.seal_block_digest;
        uint64_t savedRelro = d.relro_digest;
        uint64_t savedWd = d.last_wd_mono_sec;
        uint64_t savedSeq = d.seq;
        memset(&d, 0, sizeof(d));
        d.seq = savedSeq;
        d.epoch_nonce = newEpoch;
        bool fullHw = false;
        d.hwid64 = currentHwidAnchor64(&fullHw);
        d.hwid_is_full = fullHw ? 1u : 0u;
        d.enc_state_packed  = packState64(1u, 0u, 0u, 0) ^ slotPad(vp, newEpoch, 0x2001ULL);
        d.enc_server_ts     = 0ULL ^ slotPad(vp, newEpoch, 0x2002ULL);
        d.enc_activate_mono = static_cast<uint64_t>(rawMonoSec()) ^ slotPad(vp, newEpoch, 0x2003ULL);
        d.enc_pp_cert_exp   = 0ULL ^ slotPad(vp, newEpoch, 0x2004ULL);
        d.enc_token_mix_lo  = 0ULL ^ slotPad(vp, newEpoch, 0x1101ULL);
        d.enc_token_mix_hi  = 0ULL ^ slotPad(vp, newEpoch, 0x1102ULL);
        if (kLen > 0u) {
            cryptBytesWithPad(vp, newEpoch, 0x4101ULL, keyTmp, d.enc_pro_key, kLen);
            d.enc_pro_key_len = kLen;
        }
        secureZero(keyTmp, sizeof(keyTmp));
        d.seal_block_digest = savedSeal ? savedSeal : computeSealBlockDigest();
        d.relro_digest      = savedRelro ? savedRelro : computeRelroDigest(vp->relro_base, vp->relro_size);
        d.callbacks_digest  = computeCallbacksDigest();
        d.prev_callbacks_digest = d.callbacks_digest;
        d.last_wd_mono_sec  = savedWd ? savedWd : static_cast<uint64_t>(rawMonoSec());
        return true;
    });
}

inline int getDaysLeft() {
    uint8_t tier = 0, is_pp = 0; uint16_t flags = 0; int32_t days = 0;
    if (!readVerifiedState(tier, is_pp, flags, days)) return 0;
    if ((tier != 2u && tier != 3u) || currentIntegrityDelta() != 0ULL) return 0;
    return days;
}

inline bool isLifetimePlan() {
    uint8_t tier = 0, is_pp = 0; uint16_t flags = 0; int32_t days = 0;
    if (!readVerifiedState(tier, is_pp, flags, days)) return false;
    if ((tier != 2u && tier != 3u) || currentIntegrityDelta() != 0ULL) return false;
    return (flags & kFlagLifetime) != 0u;
}

inline bool hasProKey() {
    VaultPageV6* page = ensureVaultPage();
    if (!page) return false;
    uint32_t idx = page->active_idx.load(std::memory_order_acquire) & 1u;
    const SignedAuthSlotV6& s = page->slots[idx];
    if (!verifyVaultHeaderAndSlotFull(page, s)) return false;
    return s.enc_pro_key_len > 0u && s.enc_pro_key_len <= 95u;
}

inline std::string getProKeyCopy() {
    VaultPageV6* page = ensureVaultPage();
    if (!page) return "";
    uint32_t idx = page->active_idx.load(std::memory_order_acquire) & 1u;
    const SignedAuthSlotV6& s = page->slots[idx];
    if (!verifyVaultHeaderAndSlotFull(page, s)) return "";
    uint32_t len = s.enc_pro_key_len;
    if (len == 0u || len > 95u) return "";
    char buf[96] = {0};
    cryptBytesWithPad(page, s.epoch_nonce, 0x4101ULL, s.enc_pro_key, reinterpret_cast<uint8_t*>(buf), len);
    buf[len] = '\0';
    std::string out(buf, len);
    secureZero(buf, sizeof(buf));
    return out;
}

inline std::string getProKeyMasked() {
    std::string k = getProKeyCopy();
    if (k.empty()) return "";
    std::string masked;
    if (k.size() <= 8) {
        masked = OBF_STACK("****-****").str();
    } else {
        masked = k.substr(0, 4) + OBF_STACK("-****-").str() + k.substr(k.size() - 4);
    }
    secureZeroStr(k);
    return masked;
}

inline void setProKeyInput(const char* rawKey, size_t len) {
    if (!rawKey) len = 0;
    if (len > 95) len = 95;
    mutateVaultSlot([&](VaultPageV6* vp, SignedAuthSlotV6& d) -> bool {
        memset(d.enc_pro_key, 0, sizeof(d.enc_pro_key));
        d.enc_pro_key_len = static_cast<uint32_t>(len);
        if (len > 0) {
            cryptBytesWithPad(vp, d.epoch_nonce, 0x4101ULL,
                              reinterpret_cast<const uint8_t*>(rawKey), d.enc_pro_key, len);
        }
        return true;
    });
}

inline void clearSession() {
    if (g_onProRvasCleared) {
        g_onProRvasCleared();
    }
    mutateVaultSlot([&](VaultPageV6* vp, SignedAuthSlotV6& d) -> bool {
        uint64_t oldPacked = d.enc_state_packed ^ slotPad(vp, d.epoch_nonce, 0x2001ULL);
        uint8_t oldTier = static_cast<uint8_t>(oldPacked & 0xFFULL);
        uint8_t newTier = (oldTier == 0u) ? 0u : 1u;

        uint8_t keyTmp[96] = {0};
        uint32_t kLen = (d.enc_pro_key_len <= 95u) ? d.enc_pro_key_len : 0u;
        if (kLen > 0u) {
            cryptBytesWithPad(vp, d.epoch_nonce, 0x4101ULL, d.enc_pro_key, keyTmp, kLen);
        }

        uint64_t newEpoch = 0ULL;
        readRandomBytes(&newEpoch, sizeof(newEpoch));
        if (newEpoch == 0ULL) newEpoch = d.epoch_nonce ^ 0xBF58476D1CE4E5B9ULL;

        uint64_t savedSeal = d.seal_block_digest;
        uint64_t savedRelro = d.relro_digest;
        uint64_t savedWd = d.last_wd_mono_sec;
        uint64_t savedSeq = d.seq;

        memset(&d, 0, sizeof(d));
        d.seq = savedSeq;
        d.epoch_nonce = newEpoch;
        bool fullHw = false;
        d.hwid64 = currentHwidAnchor64(&fullHw);
        d.hwid_is_full = fullHw ? 1u : 0u;
        d.enc_state_packed  = packState64(newTier, 0u, 0u, 0) ^ slotPad(vp, newEpoch, 0x2001ULL);
        d.enc_server_ts     = 0ULL ^ slotPad(vp, newEpoch, 0x2002ULL);
        d.enc_activate_mono = static_cast<uint64_t>(rawMonoSec()) ^ slotPad(vp, newEpoch, 0x2003ULL);
        d.enc_pp_cert_exp   = 0ULL ^ slotPad(vp, newEpoch, 0x2004ULL);
        d.enc_token_mix_lo  = 0ULL ^ slotPad(vp, newEpoch, 0x1101ULL);
        d.enc_token_mix_hi  = 0ULL ^ slotPad(vp, newEpoch, 0x1102ULL);
        if (kLen > 0u) {
            cryptBytesWithPad(vp, newEpoch, 0x4101ULL, keyTmp, d.enc_pro_key, kLen);
            d.enc_pro_key_len = kLen;
        }
        secureZero(keyTmp, sizeof(keyTmp));
        d.seal_block_digest = savedSeal ? savedSeal : computeSealBlockDigest();
        d.relro_digest      = savedRelro ? savedRelro : computeRelroDigest(vp->relro_base, vp->relro_size);
        d.callbacks_digest  = computeCallbacksDigest();
        d.prev_callbacks_digest = d.callbacks_digest;
        d.last_wd_mono_sec  = savedWd ? savedWd : static_cast<uint64_t>(rawMonoSec());
        return true;
    });

    opt_anti_ban = false;
    opt_anti_kick = false;
}

inline void onIl2cppReady(uintptr_t il2cppBase) {
    if (!il2cppBase || !g_applyMaskedProPtrs) return;
    VaultPageV6* page = ensureVaultPage();
    if (!page || currentIntegrityDelta() != 0ULL) return;

    g_rotation_in_progress.store(true, std::memory_order_release);
    mutateVaultSlot([&](VaultPageV6* vp, SignedAuthSlotV6& d) -> bool {
        if (!verifyVaultHeaderAndSlotFull(vp, d)) return false;
        if (d.rvas_present != 0xA55A6C33u) return false;

        uint32_t rvas[12] = {0};
        cryptBytesWithPad(vp, d.epoch_nonce, 0x5101ULL,
                          reinterpret_cast<const uint8_t*>(d.enc_rvas),
                          reinterpret_cast<uint8_t*>(rvas), sizeof(rvas));

        uint32_t parity = d.rva_parity & 1u;
        uint64_t mask = d.rva_mask64[parity] & 0x0000FFFFFFFFFFFFULL;
        uintptr_t parityTag = parity ? kMaskedParityBit : 0ULL;
        uintptr_t maskedPtrs[12] = {0};
        for (int i = 0; i < 12; ++i) {
            uintptr_t realPtr = rvas[i] ? (il2cppBase + static_cast<uintptr_t>(rvas[i])) : 0;
            maskedPtrs[i] = realPtr ? ((realPtr ^ static_cast<uintptr_t>(mask)) | kMaskedPtrTag | parityTag) : 0;
        }
        secureZero(rvas, sizeof(rvas));

        d.prev_callbacks_digest = d.callbacks_digest;
        g_applyMaskedProPtrs(maskedPtrs);
        secureZero(maskedPtrs, sizeof(maskedPtrs));

        d.callbacks_digest = computeCallbacksDigest();
        uint64_t packed = d.enc_state_packed ^ slotPad(vp, d.epoch_nonce, 0x2001ULL);
        uint8_t tier = 0, is_pp = 0; uint16_t flags = 0; int32_t days = 0;
        unpackState64(packed, tier, is_pp, flags, days);
        flags |= kFlagRvasBound;
        uint64_t newPacked = packState64(tier, is_pp, flags, days);
        d.enc_state_packed = newPacked ^ slotPad(vp, d.epoch_nonce, 0x2001ULL);

        uint64_t rawProLo = d.enc_pro_lo ^ slotPad(vp, d.epoch_nonce, 0x2101ULL);
        uint64_t rawProHi = d.enc_pro_hi ^ slotPad(vp, d.epoch_nonce, 0x2102ULL);
        uint64_t rawPpLo  = d.enc_pp_lo  ^ slotPad(vp, d.epoch_nonce, 0x2103ULL);
        uint64_t rawPpHi  = d.enc_pp_hi  ^ slotPad(vp, d.epoch_nonce, 0x2104ULL);

        if (tier == 3u && is_pp == 1u) {
            uint8_t ephemRaw[16] = {0}, certSig[64] = {0};
            cryptBytesWithPad(vp, d.epoch_nonce, 0x3101ULL, d.enc_pp_ephem, ephemRaw, 16);
            cryptBytesWithPad(vp, d.epoch_nonce, 0x3102ULL, d.enc_pp_cert_sig, certSig, 64);
            int64_t certExp = static_cast<int64_t>(d.enc_pp_cert_exp ^ slotPad(vp, d.epoch_nonce, 0x2004ULL));
            computeProPlusCertMac(vp, d.epoch_nonce, d.hwid64, newPacked, certExp, ephemRaw, certSig, d.pp_cert_mac);
            secureZero(ephemRaw, sizeof(ephemRaw));
            secureZero(certSig, sizeof(certSig));
        }

        uint64_t snapSeed = crypto_prf64_ce(newPacked ^ d.hwid64, vp->boot_nonce[0] ^ d.epoch_nonce, d.seal_block_digest ^ d.relro_digest);
        d.pro_state_witness = rawProLo ^ crypto_prf64_ce(rawProLo ^ newPacked, rawProHi ^ d.hwid64, snapSeed ^ vp->boot_nonce[0] ^ d.epoch_nonce);
        uint64_t ppMacFold = fold256To64(d.pp_cert_mac);
        d.pp_state_witness  = (tier == 3u)
            ? (rawPpLo ^ crypto_prf64_ce(rawPpLo ^ newPacked, rawPpHi ^ d.hwid64, ppMacFold ^ vp->boot_nonce[1] ^ d.epoch_nonce))
            : 0ULL;

        for (int i = 0; i < 16; ++i) {
            uint64_t cellSalt   = 0x9E3779B97F4A7C15ULL * static_cast<uint64_t>(i + 1) ^ 0x4F1BBCDC85EBCA6BULL;
            uint64_t ppCellSalt = 0xD6E8FEB86659FD93ULL * static_cast<uint64_t>(i + 1) ^ 0x71D3A9C5E8024B6FULL;
            uint64_t cellBind   = crypto_prf64_ce(newPacked ^ d.hwid64, d.epoch_nonce, cellSalt);
            d.vault_cells[i] = crypto_prf64_ce(rawProLo, rawProHi, cellSalt) ^ vp->boot_nonce[0] ^ cellBind;
            d.pp_cells[i]    = (tier == 3u)
                ? (crypto_prf64_ce(rawPpLo, rawPpHi, ppCellSalt) ^ vp->boot_nonce[1] ^ crypto_prf64_ce(newPacked ^ ppMacFold, d.epoch_nonce, ppCellSalt))
                : 0ULL;
        }
        rawProLo = rawProHi = rawPpLo = rawPpHi = 0ULL;
        return true;
    });
    g_rotation_in_progress.store(false, std::memory_order_release);
}

__attribute__((always_inline)) inline bool verifyPreGatePro(
    const VaultPageV6*& outPage,
    const SignedAuthSlotV6*& outSlot,
    uint64_t& outPacked,
    uint64_t& outEffProLo,
    uint64_t& outEffProHi,
    uint64_t& outDelta
) noexcept {
    outDelta = currentIntegrityDelta();
    outPage = getVaultPageUnsafe();
    if (!outPage || outPage->page_magic != kPageMagic) {
        outDelta |= 0xDEAD5641554C5431ULL;
        return false;
    }
    uint32_t idx = outPage->active_idx.load(std::memory_order_acquire) & 1u;
    const SignedAuthSlotV6& s = outPage->slots[idx];
    outSlot = &s;
    if (s.magic != kSlotMagic) {
        outDelta |= 0xDEAD534C4F543031ULL;
        return false;
    }

    uint64_t expSnap = computeFastStateSnapshotMac(outPage, s);
    outDelta |= (expSnap ^ s.state_snapshot_mac64);

    outPacked = s.enc_state_packed ^ slotPad(outPage, s.epoch_nonce, 0x2001ULL);
    uint8_t tier = 0, is_pp = 0; uint16_t flags = 0; int32_t days = 0;
    unpackState64(outPacked, tier, is_pp, flags, days);

    if (is_pp > 1u || tier != static_cast<uint8_t>(2u + is_pp)) {
        outDelta |= 0xDEAD544945523031ULL;
        return false;
    }
    if ((flags & kReqProFlags) != kReqProFlags) {
        outDelta |= 0xDEAD464C41473031ULL;
        return false;
    }
    bool isLt = (flags & kFlagLifetime) != 0u;
    if (!isLt && (days < 0 || days > 36500)) {
        outDelta |= 0xDEAD444159533031ULL;
        return false;
    }

    uint64_t liveHwid = 0ULL;
    int hwTier = 0;
    if (s.hwid_is_full != 1u || !unsealHwid64(liveHwid, hwTier) || hwTier <= 0 || liveHwid != s.hwid64) {
        outDelta |= 0xDEAD485749443031ULL;
        return false;
    }

    int64_t nowMs = rawMonoMs();
    int64_t lastHmac = g_last_gate_full_hmac_ms.load(std::memory_order_relaxed);
    if (nowMs - lastHmac >= 250 || nowMs < lastHmac) {
        if (!verifyVaultHeaderAndSlotFull(outPage, s)) {
            flagTamper(0xDEAD484D41434736ULL);
            outDelta |= 0xDEAD484D41434736ULL;
            return false;
        }
        g_last_gate_full_hmac_ms.store(nowMs, std::memory_order_relaxed);
    }

    uint64_t rawProLo = s.enc_pro_lo ^ slotPad(outPage, s.epoch_nonce, 0x2101ULL);
    uint64_t rawProHi = s.enc_pro_hi ^ slotPad(outPage, s.epoch_nonce, 0x2102ULL);
    uint64_t snapSeed = crypto_prf64_ce(outPacked ^ liveHwid, outPage->boot_nonce[0] ^ s.epoch_nonce, s.seal_block_digest ^ s.relro_digest);
    uint64_t witnessKey = crypto_prf64_ce(rawProLo ^ outPacked, rawProHi ^ liveHwid, snapSeed ^ outPage->boot_nonce[0] ^ s.epoch_nonce);

    outEffProLo = (s.pro_state_witness ^ witnessKey) ^ outDelta;
    outEffProHi = rawProHi ^ outDelta;
    return (outDelta == 0ULL);
}

template <int CELL_IDX, uint32_t SALT>
__attribute__((always_inline)) inline bool checkProVault() {
    const VaultPageV6* page = nullptr;
    const SignedAuthSlotV6* slot = nullptr;
    uint64_t packed = 0ULL, effProLo = 0ULL, effProHi = 0ULL, delta = 0ULL;
    if (!verifyPreGatePro(page, slot, packed, effProLo, effProHi, delta)) {
        return false;
    }

    constexpr uint64_t cell_salt = 0x9E3779B97F4A7C15ULL * static_cast<uint64_t>((CELL_IDX & 15) + 1) ^ 0x4F1BBCDC85EBCA6BULL;
    constexpr uint64_t salt64 = (static_cast<uint64_t>(SALT) << 32) | static_cast<uint64_t>(SALT ^ 0x5A3C96E1u);
    constexpr uint64_t exp_cell = std::integral_constant<uint64_t, crypto_prf64_ce(kTargetProLo, kTargetProHi, cell_salt) ^ static_cast<uint64_t>(SALT)>::value;
    constexpr uint64_t exp_tag  = std::integral_constant<uint64_t, crypto_prf64_ce(kTargetProLo, kTargetProHi, salt64)>::value;

    uint64_t cellBind  = crypto_prf64_ce(packed ^ slot->hwid64, slot->epoch_nonce, cell_salt);
    uint64_t live_cell = ((slot->vault_cells[CELL_IDX & 15] ^ page->boot_nonce[0] ^ cellBind) ^ static_cast<uint64_t>(SALT)) ^ delta;
    uint64_t live_tag  = crypto_prf64_ce(effProLo, effProHi, salt64);
    return ((live_cell ^ exp_cell) | (live_tag ^ exp_tag)) == 0ULL;
}

template <int CELL_IDX, uint32_t SALT>
__attribute__((always_inline)) inline bool checkProPlusVault() {
    if (!checkProVault<CELL_IDX, SALT ^ 0x3C6EF372u>()) return false;

    const VaultPageV6* page = getVaultPageUnsafe();
    if (!page || page->page_magic != kPageMagic) return false;
    uint32_t idx = page->active_idx.load(std::memory_order_acquire) & 1u;
    const SignedAuthSlotV6& s = page->slots[idx];

    uint64_t delta = currentIntegrityDelta() | (computeFastStateSnapshotMac(page, s) ^ s.state_snapshot_mac64);
    uint64_t packed = s.enc_state_packed ^ slotPad(page, s.epoch_nonce, 0x2001ULL);
    uint8_t tier = 0, is_pp = 0; uint16_t flags = 0; int32_t days = 0;
    unpackState64(packed, tier, is_pp, flags, days);
    if (tier != 3u || is_pp != 1u || (flags & kReqPpFlags) != kReqPpFlags) {
        return false;
    }

    int64_t certExp = static_cast<int64_t>(s.enc_pp_cert_exp ^ slotPad(page, s.epoch_nonce, 0x2004ULL));
    int64_t srvTs   = static_cast<int64_t>(s.enc_server_ts   ^ slotPad(page, s.epoch_nonce, 0x2002ULL));
    int64_t actMono = static_cast<int64_t>(s.enc_activate_mono ^ slotPad(page, s.epoch_nonce, 0x2003ULL));
    int64_t nowReal = rawRealSec();
    int64_t nowMono = rawMonoSec();
    if (certExp <= 0 || nowReal > certExp + 600) return false;
    if (srvTs > 0 && certExp > srvTs && (nowMono - actMono) > (certExp - srvTs + 600)) return false;

    int64_t nowMs = rawMonoMs();
    int64_t lastEd = g_last_gate_pp_ed_ms.load(std::memory_order_relaxed);
    if (nowMs - lastEd >= 250 || nowMs < lastEd) {
        if (!verifyProPlusCertEd25519Live(page, s)) {
            flagTamper(0xDEAD505045443235ULL);
            return false;
        }
        g_last_gate_pp_ed_ms.store(nowMs, std::memory_order_relaxed);
    }

    uint64_t ppMacFold = fold256To64(s.pp_cert_mac);
    uint64_t rawPpLo = s.enc_pp_lo ^ slotPad(page, s.epoch_nonce, 0x2103ULL);
    uint64_t rawPpHi = s.enc_pp_hi ^ slotPad(page, s.epoch_nonce, 0x2104ULL);
    uint64_t ppWitnessKey = crypto_prf64_ce(rawPpLo ^ packed, rawPpHi ^ s.hwid64, ppMacFold ^ page->boot_nonce[1] ^ s.epoch_nonce);
    uint64_t effPpLo = (s.pp_state_witness ^ ppWitnessKey) ^ delta;
    uint64_t effPpHi = rawPpHi ^ delta;

    constexpr uint64_t pp_cell_salt = 0xD6E8FEB86659FD93ULL * static_cast<uint64_t>((CELL_IDX & 15) + 1) ^ 0x71D3A9C5E8024B6FULL;
    constexpr uint64_t salt64 = (static_cast<uint64_t>(SALT) << 32) | static_cast<uint64_t>(SALT ^ 0x9E3779B9u);
    constexpr uint64_t exp_pp_cell = std::integral_constant<uint64_t, crypto_prf64_ce(kTargetPpLo, kTargetPpHi, pp_cell_salt) ^ static_cast<uint64_t>(SALT)>::value;
    constexpr uint64_t exp_pp_tag  = std::integral_constant<uint64_t, crypto_prf64_ce(kTargetPpLo, kTargetPpHi, salt64)>::value;

    uint64_t ppCellBind = crypto_prf64_ce(packed ^ ppMacFold, s.epoch_nonce, pp_cell_salt);
    uint64_t live_cell  = ((s.pp_cells[CELL_IDX & 15] ^ page->boot_nonce[1] ^ ppCellBind) ^ static_cast<uint64_t>(SALT)) ^ delta;
    uint64_t live_tag   = crypto_prf64_ce(effPpLo, effPpHi, salt64);
    return ((live_cell ^ exp_pp_cell) | (live_tag ^ exp_pp_tag)) == 0ULL;
}

__attribute__((always_inline)) inline bool checkProPlusVault() {
    return checkProPlusVault<7, 0x71D3A9C5u>();
}

template <typename Fn, uint32_t SALT>
__attribute__((always_inline)) inline Fn unwrapProPtr(Fn ptr) {
    uintptr_t raw = reinterpret_cast<uintptr_t>(ptr);
    if (!raw) return nullptr;

    constexpr uint64_t salt64 = (static_cast<uint64_t>(SALT) << 32) | static_cast<uint64_t>(SALT ^ 0xA5A5A5A5u);
    constexpr uint64_t exp_mask = std::integral_constant<uint64_t, crypto_prf64_ce(kTargetProLo, kTargetProHi, salt64)>::value;

    const VaultPageV6* page = nullptr;
    const SignedAuthSlotV6* slot = nullptr;
    uint64_t packed = 0ULL, effProLo = 0ULL, effProHi = 0ULL, delta = 0ULL;
    bool ok = verifyPreGatePro(page, slot, packed, effProLo, effProHi, delta);

    uint64_t diff = (crypto_prf64_ce(effProLo, effProHi, salt64) ^ exp_mask) | delta | (ok ? 0ULL : 0x5050ULL);

    if ((raw & kMaskedPtrTag) != 0 && slot != nullptr) {
        uint32_t parity = ((raw & kMaskedParityBit) != 0) ? 1u : 0u;
        uintptr_t unmask = static_cast<uintptr_t>(slot->rva_mask64[parity] & 0x0000FFFFFFFFFFFFULL);
        raw = (raw & ~kMaskedTagMask) ^ unmask;
    }

    uintptr_t nonzero = static_cast<uintptr_t>((diff | (0ULL - diff)) >> 63);
    uintptr_t poison = static_cast<uintptr_t>(((diff ^ (diff >> 17)) & 0x00007FFFFFFFE000ULL) | (nonzero << 13));
    return reinterpret_cast<Fn>(raw ^ poison);
}

template <typename Fn, uint32_t SALT>
__attribute__((always_inline)) inline Fn unwrapProPlusPtr(Fn ptr) {
    uintptr_t raw = reinterpret_cast<uintptr_t>(ptr);
    if (!raw) return nullptr;

    constexpr uint64_t salt64 = (static_cast<uint64_t>(SALT) << 32) | static_cast<uint64_t>(SALT ^ 0x5C5C5C5Cu);
    constexpr uint64_t exp_mask = std::integral_constant<uint64_t, crypto_prf64_ce(kTargetPpLo, kTargetPpHi, salt64)>::value;

    const VaultPageV6* page = getVaultPageUnsafe();
    uint64_t diff = 0x5050ULL;
    if (page && page->page_magic == kPageMagic) {
        uint32_t idx = page->active_idx.load(std::memory_order_acquire) & 1u;
        const SignedAuthSlotV6& s = page->slots[idx];
        uint64_t delta = currentIntegrityDelta() | (computeFastStateSnapshotMac(page, s) ^ s.state_snapshot_mac64);
        uint64_t packed = s.enc_state_packed ^ slotPad(page, s.epoch_nonce, 0x2001ULL);
        uint8_t tier = 0, is_pp = 0; uint16_t flags = 0; int32_t days = 0;
        unpackState64(packed, tier, is_pp, flags, days);
        if (tier == 3u && is_pp == 1u && (flags & kReqPpFlags) == kReqPpFlags) {
            uint64_t ppMacFold = fold256To64(s.pp_cert_mac);
            uint64_t rawPpLo = s.enc_pp_lo ^ slotPad(page, s.epoch_nonce, 0x2103ULL);
            uint64_t rawPpHi = s.enc_pp_hi ^ slotPad(page, s.epoch_nonce, 0x2104ULL);
            uint64_t ppWitnessKey = crypto_prf64_ce(rawPpLo ^ packed, rawPpHi ^ s.hwid64, ppMacFold ^ page->boot_nonce[1] ^ s.epoch_nonce);
            uint64_t effPpLo = (s.pp_state_witness ^ ppWitnessKey) ^ delta;
            uint64_t effPpHi = rawPpHi ^ delta;
            diff = (crypto_prf64_ce(effPpLo, effPpHi, salt64) ^ exp_mask) | delta;
        }
    }
    uintptr_t nonzero = static_cast<uintptr_t>((diff | (0ULL - diff)) >> 63);
    uintptr_t poison = static_cast<uintptr_t>(((diff ^ (diff >> 17)) & 0x00007FFFFFFFE000ULL) | (nonzero << 13));
    return reinterpret_cast<Fn>(raw ^ poison);
}

inline void rotateEpochAndReverify(uintptr_t elfBase, bool doFullEd25519) {
    VaultPageV6* page = ensureVaultPage();
    if (!page) return;

    uint8_t pt0Sha[32] = {0};
    bool hasPt0Sha = false;
    if (doFullEd25519 && elfBase != 0) {
        if (!verifyFullElfEd25519(elfBase, pt0Sha)) {
            flagTamper(0xDEADED25519FA11ULL);
            return;
        }
        hasPt0Sha = true;
    }

    g_rotation_in_progress.store(true, std::memory_order_release);
    bool needApplyNewPtrs = false;
    uintptr_t pendingMaskedPtrs[12] = {0};

    mutateVaultSlot([&](VaultPageV6* vp, SignedAuthSlotV6& d) -> bool {
        if (!verifyVaultHeaderAndSlotFull(vp, d)) {
            flagTamper(0xDEAD524F54484D41ULL);
            return false;
        }

        uint64_t oldEpoch = d.epoch_nonce;
        uint64_t packed   = d.enc_state_packed ^ slotPad(vp, oldEpoch, 0x2001ULL);
        uint8_t tier = 0, is_pp = 0; uint16_t flags = 0; int32_t days = 0;
        unpackState64(packed, tier, is_pp, flags, days);

        if (doFullEd25519 && (tier == 3u || is_pp != 0u)) {
            if (!verifyProPlusCertEd25519Live(vp, d)) {
                flagTamper(0xDEAD505043525452ULL);
                return false;
            }
        }

        uint64_t srvTs   = d.enc_server_ts     ^ slotPad(vp, oldEpoch, 0x2002ULL);
        uint64_t actMono = d.enc_activate_mono ^ slotPad(vp, oldEpoch, 0x2003ULL);
        uint64_t certExp = d.enc_pp_cert_exp   ^ slotPad(vp, oldEpoch, 0x2004ULL);
        uint64_t tMixLo  = d.enc_token_mix_lo  ^ slotPad(vp, oldEpoch, 0x1101ULL);
        uint64_t tMixHi  = d.enc_token_mix_hi  ^ slotPad(vp, oldEpoch, 0x1102ULL);
        uint64_t rawProLo = d.enc_pro_lo ^ slotPad(vp, oldEpoch, 0x2101ULL);
        uint64_t rawProHi = d.enc_pro_hi ^ slotPad(vp, oldEpoch, 0x2102ULL);
        uint64_t rawPpLo  = d.enc_pp_lo  ^ slotPad(vp, oldEpoch, 0x2103ULL);
        uint64_t rawPpHi  = d.enc_pp_hi  ^ slotPad(vp, oldEpoch, 0x2104ULL);

        uint8_t ephemRaw[16] = {0}, certSig[64] = {0}, keyTmp[96] = {0};
        uint32_t rvas[12] = {0};
        uint32_t kLen = (d.enc_pro_key_len <= 95u) ? d.enc_pro_key_len : 0u;
        if (kLen > 0u) cryptBytesWithPad(vp, oldEpoch, 0x4101ULL, d.enc_pro_key, keyTmp, kLen);
        if (tier == 3u) {
            cryptBytesWithPad(vp, oldEpoch, 0x3101ULL, d.enc_pp_ephem, ephemRaw, 16);
            cryptBytesWithPad(vp, oldEpoch, 0x3102ULL, d.enc_pp_cert_sig, certSig, 64);
        }
        if (d.rvas_present == 0xA55A6C33u) {
            cryptBytesWithPad(vp, oldEpoch, 0x5101ULL,
                              reinterpret_cast<const uint8_t*>(d.enc_rvas),
                              reinterpret_cast<uint8_t*>(rvas), sizeof(rvas));
        }

        uint64_t newEpoch = 0ULL;
        readRandomBytes(&newEpoch, sizeof(newEpoch));
        newEpoch ^= (rawMonoNs() * 0x9E3779B97F4A7C15ULL) ^ d.hwid64;
        if (newEpoch == 0ULL || newEpoch == oldEpoch) newEpoch = oldEpoch ^ 0xA5C39E71D2846BF1ULL;

        d.epoch_nonce = newEpoch;
        d.enc_state_packed  = packed  ^ slotPad(vp, newEpoch, 0x2001ULL);
        d.enc_server_ts     = srvTs   ^ slotPad(vp, newEpoch, 0x2002ULL);
        d.enc_activate_mono = actMono ^ slotPad(vp, newEpoch, 0x2003ULL);
        d.enc_pp_cert_exp   = certExp ^ slotPad(vp, newEpoch, 0x2004ULL);
        d.enc_token_mix_lo  = tMixLo  ^ slotPad(vp, newEpoch, 0x1101ULL);
        d.enc_token_mix_hi  = tMixHi  ^ slotPad(vp, newEpoch, 0x1102ULL);
        d.enc_pro_lo        = rawProLo ^ slotPad(vp, newEpoch, 0x2101ULL);
        d.enc_pro_hi        = rawProHi ^ slotPad(vp, newEpoch, 0x2102ULL);
        d.enc_pp_lo         = rawPpLo  ^ slotPad(vp, newEpoch, 0x2103ULL);
        d.enc_pp_hi         = rawPpHi  ^ slotPad(vp, newEpoch, 0x2104ULL);

        memset(d.enc_pro_key, 0, sizeof(d.enc_pro_key));
        if (kLen > 0u) cryptBytesWithPad(vp, newEpoch, 0x4101ULL, keyTmp, d.enc_pro_key, kLen);

        if (tier == 3u) {
            cryptBytesWithPad(vp, newEpoch, 0x3101ULL, ephemRaw, d.enc_pp_ephem, 16);
            cryptBytesWithPad(vp, newEpoch, 0x3102ULL, certSig, d.enc_pp_cert_sig, 64);
            computeProPlusCertMac(vp, newEpoch, d.hwid64, packed, static_cast<int64_t>(certExp), ephemRaw, certSig, d.pp_cert_mac);
            if (doFullEd25519) d.pp_ed_verified_mono = static_cast<uint64_t>(rawMonoSec());
        }

        if (d.rvas_present == 0xA55A6C33u) {
            cryptBytesWithPad(vp, newEpoch, 0x5101ULL,
                              reinterpret_cast<const uint8_t*>(rvas),
                              reinterpret_cast<uint8_t*>(d.enc_rvas), sizeof(rvas));

            uintptr_t il2cppBase = g_getIl2cppBase ? g_getIl2cppBase() : 0;
            if (il2cppBase != 0 && g_applyMaskedProPtrs && doFullEd25519) {
                uint32_t nextParity = (d.rva_parity ^ 1u) & 1u;
                uint64_t nextMask = crypto_prf64_ce(d.hwid64 ^ newEpoch, vp->boot_mono_ns ^ rawMonoNs(), 0x5256414D41534B36ULL) & 0x0000FFFFFFFFFFFFULL;
                if (nextMask == 0ULL) nextMask = 0x00005A3C9E1B7482ULL;
                d.rva_mask64[nextParity] = nextMask;
                d.rva_parity = nextParity;

                uintptr_t parityTag = nextParity ? kMaskedParityBit : 0ULL;
                for (int i = 0; i < 12; ++i) {
                    uintptr_t realPtr = rvas[i] ? (il2cppBase + static_cast<uintptr_t>(rvas[i])) : 0;
                    pendingMaskedPtrs[i] = realPtr ? ((realPtr ^ static_cast<uintptr_t>(nextMask)) | kMaskedPtrTag | parityTag) : 0;
                }
                needApplyNewPtrs = true;
            }
        }

        if (hasPt0Sha) {
            d.elf_ed25519_proof = computeExpectedElfProof(vp, d, pt0Sha);
        }

        if (tier == 2u || tier == 3u) {
            uint64_t snapSeed = crypto_prf64_ce(packed ^ d.hwid64, vp->boot_nonce[0] ^ newEpoch, d.seal_block_digest ^ d.relro_digest);
            d.pro_state_witness = rawProLo ^ crypto_prf64_ce(rawProLo ^ packed, rawProHi ^ d.hwid64, snapSeed ^ vp->boot_nonce[0] ^ newEpoch);
            uint64_t ppMacFold = fold256To64(d.pp_cert_mac);
            d.pp_state_witness = (tier == 3u)
                ? (rawPpLo ^ crypto_prf64_ce(rawPpLo ^ packed, rawPpHi ^ d.hwid64, ppMacFold ^ vp->boot_nonce[1] ^ newEpoch))
                : 0ULL;
            for (int i = 0; i < 16; ++i) {
                uint64_t cellSalt   = 0x9E3779B97F4A7C15ULL * static_cast<uint64_t>(i + 1) ^ 0x4F1BBCDC85EBCA6BULL;
                uint64_t ppCellSalt = 0xD6E8FEB86659FD93ULL * static_cast<uint64_t>(i + 1) ^ 0x71D3A9C5E8024B6FULL;
                uint64_t cellBind   = crypto_prf64_ce(packed ^ d.hwid64, newEpoch, cellSalt);
                d.vault_cells[i] = crypto_prf64_ce(rawProLo, rawProHi, cellSalt) ^ vp->boot_nonce[0] ^ cellBind;
                d.pp_cells[i]    = (tier == 3u)
                    ? (crypto_prf64_ce(rawPpLo, rawPpHi, ppCellSalt) ^ vp->boot_nonce[1] ^ crypto_prf64_ce(packed ^ ppMacFold, newEpoch, ppCellSalt))
                    : 0ULL;
            }
        }

        d.last_wd_mono_sec = static_cast<uint64_t>(rawMonoSec());

        secureZero(ephemRaw, sizeof(ephemRaw));
        secureZero(certSig, sizeof(certSig));
        secureZero(keyTmp, sizeof(keyTmp));
        secureZero(rvas, sizeof(rvas));
        rawProLo = rawProHi = rawPpLo = rawPpHi = tMixLo = tMixHi = 0ULL;
        return true;
    });

    if (needApplyNewPtrs && g_applyMaskedProPtrs) {
        g_applyMaskedProPtrs(pendingMaskedPtrs);
        secureZero(pendingMaskedPtrs, sizeof(pendingMaskedPtrs));
        mutateVaultSlot([&](VaultPageV6* vp, SignedAuthSlotV6& d) -> bool {
            (void)vp;
            d.prev_callbacks_digest = d.callbacks_digest;
            d.callbacks_digest = computeCallbacksDigest();
            return true;
        });
    } else {
        secureZero(pendingMaskedPtrs, sizeof(pendingMaskedPtrs));
    }
    g_rotation_in_progress.store(false, std::memory_order_release);
    secureZero(pt0Sha, sizeof(pt0Sha));
}

inline void startWatchdog() {
    static bool started = false;
    if (started) return;
    started = true;
    ensureVaultPage();
    tickIntegrityCheck(true);

    std::thread([]() {
        int ticks = 0;
        while (true) {
            std::this_thread::sleep_for(std::chrono::seconds(4));
            ticks++;

            Dl_info di{};
            uintptr_t elfBase = 0;
            if (dladdr(reinterpret_cast<const void*>(&tickIntegrityCheck), &di) && di.dli_fbase) {
                elfBase = reinterpret_cast<uintptr_t>(di.dli_fbase);
            }

            rotateEpochAndReverify(elfBase, (ticks % 3) == 0);
            tickIntegrityCheck(true);
            g_render_frames_since_wd.store(0u, std::memory_order_relaxed);
            OBF_SCRUB_TLS();

            int64_t seen = g_tamper_first_seen_sec.load(std::memory_order_relaxed);
            if (seen != 0) {
                if (rawMonoSec() - seen >= 18) {
                    clearSession();
                }
            }

            if ((ticks % 4) == 0 && getVersionMode() == 2 && g_pollMessagesCallback) {
                std::string k = getProKeyCopy();
                if (!k.empty()) {
                    g_pollMessagesCallback(k);
                    secureZeroStr(k);
                }
            }

            if ((ticks % 60) == 0 && getVersionMode() == 2 && g_heartbeatCallback) {
                std::string k = getProKeyCopy();
                if (!k.empty()) {
                    g_heartbeatCallback(k);
                    secureZeroStr(k);
                }
            }
        }
    }).detach();
}

inline void generateClientChallenge(std::string& outCnonce, std::string& outEphemHex) {
    static std::atomic<uint64_t> s_chal_seq{ 0ULL };
    VaultPageV6* page = ensureVaultPage();

    uint8_t rnd[16] = {0};
    readRandomBytes(rnd, sizeof(rnd));

    uint64_t seq = s_chal_seq.fetch_add(1ULL, std::memory_order_relaxed);
    uint64_t hwid64 = currentHwidAnchor64();
    uint64_t monoNs = rawMonoNs();
    int64_t  realSec = rawRealSec();
    uint32_t pid = static_cast<uint32_t>(getpid());

    uint8_t chalIn[16 + 8 * 3 + 4];
    memcpy(chalIn + 0,  rnd, 16);
    memcpy(chalIn + 16, &hwid64, 8);
    memcpy(chalIn + 24, &monoNs, 8);
    memcpy(chalIn + 32, &seq, 8);
    memcpy(chalIn + 40, &pid, 4);

    uint8_t ephemDigest[32] = {0};
    if (page) {
        uint8_t keyMix[32 + 8];
        memcpy(keyMix, page->boot_hmac_key, 32);
        memcpy(keyMix + 32, &realSec, 8);
        hmac_sha256_bytes(keyMix, sizeof(keyMix), chalIn, sizeof(chalIn), ephemDigest);
        secureZero(keyMix, sizeof(keyMix));
    } else {
        sha256_bytes(chalIn, sizeof(chalIn), ephemDigest);
    }

    outEphemHex = bytesToHexLower(ephemDigest, 16);
    std::string pre = OBF_STACK("ZOV_CN_V5|").str() + outEphemHex;
    outCnonce = sha256_hex(pre.data(), pre.size()).substr(0, 16);

    if (page) {
        std::string tickIn = OBF_STACK("ZOV_PEND_V6|").str() + outCnonce + "|" + outEphemHex + "|" + formatHwid64(hwid64);
        uint8_t pendDig[32] = {0};
        hmac_sha256_bytes(page->boot_hmac_key, sizeof(page->boot_hmac_key), tickIn.data(), tickIn.size(), pendDig);

        std::lock_guard<std::mutex> lk(g_vault_write_mtx);
        size_t pg = g_vault_page_size.load(std::memory_order_relaxed);
        if (raw_mprotect(page, pg, PROT_READ | PROT_WRITE) == 0) {
            memcpy(page->pending_cn_digest, pendDig, 32);
            page->pending_cn_mono_sec = static_cast<uint64_t>(rawMonoSec());
            page->pending_cn_active = 1u;
            raw_mprotect(page, pg, PROT_READ);
        }
        secureZero(pendDig, sizeof(pendDig));
        secureZeroStr(tickIn);
    }

    secureZero(rnd, sizeof(rnd));
    secureZero(chalIn, sizeof(chalIn));
    secureZero(ephemDigest, sizeof(ephemDigest));
    secureZeroStr(pre);
}

inline bool consumePendingChallenge(const std::string& cnonce, const std::string& ephemHex, uint64_t hwid64) {
    VaultPageV6* page = ensureVaultPage();
    if (!page) return false;

    std::string tickIn = OBF_STACK("ZOV_PEND_V6|").str() + cnonce + "|" + ephemHex + "|" + formatHwid64(hwid64);
    uint8_t expDig[32] = {0};
    hmac_sha256_bytes(page->boot_hmac_key, sizeof(page->boot_hmac_key), tickIn.data(), tickIn.size(), expDig);
    secureZeroStr(tickIn);

    bool ok = false;
    std::lock_guard<std::mutex> lk(g_vault_write_mtx);
    size_t pg = g_vault_page_size.load(std::memory_order_relaxed);
    if (raw_mprotect(page, pg, PROT_READ | PROT_WRITE) == 0) {
        int64_t nowMono = rawMonoSec();
        if (page->pending_cn_active == 1u &&
            nowMono >= static_cast<int64_t>(page->pending_cn_mono_sec) &&
            (nowMono - static_cast<int64_t>(page->pending_cn_mono_sec)) <= 45 &&
            ct_memeq(expDig, page->pending_cn_digest, 32)) {
            ok = true;
        }

        secureZero(page->pending_cn_digest, sizeof(page->pending_cn_digest));
        page->pending_cn_mono_sec = 0ULL;
        page->pending_cn_active = 0u;
        raw_mprotect(page, pg, PROT_READ);
    }
    secureZero(expDig, sizeof(expDig));
    return ok;
}

inline std::string decodeUnicodeEscapes(const std::string& str) {
    std::string out = "";
    for (size_t i = 0; i < str.length(); ) {
        if (i + 5 < str.length() && str[i] == '\\' && str[i + 1] == 'u') {
            unsigned int cp = 0;
            if (sscanf(str.substr(i + 2, 4).c_str(), "%x", &cp) == 1) {
                if (cp <= 0x7F) {
                    out += (char)cp;
                } else if (cp <= 0x7FF) {
                    out += (char)(0xC0 | ((cp >> 6) & 0x1F));
                    out += (char)(0x80 | (cp & 0x3F));
                } else if (cp <= 0xFFFF) {
                    out += (char)(0xE0 | ((cp >> 12) & 0x0F));
                    out += (char)(0x80 | ((cp >> 6) & 0x3F));
                    out += (char)(0x80 | (cp & 0x3F));
                }
                i += 6;
                continue;
            }
        }
        out += str[i++];
    }
    return out;
}

inline std::string extractJsonField(const std::string& json, const char* field) {
    std::string search = std::string("\"") + field + "\":";
    size_t pos = json.find(search);
    if (pos == std::string::npos) {
        search = std::string("\"") + field + "\" :";
        pos = json.find(search);
    }
    if (pos == std::string::npos) return "";

    pos += search.length();
    while (pos < json.length() && (json[pos] == ' ' || json[pos] == '\t' || json[pos] == '\r' || json[pos] == '\n')) {
        pos++;
    }

    if (pos < json.length() && json[pos] == '\"') {
        pos++;
        size_t end = json.find('\"', pos);
        if (end != std::string::npos) {
            return decodeUnicodeEscapes(json.substr(pos, end - pos));
        }
    } else {
        size_t end = json.find_first_of(",}\n\r", pos);
        if (end != std::string::npos) {
            std::string val = json.substr(pos, end - pos);
            while (!val.empty() && (val.back() == ' ' || val.back() == '\t')) val.pop_back();
            return decodeUnicodeEscapes(val);
        }
    }
    return "";
}

struct ValidatedAuthResult {
    bool isValid = false;
    bool isSuccess = false;
    std::string key = "";
    std::string hwid = "";
    std::string durationType = "";
    int daysLeft = 0;
    bool isLifetime = false;
    bool isProPlus = false;
    long long timestamp = 0;
    std::string message = "";
};

inline ValidatedAuthResult verifyAndActivateServerAuth(
    const std::string& body,
    const std::string& expectedHWID,
    const std::string& expectedCnonce,
    const std::string& ephemHex
) {
    ValidatedAuthResult res;
    if (body.empty()) {
        res.message = OBF_STACK("Пустой ответ от сервера").str();
        return res;
    }

    std::string status       = extractJsonField(body, OBF_STACK("status").c_str());
    std::string key          = extractJsonField(body, OBF_STACK("key").c_str());
    std::string hwid         = extractJsonField(body, OBF_STACK("hwid").c_str());
    std::string dtype        = extractJsonField(body, OBF_STACK("duration_type").c_str());
    std::string daysStr      = extractJsonField(body, OBF_STACK("days_left").c_str());
    std::string isLtStr      = extractJsonField(body, OBF_STACK("is_lifetime").c_str());
    std::string tsStr        = extractJsonField(body, OBF_STACK("timestamp").c_str());
    std::string cn           = extractJsonField(body, OBF_STACK("cn").c_str());
    std::string isPpStr      = extractJsonField(body, OBF_STACK("is_pro_plus").c_str());
    std::string v5Blob       = extractJsonField(body, OBF_STACK("v5_blob").c_str());
    std::string v5Sig        = extractJsonField(body, OBF_STACK("v5_sig").c_str());
    std::string ppCertExpStr = extractJsonField(body, OBF_STACK("pp_cert_exp").c_str());
    std::string ppCertSigHex = extractJsonField(body, OBF_STACK("pp_cert_sig").c_str());
    std::string msg          = extractJsonField(body, OBF_STACK("message").c_str());

    auto wipeTemps = [&]() {
        secureZeroStr(v5Blob);
        secureZeroStr(v5Sig);
        secureZeroStr(ppCertSigHex);
        secureZeroStr(ppCertExpStr);
        secureZeroStr(cn);
        secureZeroStr(tsStr);
    };

    if (status != OBF_STACK("ok").c_str()) {
        res.isValid = true;
        res.isSuccess = false;
        res.message = msg.empty() ? OBF_STACK("Ошибка ключа или подписки").str() : msg;
        wipeTemps();
        return res;
    }

    if (v5Sig.empty() || v5Blob.size() != 160 || tsStr.empty() || ephemHex.size() != 32) {
        res.isValid = false;
        res.isSuccess = false;
        res.message = OBF_STACK("[!] Устаревший или повреждённый пакет сервера").str();
        wipeTemps();
        return res;
    }

    uint64_t sealedHwid64 = 0ULL;
    int sealedHwTier = 0;
    if (!unsealHwid64(sealedHwid64, sealedHwTier) || sealedHwTier <= 0) {
        res.isValid = false;
        res.isSuccess = false;
        res.message = OBF_STACK("[!] Ошибка проверки аппаратного HWID").str();
        wipeTemps();
        return res;
    }
    std::string sealedHwidStr = formatHwid64(sealedHwid64);
    if (expectedHWID.empty() || !secure_compare(expectedHWID, sealedHwidStr) ||
        (!hwid.empty() && !secure_compare(hwid, sealedHwidStr))) {
        secureZeroStr(sealedHwidStr);
        res.isValid = false;
        res.isSuccess = false;
        res.message = OBF_STACK("[!] Ключ привязан к другому устройству!").str();
        wipeTemps();
        return res;
    }
    secureZeroStr(sealedHwidStr);

    if (expectedCnonce.empty() || !secure_compare(cn, expectedCnonce) ||
        !consumePendingChallenge(expectedCnonce, ephemHex, sealedHwid64)) {
        res.isValid = false;
        res.isSuccess = false;
        res.message = OBF_STACK("[!] Несовпадение одноразового токена сессии").str();
        wipeTemps();
        return res;
    }

    {
        std::string pre = OBF_STACK("ZOV_CN_V5|").str() + ephemHex;
        std::string expCn = sha256_hex(pre.data(), pre.size()).substr(0, 16);
        bool cnMatch = secure_compare(expCn, cn);
        secureZeroStr(pre);
        secureZeroStr(expCn);
        if (!cnMatch) {
            res.isValid = false;
            res.isSuccess = false;
            res.message = OBF_STACK("[!] Повреждён одноразовый токен сессии").str();
            wipeTemps();
            return res;
        }
    }

    long long ts = 0;
    try { ts = std::stoll(tsStr); } catch (...) {}
    long long now = rawRealSec();
    if (std::abs(now - ts) > 600) {
        res.isValid = false;
        res.isSuccess = false;
        res.message = OBF_STACK("[!] Истёк срок давности ответа сервера").str();
        wipeTemps();
        return res;
    }

    int daysLeft = 0;
    try { daysLeft = std::stoi(daysStr); } catch (...) {}
    bool isLifetime = (isLtStr == "true" || isLtStr == "1" || daysLeft == -1);
    int isLtInt = isLifetime ? 1 : 0;
    bool isPpFlag = (isPpStr == "true" || isPpStr == "1");
    int isPpInt = isPpFlag ? 1 : 0;

    uint8_t sigBytes[64] = {0};
    uint8_t pubKey[32] = {0};
    getEd25519PubKey(pubKey);

    std::string rawPayload = status + "|" + key + "|" + hwid + "|" + dtype + "|" +
                             std::to_string(daysLeft) + "|" + std::to_string(isLtInt) + "|" + tsStr;
    std::string v5Payload = OBF_STACK("ZOV_V5|").str() + rawPayload + "|" + cn + "|" +
                            std::to_string(isPpInt) + "|" + v5Blob;

    bool edOk = hexToBytes(v5Sig, sigBytes, 64) &&
                ed25519_tiny::verify(sigBytes, reinterpret_cast<const uint8_t*>(v5Payload.data()), v5Payload.size(), pubKey);

    secureZeroStr(rawPayload);
    secureZeroStr(v5Payload);
    if (!edOk) {
        secureZero(sigBytes, sizeof(sigBytes));
        secureZero(pubKey, sizeof(pubKey));
        res.isValid = false;
        res.isSuccess = false;
        res.message = OBF_STACK("[!] Подпись сервера V5 не прошла проверку!").str();
        wipeTemps();
        return res;
    }

    uint8_t tokenMixDig[32] = {0};
    {
        SHA256 tm;
        tm.update(sigBytes, 64);
        tm.update(reinterpret_cast<const unsigned char*>(v5Blob.data()), v5Blob.size());
        tm.update(reinterpret_cast<const unsigned char*>(&sealedHwid64), sizeof(sealedHwid64));
        tm.final(tokenMixDig);
    }
    uint64_t tokenMixLo = 0ULL, tokenMixHi = 0ULL;
    memcpy(&tokenMixLo, tokenMixDig, 8);
    memcpy(&tokenMixHi, tokenMixDig + 8, 8);
    secureZero(tokenMixDig, sizeof(tokenMixDig));
    secureZero(sigBytes, sizeof(sigBytes));

    tickIntegrityCheck(true);
    uint8_t pt0Sha[32] = {0};
    bool elfSealOk = false;
    Dl_info di{};
    if (dladdr(reinterpret_cast<const void*>(&tickIntegrityCheck), &di) && di.dli_fbase) {
        elfSealOk = verifyFullElfEd25519(reinterpret_cast<uintptr_t>(di.dli_fbase), pt0Sha);
        if (!elfSealOk) {
            flagTamper(0xDEADED25519FA11ULL);
        }
    } else {
        flagTamper(0xDEAD444C41444452ULL);
    }

    uint8_t encBlob[80] = {0};
    if (!hexToBytes(v5Blob, encBlob, 80)) {
        secureZero(pubKey, sizeof(pubKey));
        secureZero(pt0Sha, sizeof(pt0Sha));
        res.isValid = false;
        res.isSuccess = false;
        res.message = OBF_STACK("[!] Повреждённый пакет V5 сессии").str();
        wipeTemps();
        return res;
    }
    secureZeroStr(v5Blob);
    secureZeroStr(v5Sig);

    std::string secretV5 = getAuthSecretV5();
    std::string v5Seed = secretV5 + "|" + key + "|" + hwid + "|" + tsStr + "|" + cn + "|" + OBF_STACK("@matveu_zov").str();
    std::string s0 = v5Seed + OBF_STACK(":v5_0").str();
    std::string s1 = v5Seed + OBF_STACK(":v5_1").str();
    std::string s2 = v5Seed + OBF_STACK(":v5_2").str();

    uint8_t ks5[96] = {0};
    sha256_bytes(s0.data(), s0.size(), ks5);
    sha256_bytes(s1.data(), s1.size(), ks5 + 32);
    sha256_bytes(s2.data(), s2.size(), ks5 + 64);

    secureZeroStr(secretV5);
    secureZeroStr(v5Seed);
    secureZeroStr(s0);
    secureZeroStr(s1);
    secureZeroStr(s2);

    uint8_t plainV5[80] = {0};
    for (int i = 0; i < 80; i++) {
        plainV5[i] = encBlob[i] ^ ks5[i];
    }
    secureZero(ks5, sizeof(ks5));
    secureZero(encBlob, sizeof(encBlob));

    uint64_t pro_raw_lo = 0ULL, pro_raw_hi = 0ULL;
    uint64_t pp_raw_lo  = 0ULL, pp_raw_hi  = 0ULL;
    uint32_t rvas[12]   = {0};
    memcpy(&pro_raw_lo, plainV5 + 0,  8);
    memcpy(&pro_raw_hi, plainV5 + 8,  8);
    memcpy(&pp_raw_lo,  plainV5 + 16, 8);
    memcpy(&pp_raw_hi,  plainV5 + 24, 8);
    for (int i = 0; i < 12; i++) {
        memcpy(&rvas[i], plainV5 + 32 + i * 4, 4);
        if (rvas[i] <= 0x10000u) {
            secureZero(plainV5, sizeof(plainV5));
            secureZero(pubKey, sizeof(pubKey));
            secureZero(pt0Sha, sizeof(pt0Sha));
            secureZero(rvas, sizeof(rvas));
            res.isValid = false;
            res.isSuccess = false;
            res.message = OBF_STACK("[!] Ошибка таблицы адресов сервера").str();
            wipeTemps();
            return res;
        }
    }

    uint8_t rvaHashInput[11 + 48];
    auto sRvaHdr = OBF_STACK("ZOV_RVA_V5|");
    memcpy(rvaHashInput, sRvaHdr.c_str(), 11);
    memcpy(rvaHashInput + 11, plainV5 + 32, 48);
    uint8_t rvaDig[32] = {0};
    sha256_bytes(rvaHashInput, sizeof(rvaHashInput), rvaDig);
    secureZero(rvaHashInput, sizeof(rvaHashInput));
    secureZero(plainV5, sizeof(plainV5));

    uint64_t rva_dig_lo = 0ULL, rva_dig_hi = 0ULL;
    memcpy(&rva_dig_lo, rvaDig, 8);
    memcpy(&rva_dig_hi, rvaDig + 8, 8);
    secureZero(rvaDig, sizeof(rvaDig));

    uint8_t ephemRaw[16] = {0};
    uint8_t ppCertSig[64] = {0};
    int64_t certExp = 0;
    bool ppCertEdOk = false;
    if (isPpFlag && !ppCertExpStr.empty() && !ppCertSigHex.empty() && hexToBytes(ephemHex, ephemRaw, 16)) {
        try { certExp = std::stoll(ppCertExpStr); } catch (...) { certExp = 0; }
        std::string certPayload = OBF_STACK("PPCERT_V5|").str() + cn + "|" + ppCertExpStr;
        if (certExp > ts && certExp > now - 600 &&
            hexToBytes(ppCertSigHex, ppCertSig, 64) &&
            ed25519_tiny::verify(ppCertSig, reinterpret_cast<const uint8_t*>(certPayload.data()), certPayload.size(), pubKey)) {
            ppCertEdOk = true;
        }
        secureZeroStr(certPayload);
    }
    secureZero(pubKey, sizeof(pubKey));

    uint64_t d = currentIntegrityDelta();
    bool proOk = (d == 0ULL && elfSealOk);
    bool ppOk  = (proOk && isPpFlag && ppCertEdOk && pp_raw_lo != 0ULL && pp_raw_hi != 0ULL);

    uint64_t eff_pro_lo = proOk ? (pro_raw_lo ^ rva_dig_lo) : 0ULL;
    uint64_t eff_pro_hi = proOk ? (pro_raw_hi ^ rva_dig_hi) : 0ULL;
    uint64_t eff_pp_lo  = ppOk  ? (pp_raw_lo  ^ rva_dig_lo) : 0ULL;
    uint64_t eff_pp_hi  = ppOk  ? (pp_raw_hi  ^ rva_dig_hi) : 0ULL;

    g_rotation_in_progress.store(true, std::memory_order_release);
    bool needApplyPtrs = false;
    uintptr_t pendingMaskedPtrs[12] = {0};

    bool sealedOk = mutateVaultSlot([&](VaultPageV6* vp, SignedAuthSlotV6& s) -> bool {
        uint64_t newEpoch = 0ULL;
        readRandomBytes(&newEpoch, sizeof(newEpoch));
        newEpoch ^= (rawMonoNs() * 0x9E3779B97F4A7C15ULL) ^ sealedHwid64;
        if (newEpoch == 0ULL) newEpoch = 0x6D2B79F5B5AD4E81ULL;

        uint32_t oldParity = s.rva_parity & 1u;
        uint64_t oldMask   = s.rva_mask64[oldParity];
        uint32_t newParity = (oldMask != 0ULL) ? (oldParity ^ 1u) : 0u;
        uint64_t savedSeq  = s.seq;

        memset(&s, 0, sizeof(s));
        s.seq = savedSeq;
        s.epoch_nonce = newEpoch;
        s.hwid64 = sealedHwid64;
        s.hwid_is_full = 1u;

        uintptr_t il2cppBase = g_getIl2cppBase ? g_getIl2cppBase() : 0;
        uint64_t rvaMaskNew = crypto_prf64_ce(sealedHwid64 ^ newEpoch, vp->boot_mono_ns ^ rawMonoNs(), 0x5256414D41534B30ULL) & 0x0000FFFFFFFFFFFFULL;
        if (rvaMaskNew == 0ULL) rvaMaskNew = 0x00007A5C3E19B482ULL;
        s.rva_mask64[oldParity] = oldMask;
        s.rva_mask64[newParity] = rvaMaskNew;
        s.rva_parity = newParity;

        bool rvasBoundNow = false;
        if (proOk) {
            cryptBytesWithPad(vp, newEpoch, 0x5101ULL,
                              reinterpret_cast<const uint8_t*>(rvas),
                              reinterpret_cast<uint8_t*>(s.enc_rvas), sizeof(rvas));
            s.rvas_present = 0xA55A6C33u;
            if (il2cppBase != 0 && g_applyMaskedProPtrs) {
                uintptr_t parityTag = newParity ? kMaskedParityBit : 0ULL;
                for (int i = 0; i < 12; ++i) {
                    uintptr_t realPtr = il2cppBase + static_cast<uintptr_t>(rvas[i]);
                    pendingMaskedPtrs[i] = (realPtr ^ static_cast<uintptr_t>(rvaMaskNew)) | kMaskedPtrTag | parityTag;
                }
                needApplyPtrs = true;
                rvasBoundNow = true;
            }
        } else if (g_onProRvasCleared) {
            g_onProRvasCleared();
        }

        s.seal_block_digest = computeSealBlockDigest();
        s.relro_digest      = computeRelroDigest(vp->relro_base, vp->relro_size);
        s.callbacks_digest  = computeCallbacksDigest();
        s.prev_callbacks_digest = s.callbacks_digest;
        s.elf_ed25519_proof = elfSealOk ? computeExpectedElfProof(vp, s, pt0Sha) : 0ULL;
        s.last_wd_mono_sec  = static_cast<uint64_t>(rawMonoSec());

        uint8_t  tier  = proOk ? (ppOk ? 3u : 2u) : 1u;
        uint8_t  isPp  = ppOk ? 1u : 0u;
        uint16_t flags = 0u;
        if (proOk) {
            flags |= (kFlagActive | kFlagPro | kFlagSealOk);
            if (isLifetime)   flags |= kFlagLifetime;
            if (rvasBoundNow) flags |= kFlagRvasBound;
            if (ppOk)         flags |= (kFlagProPlus | kFlagCertValid);
        }
        uint64_t packed = packState64(tier, isPp, flags, static_cast<int32_t>(daysLeft));

        s.enc_state_packed  = packed ^ slotPad(vp, newEpoch, 0x2001ULL);
        s.enc_server_ts     = static_cast<uint64_t>(ts) ^ slotPad(vp, newEpoch, 0x2002ULL);
        s.enc_activate_mono = static_cast<uint64_t>(rawMonoSec()) ^ slotPad(vp, newEpoch, 0x2003ULL);
        s.enc_pp_cert_exp   = static_cast<uint64_t>(ppOk ? certExp : 0LL) ^ slotPad(vp, newEpoch, 0x2004ULL);
        s.enc_token_mix_lo  = tokenMixLo ^ slotPad(vp, newEpoch, 0x1101ULL);
        s.enc_token_mix_hi  = tokenMixHi ^ slotPad(vp, newEpoch, 0x1102ULL);

        s.enc_pro_lo = eff_pro_lo ^ slotPad(vp, newEpoch, 0x2101ULL);
        s.enc_pro_hi = eff_pro_hi ^ slotPad(vp, newEpoch, 0x2102ULL);
        s.enc_pp_lo  = eff_pp_lo  ^ slotPad(vp, newEpoch, 0x2103ULL);
        s.enc_pp_hi  = eff_pp_hi  ^ slotPad(vp, newEpoch, 0x2104ULL);

        size_t kLen = (key.size() <= 95u) ? key.size() : 95u;
        s.enc_pro_key_len = static_cast<uint32_t>(kLen);
        if (kLen > 0) {
            cryptBytesWithPad(vp, newEpoch, 0x4101ULL,
                              reinterpret_cast<const uint8_t*>(key.data()), s.enc_pro_key, kLen);
        }

        if (ppOk) {
            cryptBytesWithPad(vp, newEpoch, 0x3101ULL, ephemRaw, s.enc_pp_ephem, 16);
            cryptBytesWithPad(vp, newEpoch, 0x3102ULL, ppCertSig, s.enc_pp_cert_sig, 64);
            computeProPlusCertMac(vp, newEpoch, sealedHwid64, packed, certExp, ephemRaw, ppCertSig, s.pp_cert_mac);
            s.pp_ed_verified_mono = static_cast<uint64_t>(rawMonoSec());
        }

        if (proOk) {
            uint64_t snapSeed = crypto_prf64_ce(packed ^ sealedHwid64, vp->boot_nonce[0] ^ newEpoch, s.seal_block_digest ^ s.relro_digest);
            s.pro_state_witness = eff_pro_lo ^ crypto_prf64_ce(eff_pro_lo ^ packed, eff_pro_hi ^ sealedHwid64, snapSeed ^ vp->boot_nonce[0] ^ newEpoch);

            uint64_t ppMacFold = fold256To64(s.pp_cert_mac);
            s.pp_state_witness = ppOk
                ? (eff_pp_lo ^ crypto_prf64_ce(eff_pp_lo ^ packed, eff_pp_hi ^ sealedHwid64, ppMacFold ^ vp->boot_nonce[1] ^ newEpoch))
                : 0ULL;

            for (int i = 0; i < 16; ++i) {
                uint64_t cellSalt   = 0x9E3779B97F4A7C15ULL * static_cast<uint64_t>(i + 1) ^ 0x4F1BBCDC85EBCA6BULL;
                uint64_t ppCellSalt = 0xD6E8FEB86659FD93ULL * static_cast<uint64_t>(i + 1) ^ 0x71D3A9C5E8024B6FULL;
                uint64_t cellBind   = crypto_prf64_ce(packed ^ sealedHwid64, newEpoch, cellSalt);
                s.vault_cells[i] = crypto_prf64_ce(eff_pro_lo, eff_pro_hi, cellSalt) ^ vp->boot_nonce[0] ^ cellBind;
                s.pp_cells[i]    = ppOk
                    ? (crypto_prf64_ce(eff_pp_lo, eff_pp_hi, ppCellSalt) ^ vp->boot_nonce[1] ^ crypto_prf64_ce(packed ^ ppMacFold, newEpoch, ppCellSalt))
                    : 0ULL;
            }
        }
        return true;
    });

    if (sealedOk && needApplyPtrs && g_applyMaskedProPtrs) {
        g_applyMaskedProPtrs(pendingMaskedPtrs);
        secureZero(pendingMaskedPtrs, sizeof(pendingMaskedPtrs));
        mutateVaultSlot([&](VaultPageV6* vp, SignedAuthSlotV6& d) -> bool {
            (void)vp;
            d.prev_callbacks_digest = d.callbacks_digest;
            d.callbacks_digest = computeCallbacksDigest();
            return true;
        });
    } else {
        secureZero(pendingMaskedPtrs, sizeof(pendingMaskedPtrs));
    }
    g_rotation_in_progress.store(false, std::memory_order_release);

    secureZero(pt0Sha, sizeof(pt0Sha));
    secureZero(ephemRaw, sizeof(ephemRaw));
    secureZero(ppCertSig, sizeof(ppCertSig));
    secureZero(rvas, sizeof(rvas));
    pro_raw_lo = pro_raw_hi = pp_raw_lo = pp_raw_hi = 0ULL;
    eff_pro_lo = eff_pro_hi = eff_pp_lo = eff_pp_hi = 0ULL;
    rva_dig_lo = rva_dig_hi = tokenMixLo = tokenMixHi = 0ULL;
    wipeTemps();

    if (!proOk || !sealedOk) {
        clearSession();
        res.isValid = false;
        res.isSuccess = false;
        res.message = OBF_STACK("[!] Ошибка целостности среды выполнения").str();
        return res;
    }

    g_last_gate_full_hmac_ms.store(rawMonoMs(), std::memory_order_relaxed);
    g_last_gate_pp_ed_ms.store(rawMonoMs(), std::memory_order_relaxed);
    opt_anti_ban = true;
    opt_anti_kick = true;

    res.isValid = true;
    res.isSuccess = true;
    res.key = key;
    res.hwid = hwid;
    res.durationType = dtype;
    res.daysLeft = daysLeft;
    res.isLifetime = isLifetime;
    res.isProPlus = ppOk;
    res.timestamp = ts;
    res.message = msg.empty() ? OBF_STACK("Подписка активна").str() : msg;
    return res;
}

inline std::string buildProPlusRoomCert(int actorId, const std::string& pfId, const std::string& carTag, const std::string& kxVal) {
    if (!checkProPlusVault<11, 0xA41B92D3u>()) return "0";
    VaultPageV6* page = getVaultPageUnsafe();
    if (!page || page->page_magic != kPageMagic) return "0";

    uint32_t idx = page->active_idx.load(std::memory_order_acquire) & 1u;
    const SignedAuthSlotV6& s = page->slots[idx];

    if (!verifyVaultHeaderAndSlotFull(page, s) || !verifyProPlusCertEd25519Live(page, s)) {
        return "0";
    }

    int64_t expTs = static_cast<int64_t>(s.enc_pp_cert_exp ^ slotPad(page, s.epoch_nonce, 0x2004ULL));
    if (expTs <= 0) return "0";

    uint8_t ephemRaw[16] = {0}, certSig[64] = {0};
    cryptBytesWithPad(page, s.epoch_nonce, 0x3101ULL, s.enc_pp_ephem, ephemRaw, 16);
    cryptBytesWithPad(page, s.epoch_nonce, 0x3102ULL, s.enc_pp_cert_sig, certSig, 64);

    std::string ephem = bytesToHexLower(ephemRaw, 16);
    std::string sigB64 = base64EncodeBytes(certSig, 64);
    secureZero(ephemRaw, sizeof(ephemRaw));
    secureZero(certSig, sizeof(certSig));

    std::string msg = OBF_STACK("PP_V5|").str() + std::to_string(actorId) + "|" + pfId + "|" + carTag + "|" + kxVal;
    std::string mac16 = hmac_sha256(ephem, msg).substr(0, 16);
    std::string out = std::to_string(expTs) + "|" + ephem + "|" + sigB64 + "|" + mac16;

    secureZeroStr(ephem);
    secureZeroStr(sigB64);
    secureZeroStr(msg);
    secureZeroStr(mac16);
    return out;
}

inline bool verifyRemoteProPlusRoomCert(
    int actorId,
    const std::string& pfId,
    const std::string& carTag,
    const std::string& kxVal,
    const std::string& certStr
) {
    if (certStr.empty() || certStr == "0") return false;
    size_t p1 = certStr.find('|');
    if (p1 == std::string::npos) return false;
    size_t p2 = certStr.find('|', p1 + 1);
    if (p2 == std::string::npos) return false;
    size_t p3 = certStr.find('|', p2 + 1);
    if (p3 == std::string::npos) return false;
    if (certStr.find('|', p3 + 1) != std::string::npos) return false;

    std::string expStr   = certStr.substr(0, p1);
    std::string ephemHex = certStr.substr(p1 + 1, p2 - p1 - 1);
    std::string sigB64   = certStr.substr(p2 + 1, p3 - p2 - 1);
    std::string mac16    = certStr.substr(p3 + 1);

    if (ephemHex.size() != 32 || mac16.size() != 16 || sigB64.empty()) return false;
    long long expTs = 0;
    try { expTs = std::stoll(expStr); } catch (...) { return false; }
    long long now = rawRealSec();
    if (now > expTs + 3600 || expTs > now + 90000) return false;

    static std::mutex s_cache_mtx;
    static std::unordered_map<std::string, long long> s_verified_cache;

    bool sigVerified = false;
    {
        std::lock_guard<std::mutex> lk(s_cache_mtx);
        auto it = s_verified_cache.find(ephemHex);
        if (it != s_verified_cache.end() && it->second == expTs) {
            sigVerified = true;
        }
    }

    if (!sigVerified) {
        std::vector<uint8_t> sigBytes;
        if (!base64DecodeBytes(sigB64, sigBytes) || sigBytes.size() != 64) {
            return false;
        }
        std::string pre = OBF_STACK("ZOV_CN_V5|").str() + ephemHex;
        std::string cn = sha256_hex(pre.data(), pre.size()).substr(0, 16);
        std::string certPayload = OBF_STACK("PPCERT_V5|").str() + cn + "|" + expStr;

        uint8_t pubKey[32] = {0};
        getEd25519PubKey(pubKey);
        sigVerified = ed25519_tiny::verify(sigBytes.data(), reinterpret_cast<const uint8_t*>(certPayload.data()), certPayload.size(), pubKey);
        secureZero(pubKey, sizeof(pubKey));
        secureZero(sigBytes.data(), sigBytes.size());
        secureZeroStr(pre);
        secureZeroStr(cn);
        secureZeroStr(certPayload);

        if (!sigVerified) return false;

        std::lock_guard<std::mutex> lk(s_cache_mtx);
        if (s_verified_cache.size() >= 64) {
            s_verified_cache.clear();
        }
        s_verified_cache[ephemHex] = expTs;
    }

    std::string msg = OBF_STACK("PP_V5|").str() + std::to_string(actorId) + "|" + pfId + "|" + carTag + "|" + kxVal;
    std::string expectedMac = hmac_sha256(ephemHex, msg).substr(0, 16);
    bool ok = secure_compare(mac16, expectedMac);
    secureZeroStr(msg);
    secureZeroStr(expectedMac);
    return ok;
}

#define isProAuthorized() checkProVault<(__COUNTER__ & 15), (uint32_t)(__LINE__ * 0x45D9F3B1u + (__COUNTER__ * 0x1B873593u))>()
#define isProPlusAuthorized() auth_guard::checkProPlusVault<(__COUNTER__ & 15), (uint32_t)(__LINE__ * 0x9E3779B1u + (__COUNTER__ * 0x85EBCA77u))>()
#define PRO_PTR(fn) auth_guard::unwrapProPtr<typename std::decay<decltype(fn)>::type, (uint32_t)(__COUNTER__ * 0x85EBCA6Bu + __LINE__ * 0xCC9E2D51u)>(fn)
#define PROPLUS_PTR(fn) auth_guard::unwrapProPlusPtr<typename std::decay<decltype(fn)>::type, (uint32_t)(__COUNTER__ * 0xC2B2AE35u + __LINE__ * 0x27D4EB2Fu)>(fn)

}
