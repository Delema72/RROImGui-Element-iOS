#ifndef ELEMENT_MODEL_PACK_LOADER_HPP
#define ELEMENT_MODEL_PACK_LOADER_HPP

#include "../ios_compat.hpp"
#include <zlib.h>
#include <sys/stat.h>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <string>
#include <thread>
#include <vector>



enum EpakModelId {
    EPAK_MQ9   = 0,
    EPAK_MERC  = 1,
    EPAK_JEEP  = 2,
    EPAK_C37   = 3,
    EPAK_CLS   = 4,
    EPAK_S65   = 5,
    EPAK_CAMRY = 6,
    EPAK_E34   = 7,
    EPAK_GT3   = 8,
    EPAK_M5    = 9,
    EPAK_GTR   = 10,
    EPAK_CHEBUREK = 11,
    EPAK_WINTER_GARAGE = 12,
    EPAK_WINTER_STADIUM = 13,
    EPAK_AZIMUT = 14,
    EPAK_TCO_WINTERLAKE = 15,
    EPAK_TCO_STADIUM = 16,
    EPAK_MCBOAT = 17,
    EPAK_T34    = 18,
    EPAK_COCACOLA = 19,
    EPAK_M3     = 20,
    EPAK_ROSSA  = 21,
    EPAK_M8     = 22,
    EPAK_SUPRA  = 23,
    EPAK_R33    = 24,
    EPAK_CHARGER = 25,
    EPAK_S1000RR = 26,
    EPAK_PEELP50 = 27,
    EPAK_VAZ2115 = 28,
    EPAK_VAZ2115_SPORT = 29,
    EPAK_C219   = 30,
    EPAK_PARTA  = 31,
    EPAK_KALINA = 32,
    EPAK_X7     = 33,
    EPAK_GLS600 = 34,
    EPAK_PIG_DEMON = 35,
    EPAK_GRANTA_FL = 36,
    EPAK_R35_LE    = 37,
    EPAK_M2        = 38,
    EPAK_WINTER_GARAGES = 39,
    EPAK_OLD_GARAGES    = 40,
    EPAK_COUNT  = 41
};

enum EpakState {
    EPAK_IDLE        = 0,
    EPAK_DOWNLOADING = 1,
    EPAK_READY       = 2,
    EPAK_ERROR       = 3
};

struct EpakData {
    uint32_t flags = 0;
    uint32_t geomRawSize = 0;
    std::vector<uint8_t> geomZlib;
    std::vector<uint8_t> tex1;
    std::vector<uint8_t> tex2;
    std::vector<uint8_t> rawBlob;
};

