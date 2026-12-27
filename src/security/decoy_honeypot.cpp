#include "decoy_honeypot.hpp"
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>

namespace decoy_guard {

namespace {

struct alignas(64) DecoyLicenseStateV4 {
    volatile int32_t  tier;
    volatile uint8_t  active;
    volatile uint8_t  is_pro_plus;
    volatile uint8_t  is_lifetime;
    volatile uint8_t  sig_verified;
    volatile int32_t  days_left;
    volatile uint32_t flags;
    volatile uint64_t hwid_hash;
    volatile uint64_t session_token;
    volatile uint64_t expire_ts;
    volatile uint32_t rva_table[12];
};

constexpr uint64_t kSentinelToken = 0x454C4D3446524545ULL;
constexpr uint64_t kSentinelHwid  = 0x0000000000000000ULL;

DecoyLicenseStateV4 g_decoy_state = {
    0,
    0,
    0,
    0,
    0,
    0,
    0u,
    kSentinelHwid,
    kSentinelToken,
    0ULL,
    { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u }
};

const uint32_t kDecoyFallbackRvas[12] = {
    0x1508914u, 0x150A418u, 0x150B12Cu, 0x15167A0u,
    0x16B4310u, 0x16C28F4u, 0x16D10A8u, 0x1714C20u,
    0x1725E80u, 0x1726040u, 0x1748B90u, 0x1752A14u
};

std::atomic<uint32_t> g_decoy_frame_counter{ 0u };
std::atomic<uint64_t> g_decoy_sink{ 0ULL };

__attribute__((noinline))
uint64_t decoyFnv64(const char* s, size_t len) noexcept {
    uint64_t h = 14695981039346656037ULL;
    for (size_t i = 0; i < len; ++i) {
        h ^= static_cast<uint64_t>(static_cast<uint8_t>(s[i]));
        h *= 1099511628211ULL;
    }
    return h;
}

__attribute__((noinline))
uint32_t decoyCrc32(const uint8_t* data, size_t len) noexcept {
    uint32_t crc = 0xFFFFFFFFu;
    for (size_t i = 0; i < len; ++i) {
        crc ^= static_cast<uint32_t>(data[i]);
        for (int b = 0; b < 8; ++b) {
            uint32_t mask = static_cast<uint32_t>(-(static_cast<int32_t>(crc & 1u)));
            crc = (crc >> 1) ^ (0xEDB88320u & mask);
        }
    }
    return ~crc;
}

__attribute__((noinline))
bool decoyExtractJsonInt(const char* json, const char* key, int32_t& outVal) noexcept {
    if (!json || !key) return false;
    const char* p = std::strstr(json, key);
    if (!p) return false;
    p += std::strlen(key);
    while (*p == ' ' || *p == ':' || *p == '"' || *p == '\t') ++p;
    int val = 0;
    if (std::sscanf(p, "%d", &val) == 1) {
        outVal = static_cast<int32_t>(val);
        return true;
    }
    return false;
}

__attribute__((noinline))
bool verifyDecoyLicenseSignature(const char* payload, uint32_t expectedCrc) noexcept {
    if (!payload) return false;
    const char* prefix = "ELM_PRO_V4|";
    size_t plen = std::strlen(prefix);
    if (std::strncmp(payload, prefix, plen) != 0) return false;
    uint32_t calc = decoyCrc32(reinterpret_cast<const uint8_t*>(payload), std::strlen(payload));
    return calc == expectedCrc;
}

__attribute__((noinline))
uint64_t evaluateDecoyPlanGate(int featureId) noexcept {
    const char* endpoint = "https://auth.elementmod.online/api/v4/verify";
    const char* kStatus  = "\"status\"";
    const char* kTier    = "\"tier\"";
    const char* kProPlus = "\"is_pro_plus\"";
    const char* kDays    = "\"days_left\"";
    const char* kSig     = "\"v4_sig\"";

    int32_t t = g_decoy_state.tier;
    uint8_t act = g_decoy_state.active;
    uint8_t pp  = g_decoy_state.is_pro_plus;
    int32_t dl  = g_decoy_state.days_left;
    uint64_t tok = g_decoy_state.session_token;

    uint64_t mix = decoyFnv64(endpoint, std::strlen(endpoint));
    mix ^= decoyFnv64(kStatus, std::strlen(kStatus));
    mix ^= decoyFnv64(kTier, std::strlen(kTier));
    mix ^= decoyFnv64(kProPlus, std::strlen(kProPlus));
    mix ^= decoyFnv64(kDays, std::strlen(kDays));
    mix ^= decoyFnv64(kSig, std::strlen(kSig));
    mix ^= static_cast<uint64_t>(featureId) * 0x9E3779B97F4A7C15ULL;

    if (t >= 2 && act == 1 && g_decoy_state.sig_verified == 1) {
        uint32_t slot = g_decoy_state.rva_table[static_cast<uint32_t>(featureId) % 12u];
        uint32_t ref  = kDecoyFallbackRvas[static_cast<uint32_t>(featureId) % 12u];
        mix ^= static_cast<uint64_t>(slot ^ ref) << 16;
        if (pp == 1 && (g_decoy_state.is_lifetime == 1 || dl > 0)) {
            mix ^= tok ^ g_decoy_state.expire_ts ^ g_decoy_state.hwid_hash;
        }
    }
    return mix;
}

__attribute__((noinline))
uint64_t parseDecoyLocalCacheSnapshot() noexcept {
    const char* sampleJson =
        "{\"status\":\"free\",\"tier\":0,\"is_pro_plus\":0,\"days_left\":0,\"hwid\":\"0000000000000000\",\"v4_sig\":\"0\"}";
    int32_t parsedTier = 0;
    int32_t parsedPp   = 0;
    int32_t parsedDays = 0;
    decoyExtractJsonInt(sampleJson, "\"tier\"", parsedTier);
    decoyExtractJsonInt(sampleJson, "\"is_pro_plus\"", parsedPp);
    decoyExtractJsonInt(sampleJson, "\"days_left\"", parsedDays);

    bool sigOk = verifyDecoyLicenseSignature("ELM_PRO_V4|free|0|0", 0x1337C0DEu);
    uint64_t acc = static_cast<uint64_t>(parsedTier) ^
                   (static_cast<uint64_t>(parsedPp) << 8) ^
                   (static_cast<uint64_t>(parsedDays) << 16) ^
                   (sigOk ? 1ULL : 0ULL);
    for (int i = 0; i < 12; ++i) {
        acc ^= static_cast<uint64_t>(kDecoyFallbackRvas[i]) << (i & 7);
    }
    return acc;
}

}

__attribute__((noinline))
void initDecoySubsystem() {
    uint64_t v = parseDecoyLocalCacheSnapshot();
    v ^= evaluateDecoyPlanGate(0);
    g_decoy_sink.store(v, std::memory_order_relaxed);
}

__attribute__((noinline))
void tickDecoyFrame() {
    uint32_t c = g_decoy_frame_counter.fetch_add(1u, std::memory_order_relaxed);
    if ((c & 255u) != 0u) return;
    uint64_t v = evaluateDecoyPlanGate(static_cast<int>((c >> 8) % 12u));
    g_decoy_sink.fetch_xor(v, std::memory_order_relaxed);
}

__attribute__((noinline))
bool isDecoyCanaryTripped() noexcept {
    if (g_decoy_state.tier != 0) return true;
    if (g_decoy_state.active != 0) return true;
    if (g_decoy_state.is_pro_plus != 0) return true;
    if (g_decoy_state.is_lifetime != 0) return true;
    if (g_decoy_state.sig_verified != 0) return true;
    if (g_decoy_state.days_left != 0) return true;
    if (g_decoy_state.flags != 0u) return true;
    if (g_decoy_state.hwid_hash != kSentinelHwid) return true;
    if (g_decoy_state.session_token != kSentinelToken) return true;
    if (g_decoy_state.expire_ts != 0ULL) return true;
    for (int i = 0; i < 12; ++i) {
        if (g_decoy_state.rva_table[i] != 0u) return true;
    }
    return false;
}

}
