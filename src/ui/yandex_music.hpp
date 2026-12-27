#pragma once

#include "../ios_compat.hpp"
#include <sys/stat.h>
#include <unistd.h>
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "imgui.h"
#include "podval_style.hpp"
#include "watermark.hpp"
#include "ui_sound.hpp"
#include "music_mod.hpp"

extern void openBrowserUrl(const std::string& url);
extern std::string getClipboardText();
extern void copyToClipboard(const std::string& text, const std::string& label);

namespace yandex_music {

static constexpr const char* kClientId     = "23cabbbdc6cd418abb4b39c32c41195d";
static constexpr const char* kClientSecret = "53bc75238f0c4d08a118e51fe9203300";
static constexpr const char* kDeviceCodeUrl = "https://oauth.yandex.ru/device/code";
static constexpr const char* kTokenUrl      = "https://oauth.yandex.ru/token";
static constexpr const char* kApiBase       = "https://api.music.yandex.net";
static constexpr const char* kSignSalt      = "XGRlBW9FXlekgbPrRHuSiA";

struct TrackItem {
    std::string id;
    std::string title;
    std::string artist;
    std::string coverUrl;
    int durationMs = 0;
    bool cached = false;
};

struct DecodedCover {
    std::string trackId;
    unsigned char* rgba = nullptr;
    int w = 0, h = 0;
};

inline std::atomic<int> g_dl_progress{-1};
inline std::atomic<bool> g_prefetch_busy{false};
inline std::mutex g_cover_mutex;
inline std::unordered_map<std::string, ImTextureID> g_cover_tex;
inline std::unordered_set<std::string> g_cover_inflight;
inline std::unordered_set<std::string> g_cover_failed;
inline std::vector<DecodedCover> g_cover_ready;
inline std::atomic<int> g_cover_workers{0};

inline std::atomic<bool> g_open{false};
inline std::atomic<bool> g_busy{false};
inline std::atomic<bool> g_logged_in{false};
inline std::atomic<bool> g_has_plus{false};
inline std::atomic<bool> g_is_playing{false};
inline std::atomic<bool> g_is_loading_track{false};
inline std::atomic<int>  g_cur_idx{-1};
inline std::atomic<int>  g_pos_ms{0};
inline std::atomic<int>  g_dur_ms{0};
inline std::atomic<float> g_volume{0.75f};
inline std::atomic<int>  g_seek_req_ms{-1};
inline std::atomic<int>  g_play_seq{0};
inline std::atomic<bool> g_token_loaded{false};

inline std::mutex g_mutex;
inline std::string g_token;
inline std::string g_uid;
inline std::string g_login_name;
inline std::string g_status_msg = "Нажмите «Войти по коду» — токен подтянется сам";
inline std::string g_user_code;
inline std::string g_verify_url = "https://ya.ru/device";
inline std::atomic<bool> g_device_polling{false};
inline std::atomic<int>  g_device_seq{0};
inline std::atomic<bool> g_copy_code_req{false};
inline std::vector<TrackItem> g_tracks;


inline std::mutex g_mp_mutex;
inline int64_t g_last_poll_ms = 0;
inline float g_list_scroll = 0.0f;
inline float g_list_scroll_vel = 0.0f;
inline float g_list_scroll_max = 0.0f;
inline int   g_repeat_mode = 0;
inline bool  g_shuffle = false;
inline bool  g_scroll_to_cur = false;

static inline int64_t nowMs() {
    using namespace std::chrono;
    return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
}

static inline void setStatus(const std::string& msg) {
    std::lock_guard<std::mutex> lk(g_mutex);
    g_status_msg = msg;
}

static inline std::string getStatus() {
    std::lock_guard<std::mutex> lk(g_mutex);
    return g_status_msg;
}

static inline std::string md5Hex(const std::string& input) {
    static const uint32_t k[64] = {
        0xd76aa478,0xe8c7b756,0x242070db,0xc1bdceee,0xf57c0faf,0x4787c62a,0xa8304613,0xfd469501,
        0x698098d8,0x8b44f7af,0xffff5bb1,0x895cd7be,0x6b901122,0xfd987193,0xa679438e,0x49b40821,
        0xf61e2562,0xc040b340,0x265e5a51,0xe9b6c7aa,0xd62f105d,0x02441453,0xd8a1e681,0xe7d3fbc8,
        0x21e1cde6,0xc33707d6,0xf4d50d87,0x455a14ed,0xa9e3e905,0xfcefa3f8,0x676f02d9,0x8d2a4c8a,
        0xfffa3942,0x8771f681,0x6d9d6122,0xfde5380c,0xa4beea44,0x4bdecfa9,0xf6bb4b60,0xbebfbc70,
        0x289b7ec6,0xeaa127fa,0xd4ef3085,0x04881d05,0xd9d4d039,0xe6db99e5,0x1fa27cf8,0xc4ac5665,
        0xf4292244,0x432aff97,0xab9423a7,0xfc93a039,0x655b59c3,0x8f0ccc92,0xffeff47d,0x85845dd1,
        0x6fa87e4f,0xfe2ce6e0,0xa3014314,0x4e0811a1,0xf7537e82,0xbd3af235,0x2ad7d2bb,0xeb86d391
    };
    static const uint32_t s[64] = {
        7,12,17,22,7,12,17,22,7,12,17,22,7,12,17,22,
        5, 9,14,20,5, 9,14,20,5, 9,14,20,5, 9,14,20,
        4,11,16,23,4,11,16,23,4,11,16,23,4,11,16,23,
        6,10,15,21,6,10,15,21,6,10,15,21,6,10,15,21
    };
    auto rotl = [](uint32_t x, uint32_t c) -> uint32_t { return (x << c) | (x >> (32u - c)); };

    std::vector<uint8_t> buf(input.begin(), input.end());
    uint64_t bitLen = (uint64_t)buf.size() * 8ULL;
    buf.push_back(0x80);
    while ((buf.size() % 64) != 56) buf.push_back(0x00);
    for (int i = 0; i < 8; ++i) buf.push_back((uint8_t)((bitLen >> (8 * i)) & 0xFF));

    uint32_t h0 = 0x67452301, h1 = 0xefcdab89, h2 = 0x98badcfe, h3 = 0x10325476;
    for (size_t off = 0; off < buf.size(); off += 64) {
        uint32_t w[16];
        for (int i = 0; i < 16; ++i) {
            w[i] = (uint32_t)buf[off + i*4]
                 | ((uint32_t)buf[off + i*4 + 1] << 8)
                 | ((uint32_t)buf[off + i*4 + 2] << 16)
                 | ((uint32_t)buf[off + i*4 + 3] << 24);
        }
        uint32_t a = h0, b = h1, c = h2, d = h3;
        for (uint32_t i = 0; i < 64; ++i) {
            uint32_t f, g;
            if (i < 16)      { f = (b & c) | ((~b) & d); g = i; }
            else if (i < 32) { f = (d & b) | ((~d) & c); g = (5 * i + 1) % 16; }
            else if (i < 48) { f = b ^ c ^ d;            g = (3 * i + 5) % 16; }
            else             { f = c ^ (b | (~d));       g = (7 * i) % 16; }
            uint32_t tmp = d;
            d = c;
            c = b;
            b = b + rotl(a + f + k[i] + w[g], s[i]);
            a = tmp;
        }
        h0 += a; h1 += b; h2 += c; h3 += d;
    }
    uint32_t digest[4] = { h0, h1, h2, h3 };
    char out[33];
    for (int i = 0; i < 4; ++i) {
        snprintf(out + i * 8, 9, "%02x%02x%02x%02x",
                 digest[i] & 0xFF, (digest[i] >> 8) & 0xFF,
                 (digest[i] >> 16) & 0xFF, (digest[i] >> 24) & 0xFF);
    }
    out[32] = '\0';
    return std::string(out);
}

static inline std::string getCacheDir() {
    std::string dir = std::string(RRO_GetCacheDir()) + "/ym_cache";
    mkdir(dir.c_str(), 0700);
    return dir;
}

static inline std::string getTrackCachePath(const std::string& id) {
    return getCacheDir() + "/" + id + ".mp3";
}

static inline std::string getCoverCachePath(const std::string& id) {
    return getCacheDir() + "/" + id + ".jpg";
}

static inline bool isTrackCachedOnDisk(const std::string& id) {
    if (id.empty()) return false;
    struct stat st{};
    return (stat(getTrackCachePath(id).c_str(), &st) == 0 && st.st_size > 16384);
}

static inline bool httpDownloadToFile(const std::string& urlStr, const std::string& destPath, std::atomic<int>* progressOut = nullptr) {
    std::string tmpPath = destPath + ".part";
    if (progressOut) progressOut->store(20, std::memory_order_relaxed);
    bool ok = RRO_HttpDownloadToFile(urlStr, tmpPath);
    if (ok) {
        rename(tmpPath.c_str(), destPath.c_str());
        chmod(destPath.c_str(), 0600);
    } else {
        unlink(tmpPath.c_str());
    }
    if (progressOut) progressOut->store(-1, std::memory_order_relaxed);
    return ok;
}

static inline void flushCoverUploads() {
    std::vector<DecodedCover> batch;
    {
        std::lock_guard<std::mutex> lk(g_cover_mutex);
        int take = std::min((int)g_cover_ready.size(), 3);
        for (int i = 0; i < take; ++i) {
            batch.push_back(g_cover_ready.back());
            g_cover_ready.pop_back();
        }
    }
    for (auto& dc : batch) {
        if (dc.rgba && dc.w > 0 && dc.h > 0) {
            void* tex = RRO_CreateMetalTextureFromRGBA(dc.rgba, dc.w, dc.h);
            if (tex) {
                std::lock_guard<std::mutex> lk(g_cover_mutex);
                g_cover_tex[dc.trackId] = reinterpret_cast<ImTextureID>(tex);
            }
            stbi_image_free(dc.rgba);
        }
    }
}

static inline ImTextureID getOrRequestCover(const std::string& id, const std::string& coverUrl) {
    if (id.empty()) return nullptr;
    {
        std::lock_guard<std::mutex> lk(g_cover_mutex);
        auto it = g_cover_tex.find(id);
        if (it != g_cover_tex.end() && it->second != nullptr) {
            return it->second;
        }
        if (g_cover_inflight.count(id) || g_cover_failed.count(id)) return nullptr;
        if (g_cover_workers.load(std::memory_order_relaxed) >= 2) return nullptr;
        g_cover_inflight.insert(id);
    }
    g_cover_workers.fetch_add(1, std::memory_order_relaxed);
    std::thread([id, coverUrl]() {
        std::string path = getCoverCachePath(id);
        struct stat st{};
        bool haveFile = (stat(path.c_str(), &st) == 0 && st.st_size > 256);
        if (!haveFile && !coverUrl.empty()) {
            haveFile = httpDownloadToFile(coverUrl, path, nullptr);
        }
        bool decoded = false;
        if (haveFile) {
            FILE* f = fopen(path.c_str(), "rb");
            if (f) {
                fseek(f, 0, SEEK_END);
                long sz = ftell(f);
                fseek(f, 0, SEEK_SET);
                if (sz > 128 && sz < 4 * 1024 * 1024) {
                    std::vector<unsigned char> bytes((size_t)sz);
                    if (fread(bytes.data(), 1, (size_t)sz, f) == (size_t)sz) {
                        int w = 0, h = 0, ch = 0;
                        unsigned char* rgba = stbi_load_from_memory(bytes.data(), (int)bytes.size(), &w, &h, &ch, 4);
                        if (rgba && w > 0 && h > 0) {
                            std::lock_guard<std::mutex> lk(g_cover_mutex);
                            g_cover_ready.push_back({ id, rgba, w, h });
                            decoded = true;
                        }
                    }
                }
                fclose(f);
            }
        }
        {
            std::lock_guard<std::mutex> lk(g_cover_mutex);
            g_cover_inflight.erase(id);
            if (!decoded) g_cover_failed.insert(id);
        }
        g_cover_workers.fetch_sub(1, std::memory_order_relaxed);
    }).detach();
    return nullptr;
}

static inline std::string getTokenPath() {
    std::string dir = std::string(RRO_GetDocumentsDir());
    mkdir(dir.c_str(), 0700);
    return dir + "/ym_token.dat";
}

static inline void saveTokenFile(const std::string& tok) {
    std::string p = getTokenPath();
    if (tok.empty()) {
        unlink(p.c_str());
        return;
    }
    FILE* f = fopen(p.c_str(), "w");
    if (!f) return;
    fwrite(tok.data(), 1, tok.size(), f);
    fclose(f);
    chmod(p.c_str(), 0600);
}

static inline std::string loadTokenFile() {
    std::string p = getTokenPath();
    FILE* f = fopen(p.c_str(), "r");
    if (!f) return "";
    char buf[512] = {0};
    size_t n = fread(buf, 1, sizeof(buf) - 1, f);
    fclose(f);
    std::string s(buf, n);
    while (!s.empty() && (s.back() == '\n' || s.back() == '\r' || s.back() == ' ')) s.pop_back();
    return s;
}

static inline std::string extractOAuthToken(const std::string& raw) {
    std::string s = raw;
    while (!s.empty() && (s.front() == ' ' || s.front() == '\n' || s.front() == '\r' || s.front() == '\t')) s.erase(s.begin());
    while (!s.empty() && (s.back()  == ' ' || s.back()  == '\n' || s.back()  == '\r' || s.back()  == '\t')) s.pop_back();
    size_t pos = s.find("access_token=");
    if (pos != std::string::npos) {
        pos += 13;
        size_t end = s.find_first_of("&# \n\r\t", pos);
        s = (end == std::string::npos) ? s.substr(pos) : s.substr(pos, end - pos);
    }
    if (s.size() < 16 || s.size() > 300) return "";
    return s;
}

static inline bool httpRequest(const std::string& urlStr, const std::string& method,
                               const std::string& authToken, const std::string& formBody,
                               int& outCode, std::string& outBody) {
    std::vector<std::pair<std::string, std::string>> hdrs;
    hdrs.push_back({"Accept", "application/json, text/xml, */*"});
    hdrs.push_back({"X-Yandex-Music-Client", "YandexMusicAndroid/24023621"});
    if (!authToken.empty()) hdrs.push_back({"Authorization", "OAuth " + authToken});
    if (method == "POST" && !formBody.empty()) {
        hdrs.push_back({"Content-Type", "application/x-www-form-urlencoded"});
    }
    return RRO_HttpRequest(urlStr, method, hdrs, formBody, outCode, outBody);
}

static inline std::string jsonUnescape(const std::string& in) {
    std::string out;
    out.reserve(in.size());
    for (size_t i = 0; i < in.size(); ++i) {
        if (in[i] == '\\' && i + 1 < in.size()) {
            char nxt = in[++i];
            if (nxt == '"' || nxt == '\\' || nxt == '/') out.push_back(nxt);
            else if (nxt == 'n') out.push_back(' ');
            else if (nxt == 'r' || nxt == 't') out.push_back(' ');
            else if (nxt == 'u' && i + 4 < in.size()) {
                unsigned int cp = 0;
                if (sscanf(in.c_str() + i + 1, "%4x", &cp) == 1) {
                    i += 4;
                    if (cp < 0x80) out.push_back((char)cp);
                    else if (cp < 0x800) {
                        out.push_back((char)(0xC0 | (cp >> 6)));
                        out.push_back((char)(0x80 | (cp & 0x3F)));
                    } else {
                        out.push_back((char)(0xE0 | (cp >> 12)));
                        out.push_back((char)(0x80 | ((cp >> 6) & 0x3F)));
                        out.push_back((char)(0x80 | (cp & 0x3F)));
                    }
                }
            } else out.push_back(nxt);
        } else {
            out.push_back(in[i]);
        }
    }
    return out;
}

static inline std::string findJsonString(const std::string& json, const char* key, size_t start = 0, size_t endPos = std::string::npos) {
    if (endPos == std::string::npos) endPos = json.size();
    std::string pat = std::string("\"") + key + "\"";
    size_t p = json.find(pat, start);
    if (p == std::string::npos || p >= endPos) return "";
    p = json.find(':', p + pat.size());
    if (p == std::string::npos || p >= endPos) return "";
    p++;
    while (p < endPos && (json[p] == ' ' || json[p] == '\t' || json[p] == '\n' || json[p] == '\r')) p++;
    if (p >= endPos) return "";
    if (json[p] == '"') {
        p++;
        std::string raw;
        while (p < endPos) {
            if (json[p] == '\\' && p + 1 < endPos) { raw.push_back(json[p]); raw.push_back(json[p + 1]); p += 2; continue; }
            if (json[p] == '"') break;
            raw.push_back(json[p++]);
        }
        return jsonUnescape(raw);
    }
    size_t e = json.find_first_of(",}] \n\r\t", p);
    if (e == std::string::npos || e > endPos) e = endPos;
    return json.substr(p, e - p);
}

static inline std::string findXmlTag(const std::string& xml, const char* tag) {
    std::string openT = std::string("<") + tag + ">";
    std::string closeT = std::string("</") + tag + ">";
    size_t a = xml.find(openT);
    if (a == std::string::npos) return "";
    a += openT.size();
    size_t b = xml.find(closeT, a);
    if (b == std::string::npos) return "";
    return xml.substr(a, b - a);
}

static inline void releasePlayerInternal() {
    RRO_YmStop();
    g_is_playing = false;
    g_pos_ms = 0;
    g_dur_ms = 0;
    music_mod::g_external_override_active.store(false, std::memory_order_relaxed);
}

static inline void stop() {
    g_play_seq.fetch_add(1);
    std::lock_guard<std::mutex> lk(g_mp_mutex);
    releasePlayerInternal();
}

static inline void setVolume(float vol01) {
    float v = vol01 < 0.0f ? 0.0f : (vol01 > 1.0f ? 1.0f : vol01);
    g_volume.store(v, std::memory_order_relaxed);
    std::lock_guard<std::mutex> lk(g_mp_mutex);
    RRO_YmSetVolume(v);
}

static inline void togglePlayPause() {
    std::lock_guard<std::mutex> lk(g_mp_mutex);
    bool playing = g_is_playing.load();
    RRO_YmPauseOrResume(playing);
    g_is_playing = !playing;
    music_mod::g_external_override_active.store(!playing, std::memory_order_relaxed);
}

static inline void seekTo(int ms) {
    if (ms < 0) ms = 0;
    g_seek_req_ms.store(ms, std::memory_order_relaxed);
    g_pos_ms.store(ms, std::memory_order_relaxed);
}

static inline void fetchLikesAndTracksAsync() {
    if (g_busy.exchange(true)) return;
    std::thread([]() {
        std::string tok, uid;
        {
            std::lock_guard<std::mutex> lk(g_mutex);
            tok = g_token;
            uid = g_uid;
        }
        if (tok.empty()) { g_busy = false; return; }

        int code = 0;
        std::string body;
        setStatus("Проверяю аккаунт Яндекс Музыки...");
        if (!httpRequest(std::string(kApiBase) + "/account/status", "GET", tok, "", code, body) || code != 200) {
            if (code == 401 || code == 403) {
                g_logged_in = false;
                setStatus("Токен недействителен — войдите заново");
            } else {
                setStatus("Ошибка сети (" + std::to_string(code) + ")");
            }
            g_busy = false;
            return;
        }

        uid = findJsonString(body, "uid");
        std::string login = findJsonString(body, "login");
        if (login.empty()) login = findJsonString(body, "displayName");
        bool hasPlus = (body.find("\"hasPlus\":true") != std::string::npos ||
                        body.find("\"hasPlus\": true") != std::string::npos);
        {
            std::lock_guard<std::mutex> lk(g_mutex);
            g_uid = uid;
            g_login_name = login.empty() ? "Yandex" : login;
        }
        g_has_plus = hasPlus;
        g_logged_in = !uid.empty();
        if (uid.empty()) {
            setStatus("Не удалось получить UID аккаунта");
            g_busy = false;
            return;
        }

        setStatus("Загружаю «Мне нравится»...");
        std::string likesBody;
        if (!httpRequest(std::string(kApiBase) + "/users/" + uid + "/likes/tracks", "GET", tok, "", code, likesBody) || code != 200) {
            setStatus("Не удалось загрузить лайки (" + std::to_string(code) + ")");
            g_busy = false;
            return;
        }

        std::vector<std::string> ids;
        size_t pos = 0;
        while (ids.size() < 60) {
            size_t p = likesBody.find("\"id\":", pos);
            if (p == std::string::npos) break;
            std::string tid = findJsonString(likesBody, "id", p, std::min(likesBody.size(), p + 40));
            pos = p + 5;
            if (!tid.empty() && std::all_of(tid.begin(), tid.end(), ::isdigit)) {
                ids.push_back(tid);
            }
        }
        if (ids.empty()) {
            {
                std::lock_guard<std::mutex> lk(g_mutex);
                g_tracks.clear();
            }
            setStatus("Список «Мне нравится» пуст");
            g_busy = false;
            return;
        }

        std::string form = "track-ids=";
        for (size_t i = 0; i < ids.size(); ++i) {
            if (i > 0) form += ",";
            form += ids[i];
        }
        std::string metaBody;
        if (!httpRequest(std::string(kApiBase) + "/tracks", "POST", tok, form, code, metaBody) || code != 200) {
            setStatus("Ошибка загрузки треков (" + std::to_string(code) + ")");
            g_busy = false;
            return;
        }

        std::vector<TrackItem> parsed;
        size_t arrPos = metaBody.find("\"result\"");
        if (arrPos != std::string::npos) arrPos = metaBody.find('[', arrPos);
        if (arrPos != std::string::npos) {
            size_t i = arrPos + 1;
            int depth = 0;
            size_t objStart = 0;
            while (i < metaBody.size() && parsed.size() < 60) {
                char c = metaBody[i];
                if (c == '"') {
                    i++;
                    while (i < metaBody.size()) {
                        if (metaBody[i] == '\\') { i += 2; continue; }
                        if (metaBody[i] == '"') break;
                        i++;
                    }
                } else if (c == '{') {
                    if (depth == 0) objStart = i;
                    depth++;
                } else if (c == '}') {
                    depth--;
                    if (depth == 0 && objStart > 0) {
                        std::string obj = metaBody.substr(objStart, i - objStart + 1);
                        TrackItem it;
                        it.id = findJsonString(obj, "id");
                        it.title = findJsonString(obj, "title");
                        std::string durStr = findJsonString(obj, "durationMs");
                        if (!durStr.empty()) { try { it.durationMs = std::stoi(durStr); } catch (...) {} }
                        std::string cUri = findJsonString(obj, "coverUri");
                        if (cUri.empty()) cUri = findJsonString(obj, "ogImage");
                        if (!cUri.empty()) {
                            size_t ph = cUri.find("%%");
                            if (ph != std::string::npos) cUri.replace(ph, 2, "200x200");
                            if (cUri.rfind("http", 0) != 0) cUri = "https://" + cUri;
                            it.coverUrl = cUri;
                        }
                        it.cached = isTrackCachedOnDisk(it.id);
                        size_t artPos = obj.find("\"artists\"");
                        if (artPos != std::string::npos) {
                            it.artist = findJsonString(obj, "name", artPos, obj.size());
                        }
                        if (!it.id.empty() && !it.title.empty()) {
                            if (it.artist.empty()) it.artist = "Неизвестный исполнитель";
                            parsed.push_back(it);
                        }
                        objStart = 0;
                    }
                } else if (c == ']' && depth == 0) {
                    break;
                }
                i++;
            }
        }
        {
            std::lock_guard<std::mutex> lk(g_mutex);
            g_tracks = parsed;
        }
        setStatus("Загружено треков: " + std::to_string(parsed.size()));
        g_busy = false;
    }).detach();
}

static inline void loginWithToken(const std::string& rawInput) {
    std::string tok = extractOAuthToken(rawInput);
    if (tok.empty()) {
        setStatus("В буфере нет токена OAuth. Нажмите «Открыть вход»");
        ui_sound::err();
        return;
    }
    {
        std::lock_guard<std::mutex> lk(g_mutex);
        g_token = tok;
    }
    saveTokenFile(tok);
    ui_sound::ok();
    fetchLikesAndTracksAsync();
}

static inline void startDeviceLoginAsync() {
    int seq = g_device_seq.fetch_add(1) + 1;
    g_device_polling = true;
    {
        std::lock_guard<std::mutex> lk(g_mutex);
        g_user_code.clear();
        g_verify_url = "https://ya.ru/device";
    }
    setStatus("Получаю код входа от Яндекса...");

    std::thread([seq]() {
        int code = 0;
        std::string body;
        std::string form = std::string("client_id=") + kClientId;
        if (!httpRequest(kDeviceCodeUrl, "POST", "", form, code, body) || code != 200) {
            if (seq == g_device_seq.load()) {
                g_device_polling = false;
                setStatus("Ошибка получения кода (" + std::to_string(code) + ")");
            }
            return;
        }
        if (seq != g_device_seq.load()) return;

        std::string devCode = findJsonString(body, "device_code");
        std::string usrCode = findJsonString(body, "user_code");
        std::string verUrl  = findJsonString(body, "verification_url");
        std::string expStr  = findJsonString(body, "expires_in");
        std::string intStr  = findJsonString(body, "interval");
        int expiresIn = 300;
        int intervalSec = 5;
        try { if (!expStr.empty()) expiresIn = std::stoi(expStr); } catch (...) {}
        try { if (!intStr.empty()) intervalSec = std::stoi(intStr); } catch (...) {}
        if (intervalSec < 3) intervalSec = 3;
        if (verUrl.empty()) verUrl = "https://ya.ru/device";

        if (devCode.empty() || usrCode.empty()) {
            g_device_polling = false;
            setStatus("Пустой ответ от Яндекс OAuth");
            return;
        }

        {
            std::lock_guard<std::mutex> lk(g_mutex);
            g_user_code = usrCode;
            g_verify_url = verUrl;
        }
        g_copy_code_req = true;
        setStatus("Введите код на ya.ru/device — вход произойдёт сам");

        int64_t deadlineMs = nowMs() + (int64_t)expiresIn * 1000LL;
        while (seq == g_device_seq.load() && nowMs() < deadlineMs && !g_logged_in.load()) {
            for (int w = 0; w < intervalSec * 4; ++w) {
                if (seq != g_device_seq.load()) return;
                std::this_thread::sleep_for(std::chrono::milliseconds(250));
            }
            std::string tokForm = std::string("grant_type=device_code&code=") + devCode +
                                  "&client_id=" + kClientId +
                                  "&client_secret=" + kClientSecret;
            int tCode = 0;
            std::string tBody;
            if (!httpRequest(kTokenUrl, "POST", "", tokForm, tCode, tBody)) continue;
            if (seq != g_device_seq.load()) return;

            if (tCode == 200) {
                std::string accessTok = findJsonString(tBody, "access_token");
                if (!accessTok.empty()) {
                    {
                        std::lock_guard<std::mutex> lk(g_mutex);
                        g_token = accessTok;
                        g_user_code.clear();
                    }
                    g_device_polling = false;
                    saveTokenFile(accessTok);
                    ui_sound::ok();
                    fetchLikesAndTracksAsync();
                    return;
                }
            }
            std::string err = findJsonString(tBody, "error");
            if (err == "authorization_pending") {
                continue;
            } else if (err == "slow_down") {
                intervalSec += 2;
            } else if (err == "expired_token" || err == "access_denied" || err == "invalid_grant") {
                g_device_polling = false;
                {
                    std::lock_guard<std::mutex> lk(g_mutex);
                    g_user_code.clear();
                }
                setStatus("Код истёк или доступ отклонён — попробуйте снова");
                return;
            }
        }
        if (seq == g_device_seq.load()) {
            g_device_polling = false;
            setStatus("Время ожидания кода истекло");
        }
    }).detach();
}

static inline void logout() {
    g_device_seq.fetch_add(1);
    g_device_polling = false;
    stop();
    {
        std::lock_guard<std::mutex> lk(g_mutex);
        g_token.clear();
        g_uid.clear();
        g_login_name.clear();
        g_user_code.clear();
        g_tracks.clear();
    }
    g_logged_in = false;
    g_has_plus = false;
    g_cur_idx = -1;
    saveTokenFile("");
    setStatus("Вышли из аккаунта Яндекс Музыки");
    ui_sound::close();
}

static inline bool resolveStreamUrl(const std::string& trackId, const std::string& tok,
                                    std::string& outUrl, std::string& outErr) {
    int code = 0;
    std::string infoBody;
    if (!httpRequest(std::string(kApiBase) + "/tracks/" + trackId + "/download-info", "GET", tok, "", code, infoBody) || code != 200) {
        outErr = "Ошибка потока (" + std::to_string(code) + ")";
        return false;
    }
    std::string bestUrl;
    int bestBr = -1;
    size_t pos = 0;
    while (true) {
        size_t u = infoBody.find("\"downloadInfoUrl\"", pos);
        if (u == std::string::npos) break;
        size_t objStart = infoBody.rfind('{', u);
        size_t objEnd   = infoBody.find('}', u);
        if (objStart == std::string::npos || objEnd == std::string::npos) break;
        std::string obj = infoBody.substr(objStart, objEnd - objStart + 1);
        std::string codec = findJsonString(obj, "codec");
        std::string brStr = findJsonString(obj, "bitrateInKbps");
        int br = 0;
        try { br = std::stoi(brStr); } catch (...) {}
        if (codec == "mp3" && br > bestBr) {
            bestBr = br;
            bestUrl = findJsonString(obj, "downloadInfoUrl");
        }
        pos = objEnd + 1;
    }
    if (bestUrl.empty()) bestUrl = findJsonString(infoBody, "downloadInfoUrl");
    if (bestUrl.empty()) {
        outErr = "Трек недоступен (нужен Яндекс Плюс?)";
        return false;
    }
    std::string xml;
    if (!httpRequest(bestUrl, "GET", "", "", code, xml) || code != 200) {
        outErr = "Ошибка XML CDN (" + std::to_string(code) + ")";
        return false;
    }
    std::string host = findXmlTag(xml, "host");
    std::string path = findXmlTag(xml, "path");
    std::string ts   = findXmlTag(xml, "ts");
    std::string s    = findXmlTag(xml, "s");
    if (host.empty() || path.empty() || ts.empty() || s.empty()) {
        outErr = "Не удалось получить ссылку на MP3";
        return false;
    }
    std::string signSrc = std::string(kSignSalt) + (path[0] == '/' ? path.substr(1) : path) + s;
    std::string sign = md5Hex(signSrc);
    outUrl = "https://" + host + "/get-mp3/" + sign + "/" + ts + path;
    return true;
}

static inline void markTrackCached(const std::string& trackId) {
    std::lock_guard<std::mutex> lk(g_mutex);
    for (auto& tr : g_tracks) {
        if (tr.id == trackId) { tr.cached = true; break; }
    }
}

static inline void prefetchNextTrackAsync(int curIdx) {
    if (g_prefetch_busy.exchange(true)) return;
    TrackItem nextTr;
    std::string tok;
    {
        std::lock_guard<std::mutex> lk(g_mutex);
        int cnt = (int)g_tracks.size();
        if (cnt <= 1 || curIdx < 0) { g_prefetch_busy = false; return; }
        int nxt = (curIdx + 1) % cnt;
        if (g_tracks[nxt].cached || isTrackCachedOnDisk(g_tracks[nxt].id)) {
            g_tracks[nxt].cached = true;
            g_prefetch_busy = false;
            return;
        }
        nextTr = g_tracks[nxt];
        tok = g_token;
    }
    std::thread([nextTr, tok]() {
        std::string url, err;
        if (resolveStreamUrl(nextTr.id, tok, url, err)) {
            std::string p = getTrackCachePath(nextTr.id);
            if (httpDownloadToFile(url, p, nullptr)) {
                markTrackCached(nextTr.id);
            }
        }
        g_prefetch_busy = false;
    }).detach();
}

static inline void playTrackAt(int idx) {
    TrackItem track;
    std::string tok;
    {
        std::lock_guard<std::mutex> lk(g_mutex);
        if (idx < 0 || idx >= (int)g_tracks.size()) return;
        track = g_tracks[idx];
        tok = g_token;
    }
    int seq = g_play_seq.fetch_add(1) + 1;
    g_cur_idx = idx;
    g_is_loading_track = true;
    g_is_playing = false;
    g_dl_progress.store(-1, std::memory_order_relaxed);
    music_mod::g_external_override_active.store(true, std::memory_order_relaxed);
    g_pos_ms = 0;
    g_dur_ms = track.durationMs;

    std::string cachePath = getTrackCachePath(track.id);
    bool haveCache = isTrackCachedOnDisk(track.id);
    setStatus(haveCache ? ("Из кэша: " + track.title) : ("Запуск: " + track.title));

    std::thread([track, tok, seq, idx, cachePath, haveCache]() {
        std::string playSource;
        std::string streamUrl;
        if (haveCache) {
            playSource = cachePath;
            markTrackCached(track.id);
        } else {
            std::string err;
            if (!resolveStreamUrl(track.id, tok, streamUrl, err)) {
                if (seq == g_play_seq.load()) {
                    g_is_loading_track = false;
                    music_mod::g_external_override_active.store(false, std::memory_order_relaxed);
                    setStatus(err);
                }
                return;
            }
            if (seq != g_play_seq.load()) return;

            if (!httpDownloadToFile(streamUrl, cachePath, &g_dl_progress)) {
                if (seq == g_play_seq.load()) {
                    g_is_loading_track = false;
                    music_mod::g_external_override_active.store(false, std::memory_order_relaxed);
                    setStatus("Ошибка буферизации трека");
                }
                return;
            }
            markTrackCached(track.id);
            if (seq != g_play_seq.load()) return;
            playSource = cachePath;
        }

        {
            std::lock_guard<std::mutex> lk(g_mp_mutex);
            if (seq != g_play_seq.load()) return;
            releasePlayerInternal();
            if (RRO_YmPlayFile(playSource, g_volume.load())) {
                int d = RRO_YmGetDurationMs();
                if (d > 0) g_dur_ms = d;
                g_is_playing = true;
                music_mod::g_external_override_active.store(true, std::memory_order_relaxed);
                setStatus(track.artist + " — " + track.title);
                prefetchNextTrackAsync(idx);
            } else {
                music_mod::g_external_override_active.store(false, std::memory_order_relaxed);
                setStatus("Не удалось запустить поток");
            }
        }
        g_is_loading_track = false;
    }).detach();
}

static inline void playNext(bool fromAutoEnd = false) {
    int count = 0;
    {
        std::lock_guard<std::mutex> lk(g_mutex);
        count = (int)g_tracks.size();
    }
    if (count <= 0) return;
    int cur = g_cur_idx.load();
    int nxt = 0;
    if (fromAutoEnd && g_repeat_mode == 1 && cur >= 0 && cur < count) {
        seekTo(0);
        {
            std::lock_guard<std::mutex> lk(g_mp_mutex);
            RRO_YmSeekMs(0);
            RRO_YmPauseOrResume(false);
        }
        g_is_playing = true;
        return;
    } else if (g_shuffle && count > 1) {
        uint32_t seed = (uint32_t)(nowMs() ^ (cur * 2654435761u));
        nxt = (int)(seed % (uint32_t)(count - 1));
        if (nxt >= cur) nxt++;
    } else {
        nxt = (cur + 1) % count;
    }
    g_scroll_to_cur = true;
    playTrackAt(nxt);
}

static inline void playPrev() {
    int count = 0;
    {
        std::lock_guard<std::mutex> lk(g_mutex);
        count = (int)g_tracks.size();
    }
    if (count <= 0) return;

    if (g_pos_ms.load() > 3000) {
        seekTo(0);
        return;
    }
    int cur = g_cur_idx.load();
    int prv = (cur - 1 + count) % count;
    g_scroll_to_cur = true;
    playTrackAt(prv);
}

static inline void tick() {
    if (!g_token_loaded.exchange(true)) {
        std::string saved = loadTokenFile();
        if (!saved.empty()) {
            {
                std::lock_guard<std::mutex> lk(g_mutex);
                g_token = saved;
            }
            fetchLikesAndTracksAsync();
        }
    }

    int64_t tNow = nowMs();
    int seekMs = g_seek_req_ms.exchange(-1);
    if (seekMs >= 0 || (g_is_playing.load() && tNow - g_last_poll_ms >= 350)) {
        g_last_poll_ms = tNow;
        bool shouldAdvance = false;
        {
            std::lock_guard<std::mutex> lk(g_mp_mutex);
            if (seekMs >= 0) RRO_YmSeekMs(seekMs);
            int pos = RRO_YmGetPositionMs();
            int dur = RRO_YmGetDurationMs();
            if (dur > 0) g_dur_ms = dur;
            if (pos >= 0) g_pos_ms = pos;
            if (RRO_YmDidFinish()) shouldAdvance = true;
        }
        if (shouldAdvance) playNext(true);
    }
}

static inline void fmtTime(int ms, char* out, size_t sz) {
    if (ms < 0) ms = 0;
    int sec = ms / 1000;
    snprintf(out, sz, "%d:%02d", sec / 60, sec % 60);
}

static inline void renderWindow(ImDrawList* dl, float sw, float sh, float sc,
                                bool press, bool tap, bool down, float mx, float my,
                                const ThemeColors& theme) {
    if (!g_open.load()) return;
    tick();
    flushCoverUploads();

    auto inside = [](float px, float py, float x0, float y0, float x1, float y1) {
        return px >= x0 && px <= x1 && py >= y0 && py <= y1;
    };

    ImU32 pvAcc  = podval_ui::activeAccentCol(theme, 1.0f);
    ImU32 pvKnob = podval_ui::accentKnobCol(theme, 1.0f);

    dl->AddRectFilled(ImVec2(0, 0), ImVec2(sw, sh), IM_COL32(0, 0, 0, 120));

    float dw = fminf(640.f * sc, sw - 16.f * sc);
    float dh = fminf(490.f * sc, sh - 16.f * sc);
    float dx = (sw - dw) * 0.5f;
    float dy = (sh - dh) * 0.5f;
    float pad = 18.f * sc;

    podval_ui::drawSurface(dl, dx, dy, dw, dh, 22.f * sc, 1.0f, sc, false, false);
    dl->AddRectFilled(ImVec2(dx + (dw - 40.f * sc) * 0.5f, dy + 8.f * sc),
                      ImVec2(dx + (dw + 40.f * sc) * 0.5f, dy + 11.5f * sc), IM_COL32(255, 255, 255, 68), 2.f * sc);

    float hdr_h = 62.f * sc;
    std::string loginName, statusMsg;
    std::vector<TrackItem> tracksCopy;
    {
        std::lock_guard<std::mutex> lk(g_mutex);
        loginName = g_login_name;
        statusMsg = g_status_msg;
        tracksCopy = g_tracks;
    }
    bool loggedIn = g_logged_in.load();
    bool hasPlus  = g_has_plus.load();
    bool busy     = g_busy.load();

    if (watermark::espFont) {
        podval_ui::drawTextEx(dl, watermark::espFont, 20.5f * sc, ImVec2(dx + pad, dy + 16.f * sc), podval_ui::kWhite, "Яндекс Музыка", true);
        std::string sub = loggedIn
            ? (loginName + (hasPlus ? " • Plus" : " • без Plus") + " • " + std::to_string(tracksCopy.size()) + " тр.")
            : "Встроенный плеер";
        dl->AddText(watermark::espFont, 12.8f * sc, ImVec2(dx + pad, dy + 39.f * sc), podval_ui::kGrey, sub.c_str());
    }

    float cls_sz = 32.f * sc;
    float cls_x = dx + dw - pad - cls_sz;
    float cls_y = dy + 16.f * sc;
    bool hov_cls = inside(mx, my, cls_x, cls_y, cls_x + cls_sz, cls_y + cls_sz);
    podval_ui::drawCloseBtn(dl, cls_x, cls_y, cls_sz, hov_cls, 1.0f, sc);

    bool hov_ref = false, hov_out = false;
    if (loggedIn) {
        float bw = 78.f * sc, bh = 30.f * sc;
        float bx_out = cls_x - 8.f * sc - bw;
        float bx_ref = bx_out - 6.f * sc - 92.f * sc;
        float by = dy + 17.f * sc;
        hov_out = inside(mx, my, bx_out, by, bx_out + bw, by + bh);
        hov_ref = inside(mx, my, bx_ref, by, bx_ref + 92.f * sc, by + bh);
        podval_ui::drawButton(dl, watermark::espFont, bx_ref, by, 92.f * sc, bh, 8.f * sc, busy ? "..." : "Обновить", 12.8f * sc, false, hov_ref, 1.0f, pvAcc, pvKnob);
        podval_ui::drawButton(dl, watermark::espFont, bx_out, by, bw, bh, 8.f * sc, "Выйти", 12.8f * sc, false, hov_out, 1.0f, pvAcc, pvKnob);
    }

    dl->AddLine(ImVec2(dx + pad, dy + hdr_h), ImVec2(dx + dw - pad, dy + hdr_h), IM_COL32(255, 255, 255, 22), 1.f);

    if (!loggedIn) {
        std::string usrCode, verUrl;
        {
            std::lock_guard<std::mutex> lk(g_mutex);
            usrCode = g_user_code;
            verUrl  = g_verify_url;
        }
        if (g_copy_code_req.exchange(false) && !usrCode.empty()) {
            copyToClipboard(usrCode, "Код Яндекс Музыки");
        }
        bool polling = g_device_polling.load();

        float cy = dy + hdr_h + 24.f * sc;
        if (watermark::espFont) {
            podval_ui::drawTextCentered(dl, watermark::espFont, 16.5f * sc, ImVec2(dx + dw * 0.5f, cy), podval_ui::kWhite, "Автоматический вход", true);
            podval_ui::drawTextCentered(dl, watermark::espFont, 12.f * sc, ImVec2(dx + dw * 0.5f, cy + 25.f * sc), podval_ui::kGrey,
                                        statusMsg.c_str(), false);
        }

        float bw = dw - pad * 2.f - 48.f * sc;
        float bx = dx + (dw - bw) * 0.5f;

        if (!usrCode.empty()) {

            float cb_y = cy + 46.f * sc;
            float cb_h = 54.f * sc;
            dl->AddRectFilled(ImVec2(bx, cb_y), ImVec2(bx + bw, cb_y + cb_h), IM_COL32(255, 255, 255, 14), 12.f * sc);
            dl->AddRect(ImVec2(bx, cb_y), ImVec2(bx + bw, cb_y + cb_h), pvAcc, 12.f * sc, 0, 1.4f);
            if (watermark::espFont) {
                podval_ui::drawTextCentered(dl, watermark::espFont, 26.f * sc, ImVec2(dx + dw * 0.5f, cb_y + cb_h * 0.5f), podval_ui::kWhite, usrCode.c_str(), true);
            }
            float b1_y = cb_y + cb_h + 14.f * sc;
            float b2_y = b1_y + 50.f * sc;
            bool hov_open  = inside(mx, my, bx, b1_y, bx + bw, b1_y + 42.f * sc);
            bool hov_again = inside(mx, my, bx, b2_y, bx + bw, b2_y + 38.f * sc);
            podval_ui::drawButton(dl, watermark::espFont, bx, b1_y, bw, 42.f * sc, 10.f * sc, "Скопировать код и открыть ya.ru/device", 13.f * sc, true, hov_open, 1.0f, pvAcc, pvKnob);
            podval_ui::drawButton(dl, watermark::espFont, bx, b2_y, bw, 38.f * sc, 10.f * sc, "Получить новый код", 13.f * sc, false, hov_again, 1.0f, pvAcc, pvKnob);

            if (watermark::espFont) {
                podval_ui::drawTextCentered(dl, watermark::espFont, 11.f * sc, ImVec2(dx + dw * 0.5f, dy + dh - 24.f * sc), podval_ui::kGrey,
                                            polling ? "Ожидаю подтверждения в браузере..." : "Готово", false);
            }

            if (tap) {
                if (hov_cls || !inside(mx, my, dx, dy, dx + dw, dy + dh)) {
                    ui_sound::close();
                    g_open = false;
                } else if (hov_open) {
                    ui_sound::click();
                    copyToClipboard(usrCode, "Код Яндекс Музыки");
                    openBrowserUrl(verUrl);
                } else if (hov_again) {
                    ui_sound::click();
                    startDeviceLoginAsync();
                }
            }
        } else {
            if (watermark::espFont) {
                podval_ui::drawTextCentered(dl, watermark::espFont, 12.2f * sc, ImVec2(dx + dw * 0.5f, cy + 56.f * sc), podval_ui::kText,
                                            "1. Нажмите «Войти по коду» — появится короткий код", false);
                podval_ui::drawTextCentered(dl, watermark::espFont, 12.2f * sc, ImVec2(dx + dw * 0.5f, cy + 76.f * sc), podval_ui::kText,
                                            "2. Введите его на ya.ru/device и подтвердите", false);
                podval_ui::drawTextCentered(dl, watermark::espFont, 12.2f * sc, ImVec2(dx + dw * 0.5f, cy + 96.f * sc), podval_ui::kText,
                                            "3. Вернитесь в игру — вход выполнится автоматически", false);
            }
            float b1_y = cy + 128.f * sc;
            float b2_y = b1_y + 52.f * sc;
            bool hov_code  = inside(mx, my, bx, b1_y, bx + bw, b1_y + 42.f * sc);
            bool hov_paste = inside(mx, my, bx, b2_y, bx + bw, b2_y + 38.f * sc);
            podval_ui::drawButton(dl, watermark::espFont, bx, b1_y, bw, 42.f * sc, 10.f * sc, polling ? "Получаю код..." : "Войти по коду (авто)", 14.5f * sc, true, hov_code, 1.0f, pvAcc, pvKnob);
            podval_ui::drawButton(dl, watermark::espFont, bx, b2_y, bw, 38.f * sc, 10.f * sc, "Вставить токен вручную", 13.f * sc, false, hov_paste, 1.0f, pvAcc, pvKnob);

            if (watermark::espFont) {
                podval_ui::drawTextCentered(dl, watermark::espFont, 10.8f * sc, ImVec2(dx + dw * 0.5f, dy + dh - 24.f * sc), podval_ui::kGrey,
                                            "Токен хранится только локально на устройстве (chmod 600)", false);
            }

            if (tap) {
                if (hov_cls || !inside(mx, my, dx, dy, dx + dw, dy + dh)) {
                    ui_sound::close();
                    g_open = false;
                } else if (hov_code && !polling) {
                    ui_sound::click();
                    startDeviceLoginAsync();
                } else if (hov_paste) {
                    std::string clip = getClipboardText();
                    loginWithToken(clip);
                }
            }
        }
        return;
    }

    float np_y = dy + hdr_h + 10.f * sc;
    float np_h = 104.f * sc;
    float cw = dw - pad * 2.f;
    float cx = dx + pad;

    int curIdx = g_cur_idx.load();
    int posMs  = g_pos_ms.load();
    int durMs  = g_dur_ms.load();
    bool isPlaying = g_is_playing.load();
    bool isLoading = g_is_loading_track.load();
    std::string curTitle = (curIdx >= 0 && curIdx < (int)tracksCopy.size()) ? tracksCopy[curIdx].title : "Выберите трек ниже";
    std::string curArtist = (curIdx >= 0 && curIdx < (int)tracksCopy.size()) ? tracksCopy[curIdx].artist : statusMsg;

    dl->AddRectFilled(ImVec2(cx, np_y), ImVec2(cx + cw, np_y + np_h), IM_COL32(255, 255, 255, 11), 13.f * sc);
    dl->AddRect(ImVec2(cx, np_y), ImVec2(cx + cw, np_y + np_h), IM_COL32(255, 255, 255, 26), 13.f * sc, 0, 1.f);

    float tb_sz = 36.f * sc;
    float tb_w_sm = 34.f * sc;
    float tb_y = np_y + 12.f * sc;
    float tb_gap = 6.f * sc;
    float tb_rep_x  = cx + cw - 12.f * sc - tb_w_sm;
    float tb_next_x = tb_rep_x - tb_gap - tb_sz;
    float tb_play_x = tb_next_x - tb_gap - (tb_sz + 4.f * sc);
    float tb_prev_x = tb_play_x - tb_gap - tb_sz;
    float tb_shf_x  = tb_prev_x - tb_gap - tb_w_sm;

    float cov_sz = 46.f * sc;
    float cov_x = cx + 10.f * sc;
    float cov_y = np_y + 9.f * sc;
    dl->AddRectFilled(ImVec2(cov_x, cov_y), ImVec2(cov_x + cov_sz, cov_y + cov_sz), IM_COL32(255, 255, 255, 16), 8.f * sc);
    if (curIdx >= 0 && curIdx < (int)tracksCopy.size()) {
        ImTextureID covTex = getOrRequestCover(tracksCopy[curIdx].id, tracksCopy[curIdx].coverUrl);
        if (covTex) {
            dl->AddImageRounded(covTex, ImVec2(cov_x, cov_y), ImVec2(cov_x + cov_sz, cov_y + cov_sz),
                                ImVec2(0, 0), ImVec2(1, 1), IM_COL32(255, 255, 255, 255), 8.f * sc);
        }
    }
    dl->AddRect(ImVec2(cov_x, cov_y), ImVec2(cov_x + cov_sz, cov_y + cov_sz), IM_COL32(255, 255, 255, 32), 8.f * sc, 0, 1.f);

    int dlPct = g_dl_progress.load(std::memory_order_relaxed);
    if (watermark::espFont) {
        float tx_l = cov_x + cov_sz + 10.f * sc;
        dl->PushClipRect(ImVec2(tx_l, np_y), ImVec2(tb_shf_x - 8.f * sc, np_y + 62.f * sc), true);
        podval_ui::drawTextEx(dl, watermark::espFont, 15.8f * sc, ImVec2(tx_l, np_y + 10.f * sc), podval_ui::kWhite, curTitle.c_str(), true);
        std::string subLine = curArtist;
        if (isLoading) {
            if (dlPct >= 0) subLine = "Сохраняю в кэш... " + std::to_string(dlPct) + "%";
            else subLine = "Загрузка...";
        }
        dl->AddText(watermark::espFont, 12.6f * sc, ImVec2(tx_l, np_y + 32.f * sc), isLoading ? podval_ui::kText : podval_ui::kGrey,
                    subLine.c_str());
        dl->PopClipRect();
    }

    bool hov_shf  = inside(mx, my, tb_shf_x,  tb_y, tb_shf_x + tb_w_sm, tb_y + tb_sz);
    bool hov_prev = inside(mx, my, tb_prev_x, tb_y, tb_prev_x + tb_sz,  tb_y + tb_sz);
    bool hov_play = inside(mx, my, tb_play_x, tb_y, tb_play_x + tb_sz + 4.f * sc, tb_y + tb_sz);
    bool hov_next = inside(mx, my, tb_next_x, tb_y, tb_next_x + tb_sz,  tb_y + tb_sz);
    bool hov_rep  = inside(mx, my, tb_rep_x,  tb_y, tb_rep_x + tb_w_sm, tb_y + tb_sz);

    podval_ui::drawButton(dl, watermark::espFont, tb_shf_x,  tb_y, tb_w_sm, tb_sz, 9.f * sc, "RND", 10.5f * sc, g_shuffle, hov_shf, 1.0f, pvAcc, pvKnob);
    podval_ui::drawButton(dl, watermark::espFont, tb_prev_x, tb_y, tb_sz,   tb_sz, 9.f * sc, "<<",  13.f * sc,  false,     hov_prev, 1.0f, pvAcc, pvKnob);
    podval_ui::drawButton(dl, watermark::espFont, tb_play_x, tb_y, tb_sz + 4.f * sc, tb_sz, 9.f * sc, isPlaying ? "||" : ">", 14.5f * sc, true, hov_play, 1.0f, pvAcc, pvKnob);
    podval_ui::drawButton(dl, watermark::espFont, tb_next_x, tb_y, tb_sz,   tb_sz, 9.f * sc, ">>",  13.f * sc,  false,     hov_next, 1.0f, pvAcc, pvKnob);
    podval_ui::drawButton(dl, watermark::espFont, tb_rep_x,  tb_y, tb_w_sm, tb_sz, 9.f * sc, g_repeat_mode == 1 ? "1x" : "ALL", 10.5f * sc, g_repeat_mode == 1, hov_rep, 1.0f, pvAcc, pvKnob);

    static bool s_press_started_inside = false;
    static bool s_seek_drag = false;
    static float s_seek_frac = 0.f;
    static bool s_vol_drag = false;
    static bool s_list_dragging = false;
    static bool s_sb_dragging = false;
    static float s_list_last_y = 0.f;
    static float s_list_drag_dist = 0.f;

    bool wasAnyDrag = (s_seek_drag || s_vol_drag || s_list_dragging || s_sb_dragging);
    if (press) {
        s_press_started_inside = inside(mx, my, dx, dy, dx + dw, dy + dh);
    }

    float pb_x = cx + 14.f * sc;
    float pb_w = cw - 158.f * sc;
    float pb_y = np_y + 66.f * sc;
    float pb_h = 6.f * sc;

    if (press && durMs > 0 && inside(mx, my, pb_x - 8.f * sc, pb_y - 14.f * sc, pb_x + pb_w + 8.f * sc, pb_y + pb_h + 16.f * sc)) {
        s_seek_drag = true;
        s_seek_frac = fminf(1.f, fmaxf(0.f, (mx - pb_x) / pb_w));
        ui_sound::resetSliderTrack();
    }
    if (s_seek_drag && down && pb_w > 1.f) {
        float nf = fminf(1.f, fmaxf(0.f, (mx - pb_x) / pb_w));
        if (fabsf(nf - s_seek_frac) > 0.008f) {
            s_seek_frac = nf;
            ui_sound::sliderTick(nf);
        }
    }
    if (s_seek_drag && !down) {
        s_seek_drag = false;
        if (durMs > 0) seekTo((int)(s_seek_frac * (float)durMs));
    }

    float frac = s_seek_drag ? s_seek_frac : ((durMs > 0) ? fminf(1.f, fmaxf(0.f, (float)posMs / (float)durMs)) : 0.f);
    int dispPosMs = s_seek_drag ? (int)(s_seek_frac * (float)durMs) : posMs;

    dl->AddRectFilled(ImVec2(pb_x, pb_y), ImVec2(pb_x + pb_w, pb_y + pb_h), IM_COL32(255, 255, 255, 32), 3.f * sc);
    dl->AddRectFilled(ImVec2(pb_x, pb_y), ImVec2(pb_x + pb_w * frac, pb_y + pb_h), pvAcc, 3.f * sc);
    dl->AddCircleFilled(ImVec2(pb_x + pb_w * frac, pb_y + pb_h * 0.5f), (s_seek_drag ? 8.0f : 6.0f) * sc, podval_ui::kWhite, 16);
    if (watermark::espFont) {
        char t1[16], t2[16];
        fmtTime(dispPosMs, t1, sizeof(t1));
        fmtTime(durMs, t2, sizeof(t2));
        dl->AddText(watermark::espFont, 11.8f * sc, ImVec2(pb_x, pb_y + 10.f * sc), s_seek_drag ? podval_ui::kWhite : podval_ui::kGrey, t1);
        ImVec2 tsz2 = watermark::espFont->CalcTextSizeA(11.8f * sc, FLT_MAX, 0.f, t2);
        dl->AddText(watermark::espFont, 11.8f * sc, ImVec2(pb_x + pb_w - tsz2.x, pb_y + 10.f * sc), podval_ui::kGrey, t2);
    }

    float vx = pb_x + pb_w + 22.f * sc;
    float vw = (cx + cw - 14.f * sc) - vx;
    float vol = g_volume.load();
    dl->AddRectFilled(ImVec2(vx, pb_y), ImVec2(vx + vw, pb_y + pb_h), IM_COL32(255, 255, 255, 32), 3.f * sc);
    dl->AddRectFilled(ImVec2(vx, pb_y), ImVec2(vx + vw * vol, pb_y + pb_h), podval_ui::kWhite, 3.f * sc);
    dl->AddCircleFilled(ImVec2(vx + vw * vol, pb_y + pb_h * 0.5f), (s_vol_drag ? 7.5f : 5.8f) * sc, podval_ui::kWhite, 16);
    if (watermark::espFont) {
        char vbuf[16];
        snprintf(vbuf, sizeof(vbuf), "Звук %d%%", (int)roundf(vol * 100.f));
        dl->AddText(watermark::espFont, 11.2f * sc, ImVec2(vx, pb_y + 10.f * sc), podval_ui::kGrey, vbuf);
    }
    if (press && !s_seek_drag && inside(mx, my, vx - 8.f * sc, pb_y - 14.f * sc, vx + vw + 8.f * sc, pb_y + pb_h + 16.f * sc)) {
        s_vol_drag = true;
        ui_sound::resetSliderTrack();
    }
    if (!down) s_vol_drag = false;
    if (s_vol_drag && down && vw > 1.f) {
        float nv = (mx - vx) / vw;
        if (nv < 0.f) nv = 0.f;
        if (nv > 1.f) nv = 1.f;
        if (fabsf(nv - vol) > 0.01f) {
            setVolume(nv);
            ui_sound::sliderTick(nv);
        }
    }

    float list_y = np_y + np_h + 10.f * sc;
    float list_h = (dy + dh - pad) - list_y;
    float row_h  = 62.f * sc;
    float total_h = (float)tracksCopy.size() * row_h;
    g_list_scroll_max = fmaxf(0.f, total_h - list_h);

    if (g_scroll_to_cur && curIdx >= 0 && curIdx < (int)tracksCopy.size()) {
        g_scroll_to_cur = false;
        float targetY = curIdx * row_h;
        if (targetY < g_list_scroll) g_list_scroll = targetY;
        else if (targetY + row_h > g_list_scroll + list_h) g_list_scroll = targetY + row_h - list_h;
        g_list_scroll_vel = 0.f;
    }

    float sb_w = 10.f * sc;
    float sb_x = cx + cw - sb_w;
    bool hasSb = (g_list_scroll_max > 2.f);
    float list_w = hasSb ? (cw - 14.f * sc) : cw;

    bool inList = inside(mx, my, cx, list_y, cx + list_w, list_y + list_h);
    bool inSb   = hasSb && inside(mx, my, sb_x - 8.f * sc, list_y, cx + cw + 4.f * sc, list_y + list_h);

    if (press && inSb && !s_seek_drag && !s_vol_drag) {
        s_sb_dragging = true;
        g_list_scroll_vel = 0.f;
    } else if (press && inList && !s_seek_drag && !s_vol_drag) {
        s_list_dragging = true;
        s_list_last_y = my;
        s_list_drag_dist = 0.f;
        g_list_scroll_vel = 0.f;
    }
    if (s_sb_dragging && down && list_h > 1.f) {
        float sf = (my - list_y) / list_h;
        if (sf < 0.f) sf = 0.f;
        if (sf > 1.f) sf = 1.f;
        g_list_scroll = sf * g_list_scroll_max;
    } else if (s_list_dragging && down) {
        float ddy = my - s_list_last_y;
        s_list_last_y = my;
        s_list_drag_dist += fabsf(ddy);
        g_list_scroll -= ddy;
        g_list_scroll_vel = -ddy * 0.85f;
    } else if (!down) {
        s_list_dragging = false;
        s_sb_dragging = false;
        if (fabsf(g_list_scroll_vel) > 0.25f) {
            g_list_scroll += g_list_scroll_vel;
            g_list_scroll_vel *= 0.90f;
        } else {
            g_list_scroll_vel = 0.f;
        }
    }
    if (g_list_scroll < 0.f) { g_list_scroll = 0.f; g_list_scroll_vel = 0.f; }
    if (g_list_scroll > g_list_scroll_max) { g_list_scroll = g_list_scroll_max; g_list_scroll_vel = 0.f; }

    int tappedTrack = -1;
    dl->PushClipRect(ImVec2(cx, list_y), ImVec2(cx + list_w, list_y + list_h), true);
    if (tracksCopy.empty() && watermark::espFont) {
        podval_ui::drawTextCentered(dl, watermark::espFont, 14.f * sc, ImVec2(cx + list_w * 0.5f, list_y + list_h * 0.45f),
                                    podval_ui::kGrey, busy ? "Загрузка треков..." : statusMsg.c_str(), false);
    }
    for (int i = 0; i < (int)tracksCopy.size(); ++i) {
        float ry = list_y + i * row_h - g_list_scroll;
        if (ry + row_h < list_y || ry > list_y + list_h) continue;
        bool active = (i == curIdx);
        bool hov = inList && !s_list_dragging && inside(mx, my, cx, ry, cx + list_w, ry + row_h);
        if (active) {
            dl->AddRectFilled(ImVec2(cx, ry + 2.f * sc), ImVec2(cx + list_w, ry + row_h - 2.f * sc), IM_COL32(255, 255, 255, 18), 9.f * sc);
            dl->AddRectFilled(ImVec2(cx + 3.f * sc, ry + 11.f * sc), ImVec2(cx + 6.f * sc, ry + row_h - 11.f * sc), pvAcc, 2.f * sc);
        } else if (hov) {
            dl->AddRectFilled(ImVec2(cx, ry + 2.f * sc), ImVec2(cx + list_w, ry + row_h - 2.f * sc), IM_COL32(255, 255, 255, 10), 9.f * sc);
        }

        float th_sz = 44.f * sc;
        float th_x = cx + (active ? 12.f : 10.f) * sc;
        float th_y = ry + (row_h - th_sz) * 0.5f;
        dl->AddRectFilled(ImVec2(th_x, th_y), ImVec2(th_x + th_sz, th_y + th_sz), IM_COL32(255, 255, 255, 14), 9.f * sc);
        ImTextureID rowCov = getOrRequestCover(tracksCopy[i].id, tracksCopy[i].coverUrl);
        if (rowCov) {
            dl->AddImageRounded(rowCov, ImVec2(th_x, th_y), ImVec2(th_x + th_sz, th_y + th_sz),
                                ImVec2(0, 0), ImVec2(1, 1), IM_COL32(255, 255, 255, 255), 9.f * sc);
        }
        dl->AddRect(ImVec2(th_x, th_y), ImVec2(th_x + th_sz, th_y + th_sz), IM_COL32(255, 255, 255, 26), 9.f * sc, 0, 1.f);

        if (watermark::espFont) {
            char durBuf[32];
            char tmBuf[16];
            fmtTime(tracksCopy[i].durationMs, tmBuf, sizeof(tmBuf));
            if (tracksCopy[i].cached) snprintf(durBuf, sizeof(durBuf), "кэш • %s", tmBuf);
            else snprintf(durBuf, sizeof(durBuf), "%s", tmBuf);
            ImVec2 dsz = watermark::espFont->CalcTextSizeA(12.5f * sc, FLT_MAX, 0.f, durBuf);
            dl->AddText(watermark::espFont, 12.5f * sc, ImVec2(cx + list_w - 12.f * sc - dsz.x, ry + 22.f * sc),
                        tracksCopy[i].cached ? podval_ui::kText : podval_ui::kGrey, durBuf);
            float txt_x = th_x + th_sz + 12.f * sc;
            dl->PushClipRect(ImVec2(txt_x, ry), ImVec2(cx + list_w - 20.f * sc - dsz.x, ry + row_h), true);
            podval_ui::drawTextEx(dl, watermark::espFont, 16.5f * sc, ImVec2(txt_x, ry + 10.f * sc),
                                  active ? podval_ui::kWhite : podval_ui::kText, tracksCopy[i].title.c_str(), active);
            dl->AddText(watermark::espFont, 13.5f * sc, ImVec2(txt_x, ry + 34.f * sc), podval_ui::kGrey, tracksCopy[i].artist.c_str());
            dl->PopClipRect();
        }
        dl->AddLine(ImVec2(cx + 14.f * sc, ry + row_h), ImVec2(cx + list_w - 12.f * sc, ry + row_h), IM_COL32(255, 255, 255, 12), 1.f);
        if (tap && inList && inside(mx, my, cx, ry, cx + list_w, ry + row_h) && s_list_drag_dist < 12.f * sc) tappedTrack = i;
    }
    dl->PopClipRect();

    if (hasSb) {
        float thumbFrac = fmaxf(0.12f, fminf(1.f, list_h / total_h));
        float thH = list_h * thumbFrac;
        float thY = list_y + (g_list_scroll / g_list_scroll_max) * (list_h - thH);
        dl->AddRectFilled(ImVec2(sb_x + 3.f * sc, list_y), ImVec2(sb_x + 7.f * sc, list_y + list_h), IM_COL32(255, 255, 255, 16), 2.f * sc);
        dl->AddRectFilled(ImVec2(sb_x + 2.f * sc, thY), ImVec2(sb_x + 8.f * sc, thY + thH),
                          s_sb_dragging ? pvAcc : IM_COL32(255, 255, 255, 90), 3.f * sc);
    }

    if (tap) {
        bool outsideTap = (!s_press_started_inside && !wasAnyDrag && !inside(mx, my, dx, dy, dx + dw, dy + dh));
        if ((hov_cls && !wasAnyDrag) || outsideTap) {
            ui_sound::close();
            g_open = false;
        } else if (hov_ref) {
            ui_sound::click();
            fetchLikesAndTracksAsync();
        } else if (hov_out) {
            logout();
        } else if (hov_shf) {
            g_shuffle = !g_shuffle;
            ui_sound::toggle(g_shuffle);
        } else if (hov_rep) {
            g_repeat_mode = (g_repeat_mode == 0) ? 1 : 0;
            ui_sound::toggle(g_repeat_mode == 1);
        } else if (hov_prev) {
            ui_sound::click();
            playPrev();
        } else if (hov_play) {
            ui_sound::click();
            if (curIdx < 0 && !tracksCopy.empty()) playTrackAt(0);
            else togglePlayPause();
        } else if (hov_next) {
            ui_sound::click();
            playNext(false);
        } else if (tappedTrack >= 0) {
            ui_sound::click();
            playTrackAt(tappedTrack);
        }
    }
}

}