namespace epak_detail {

#pragma pack(push, 1)
struct EpakHeader {
    char     magic[4];
    uint32_t version;
    uint32_t flags;
    uint32_t geomRawSize;
    uint32_t geomZlibSize;
    uint32_t tex1Size;
    uint32_t tex2Size;
    uint32_t crc32;
};
#pragma pack(pop)

static_assert(sizeof(EpakHeader) == 32, "EpakHeader must be 32 bytes");

struct EpakSlot {
    std::mutex mutex;
    std::atomic<int> state{ EPAK_IDLE };
    std::atomic<int> progressPct{ 0 };
    std::atomic<bool> workerActive{ false };
    uint64_t lastRetryMs = 0;
    bool hasData = false;
    EpakData data;
};

inline EpakSlot g_slots[EPAK_COUNT];

inline uint64_t nowMs() {
    return (uint64_t)std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count();
}

inline const char* getPakFileName(EpakModelId id) {
    switch (id) {
        case EPAK_MQ9:  return OBF_STR("mq9.epak");
        case EPAK_MERC: return OBF_STR("merc.epak");
        case EPAK_JEEP: return OBF_STR("jeep.epak");
        case EPAK_C37:  return OBF_STR("c37.epak");
        case EPAK_CLS:   return OBF_STR("cls_v2.epak");
        case EPAK_S65:   return OBF_STR("s65_v4.epak");
        case EPAK_CAMRY: return OBF_STR("camry_v4.epak");
        case EPAK_E34:   return OBF_STR("e34_v4.epak");
        case EPAK_GT3:   return OBF_STR("gt3_v3.epak");
        case EPAK_M5:    return OBF_STR("m5f90_v3.epak");
        case EPAK_GTR:   return OBF_STR("gtr_mw_v2.epak");
        case EPAK_CHEBUREK: return OBF_STR("cheburek_v3.epak");
        case EPAK_WINTER_GARAGE: return OBF_STR("winter_garage_v2.epak");
        case EPAK_WINTER_STADIUM: return OBF_STR("winter_stadium_v2.epak");
        case EPAK_AZIMUT:         return OBF_STR("azimut_v2.epak");
        case EPAK_TCO_WINTERLAKE: return OBF_STR("winterlake_tco.epak");
        case EPAK_TCO_STADIUM:    return OBF_STR("stadium_tco.epak");
        case EPAK_MCBOAT:         return OBF_STR("mcboat_v2.epak");
        case EPAK_T34:            return OBF_STR("t34_v3.epak");
        case EPAK_COCACOLA:       return OBF_STR("cocacola_v2.epak");
        case EPAK_M3:             return OBF_STR("m3comp_v6.epak");
        case EPAK_ROSSA:          return OBF_STR("rossa_v7.epak");
        case EPAK_M8:             return OBF_STR("m8f92_v1.epak");
        case EPAK_SUPRA:          return OBF_STR("supra_v1.epak");
        case EPAK_R33:            return OBF_STR("r33_v3.epak");
        case EPAK_CHARGER:        return OBF_STR("charger70_v2.epak");
        case EPAK_S1000RR:        return OBF_STR("s1000rr_v1.epak");
        case EPAK_PEELP50:        return OBF_STR("peelp50_v1.epak");
        case EPAK_VAZ2115:        return OBF_STR("vaz2115_v1.epak");
        case EPAK_VAZ2115_SPORT:  return OBF_STR("vaz2115_sport_v1.epak");
        case EPAK_C219:           return OBF_STR("c219_v1.epak");
        case EPAK_PARTA:          return OBF_STR("parta_v1.epak");
        case EPAK_KALINA:         return OBF_STR("kalina_v1.epak");
        case EPAK_X7:             return OBF_STR("bmwx7_v1.epak");
        case EPAK_GLS600:         return OBF_STR("maybach_gls_v1.epak");
        case EPAK_PIG_DEMON:      return OBF_STR("pig_demon_v1.epak");
        case EPAK_GRANTA_FL:      return OBF_STR("granta_fl_v3.epak");
        case EPAK_R35_LE:         return OBF_STR("gtr_r35_le_v4.epak");
        case EPAK_M2:             return OBF_STR("bmwm2_v4.epak");
        case EPAK_WINTER_GARAGES: return OBF_STR("winter_garages_v6.epak");
        case EPAK_OLD_GARAGES:    return OBF_STR("old_garages_v1.epak");
        default:         return "";
    }
}

inline void ensureDirExists(const std::string& path) {
    if (path.empty()) return;
    size_t pos = 1;
    while ((pos = path.find('/', pos)) != std::string::npos) {
        std::string sub = path.substr(0, pos);
        mkdir(sub.c_str(), 0777);
        ++pos;
    }
    mkdir(path.c_str(), 0777);
}

inline std::vector<std::string> getCacheDirs() {
    std::vector<std::string> dirs;
    dirs.push_back(std::string(RRO_GetDocumentsDir()) + OBF_STR("/element_models"));
    return dirs;
}

inline bool parseCustomMapPak(const std::vector<uint8_t>& raw, const char magic4[4],
                              uint32_t expectedVer, uint32_t expectedTexCount,
                              size_t headerBytes, EpakData& out) {
    if (raw.size() < headerBytes || raw.size() > 32ULL * 1024ULL * 1024ULL) return false;
    if (memcmp(raw.data(), magic4, 4) != 0) return false;
    uint32_t ver = 0, geomRaw = 0, geomZlib = 0, texCnt = 0;
    memcpy(&ver,      raw.data() + 4,  4);
    memcpy(&geomRaw,  raw.data() + 8,  4);
    memcpy(&geomZlib, raw.data() + 12, 4);
    memcpy(&texCnt,   raw.data() + 16, 4);
    if (ver != expectedVer || texCnt != expectedTexCount || geomRaw == 0 || geomZlib == 0) return false;

    uint64_t expectedSize = (uint64_t)headerBytes + (uint64_t)geomZlib;
    for (uint32_t i = 0; i < expectedTexCount; ++i) {
        uint32_t ts = 0;
        memcpy(&ts, raw.data() + 20 + i * 4, 4);
        expectedSize += ts;
    }
    if (expectedSize != raw.size()) return false;

    uint32_t expectedCrc = 0;
    memcpy(&expectedCrc, raw.data() + 20 + expectedTexCount * 4, 4);
    const uint8_t* payload = raw.data() + headerBytes;
    uint32_t actualCrc = (uint32_t)crc32(0L, payload, (uInt)(raw.size() - headerBytes));
    if (actualCrc != expectedCrc) return false;

    out.flags = ((uint32_t)magic4[0] << 24) | ((uint32_t)magic4[1] << 16) |
                ((uint32_t)magic4[2] << 8)  | (uint32_t)magic4[3];
    out.geomRawSize = geomRaw;
    out.geomZlib.clear();
    out.tex1.clear();
    out.tex2.clear();
    out.rawBlob = raw;
    return true;
}

inline bool parseAndVerifyEpak(const std::vector<uint8_t>& raw, EpakData& out) {
    if (raw.size() >= 4) {
        if (memcmp(raw.data(), "WLMP", 4) == 0) return parseCustomMapPak(raw, "WLMP", 3, 14, 80, out);
        if (memcmp(raw.data(), "STMP", 4) == 0) return parseCustomMapPak(raw, "STMP", 1, 10, 64, out);
    }
    if (raw.size() < sizeof(EpakHeader)) return false;
    EpakHeader hdr{};
    memcpy(&hdr, raw.data(), sizeof(EpakHeader));
    if (memcmp(hdr.magic, "EPAK", 4) != 0) return false;
    if (hdr.version != 1) return false;
    if (hdr.geomRawSize == 0 || hdr.geomZlibSize == 0) return false;

    uint64_t expectedSize = (uint64_t)sizeof(EpakHeader) +
                            (uint64_t)hdr.geomZlibSize +
                            (uint64_t)hdr.tex1Size +
                            (uint64_t)hdr.tex2Size;
    if (expectedSize != raw.size() || expectedSize > 32ULL * 1024ULL * 1024ULL) {
        return false;
    }

    const uint8_t* payload = raw.data() + sizeof(EpakHeader);
    size_t payloadSize = raw.size() - sizeof(EpakHeader);
    uint32_t actualCrc = (uint32_t)crc32(0L, payload, (uInt)payloadSize);
    if (actualCrc != hdr.crc32) {
        return false;
    }

    out.flags = hdr.flags;
    out.geomRawSize = hdr.geomRawSize;
    out.rawBlob.clear();
    size_t off = 0;
    out.geomZlib.assign(payload + off, payload + off + hdr.geomZlibSize);
    off += hdr.geomZlibSize;
    out.tex1.assign(payload + off, payload + off + hdr.tex1Size);
    off += hdr.tex1Size;
    out.tex2.assign(payload + off, payload + off + hdr.tex2Size);
    return true;
}

inline bool loadEpakFromDisk(const char* fileName, std::vector<uint8_t>& outRaw) {
    for (const auto& dir : getCacheDirs()) {
        std::string fullPath = dir + "/" + fileName;
        FILE* f = fopen(fullPath.c_str(), "rb");
        if (!f) continue;

        if (fseek(f, 0, SEEK_END) != 0) {
            fclose(f);
            continue;
        }
        long fsz = ftell(f);
        if (fsz <= (long)sizeof(EpakHeader) || fsz > 32L * 1024L * 1024L) {
            fclose(f);
            remove(fullPath.c_str());
            continue;
        }
        rewind(f);
        outRaw.resize((size_t)fsz);
        size_t got = fread(outRaw.data(), 1, (size_t)fsz, f);
        fclose(f);
        if (got != (size_t)fsz) {
            outRaw.clear();
            continue;
        }
        return true;
    }
    return false;
}

inline bool saveEpakToDisk(const char* fileName, const std::vector<uint8_t>& raw) {
    if (raw.empty()) return false;
    for (const auto& dir : getCacheDirs()) {
        ensureDirExists(dir);
        std::string finalPath = dir + "/" + fileName;
        std::string tmpPath   = finalPath + OBF_STR(".tmp");

        FILE* f = fopen(tmpPath.c_str(), "wb");
        if (!f) continue;

        size_t written = fwrite(raw.data(), 1, raw.size(), f);
        int flushOk = fflush(f);
        fclose(f);

        if (written == raw.size() && flushOk == 0) {
            remove(finalPath.c_str());
            if (rename(tmpPath.c_str(), finalPath.c_str()) == 0) {
                return true;
            }
        }
        remove(tmpPath.c_str());
    }
    return false;
}

inline bool downloadBinaryViaIos(const std::string& urlStr, std::vector<uint8_t>& outRaw, std::atomic<int>& progressPct) {
    if (urlStr.empty()) return false;
    progressPct.store(25, std::memory_order_relaxed);
    int code = 0;
    bool ok = RRO_HttpGetBytes(urlStr, outRaw, code);
    if (ok) progressPct.store(100, std::memory_order_relaxed);
    return ok && !outRaw.empty();
}

inline void workerProc(EpakModelId id) {
    EpakSlot& slot = g_slots[id];
    const char* fileName = getPakFileName(id);
    std::vector<uint8_t> raw;
    EpakData parsed;

    if (loadEpakFromDisk(fileName, raw) && parseAndVerifyEpak(raw, parsed)) {
        {
            std::lock_guard<std::mutex> lk(slot.mutex);
            slot.data = std::move(parsed);
            slot.hasData = true;
        }
        slot.progressPct.store(100, std::memory_order_release);
        slot.state.store(EPAK_READY, std::memory_order_release);
        slot.workerActive.store(false, std::memory_order_release);
        return;
    }

    bool fetchedAndSaved = false;
    {
        const std::string fStr(fileName);
        const std::string urls[4] = {
            std::string(OBF_STR("https://primeworlds.ru:8443/models/")) + fStr,
            std::string(OBF_STR("https://primeworlds.ru/models/")) + fStr,
            std::string(OBF_STR("http://primeworlds.ru/models/")) + fStr,
            std::string(OBF_STR("http://87.120.166.232/models/")) + fStr
        };
        for (const std::string& url : urls) {
            raw.clear();
            slot.progressPct.store(0, std::memory_order_relaxed);
            if (downloadBinaryViaIos(url, raw, slot.progressPct) && parseAndVerifyEpak(raw, parsed)) {
                saveEpakToDisk(fileName, raw);
                {
                    std::lock_guard<std::mutex> lk(slot.mutex);
                    slot.data = std::move(parsed);
                    slot.hasData = true;
                }
                slot.progressPct.store(100, std::memory_order_release);
                slot.state.store(EPAK_READY, std::memory_order_release);
                fetchedAndSaved = true;
                break;
            }
        }
    }

    if (!fetchedAndSaved) {
        std::lock_guard<std::mutex> lk(slot.mutex);
        slot.lastRetryMs = nowMs();
        slot.state.store(EPAK_ERROR, std::memory_order_release);
    }
    slot.workerActive.store(false, std::memory_order_release);
}

}

inline int epakGetState(EpakModelId id) {
    if (id < 0 || id >= EPAK_COUNT) return EPAK_ERROR;
    return epak_detail::g_slots[id].state.load(std::memory_order_acquire);
}

inline int epakGetProgress(EpakModelId id) {
    if (id < 0 || id >= EPAK_COUNT) return 0;
    return epak_detail::g_slots[id].progressPct.load(std::memory_order_acquire);
}

inline void epakRequestLoad(EpakModelId id) {
    if (id < 0 || id >= EPAK_COUNT) return;
    auto& slot = epak_detail::g_slots[id];
    int cur = slot.state.load(std::memory_order_acquire);
    if (cur == EPAK_READY || cur == EPAK_DOWNLOADING) return;

    if (cur == EPAK_ERROR) {
        std::lock_guard<std::mutex> lk(slot.mutex);
        if (epak_detail::nowMs() - slot.lastRetryMs < 10000ULL) return;
    }

    bool expected = false;
    if (!slot.workerActive.compare_exchange_strong(expected, true, std::memory_order_acq_rel)) {
        return;
    }
    slot.progressPct.store(0, std::memory_order_relaxed);
    slot.state.store(EPAK_DOWNLOADING, std::memory_order_release);
    std::thread(epak_detail::workerProc, id).detach();
}

inline bool epakAcquireData(EpakModelId id, EpakData& outData) {
    if (id < 0 || id >= EPAK_COUNT) return false;
    auto& slot = epak_detail::g_slots[id];

    if (slot.state.load(std::memory_order_acquire) != EPAK_READY) {
        epakRequestLoad(id);
        return false;
    }

    {
        std::lock_guard<std::mutex> lk(slot.mutex);
        if (slot.hasData) {
            outData = slot.data;
            return true;
        }
    }

    std::vector<uint8_t> raw;
    const char* fileName = epak_detail::getPakFileName(id);
    if (epak_detail::loadEpakFromDisk(fileName, raw) && epak_detail::parseAndVerifyEpak(raw, outData)) {
        return true;
    }

    slot.state.store(EPAK_IDLE, std::memory_order_release);
    epakRequestLoad(id);
    return false;
}

inline void epakReleaseCpuRam(EpakModelId id) {
    if (id < 0 || id >= EPAK_COUNT) return;
    auto& slot = epak_detail::g_slots[id];
    std::lock_guard<std::mutex> lk(slot.mutex);
    slot.hasData = false;
    slot.data.geomZlib.clear();
    slot.data.geomZlib.shrink_to_fit();
    slot.data.tex1.clear();
    slot.data.tex1.shrink_to_fit();
    slot.data.tex2.clear();
    slot.data.tex2.shrink_to_fit();
    slot.data.rawBlob.clear();
    slot.data.rawBlob.shrink_to_fit();
}

#endif
