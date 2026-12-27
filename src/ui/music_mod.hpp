#pragma once

#include "../ios_compat.hpp"
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <mutex>
#include <string>
#include <unordered_set>
#include <vector>

namespace music_mod {

struct Mp3Entry {
    std::string displayName;
    std::string source;
    bool isContentUri = false;
};

inline std::vector<Mp3Entry> g_mp3_list;
inline std::mutex g_mp3_mutex;
inline bool g_mp3_scanned_once = false;
inline bool g_perm_requested_once = false;

inline std::string g_current_game_track = "";
inline void* g_muted_source = nullptr;
inline bool g_muted_is_menu = false;
inline std::atomic<bool> g_shutting_down{false};
inline std::atomic<bool> g_external_override_active{false};
inline int64_t g_last_source_tick_ms = 0;
inline int64_t g_last_jni_sync_ms = 0;
inline int64_t g_last_picker_poll_ms = 0;

inline std::string g_loaded_source = "";
inline bool g_mp_is_playing = false;
inline float g_mp_last_vol = -1.0f;

inline std::atomic<bool> g_picker_busy{false};
inline std::atomic<bool> g_picker_list_dirty{false};

inline float (*fn_AudioSource_get_volume)(void*) = nullptr;
inline void* (*fn_AudioSource_get_clip)(void*) = nullptr;
inline bool (*fn_AudioSource_get_isPlaying)(void*) = nullptr;
inline void (*fn_AudioSource_set_mute)(void*, bool) = nullptr;
inline std::string (*fn_get_unity_obj_name)(void*) = nullptr;
inline bool (*fn_is_valid_unity_obj)(void*) = nullptr;

inline int64_t nowMs() {
    using namespace std::chrono;
    return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
}

inline std::string toLowerAscii(const std::string& s) {
    std::string out = s;
    for (char& ch : out) {
        if (ch >= 'A' && ch <= 'Z') ch = static_cast<char>(ch - 'A' + 'a');
    }
    return out;
}

inline bool endsWithAudio(const std::string& s) {
    std::string low = toLowerAscii(s);
    auto endsWith = [&](const char* suf) {
        size_t slen = strlen(suf);
        return low.size() >= slen && low.compare(low.size() - slen, slen, suf) == 0;
    };
    return endsWith(".mp3") || endsWith(".wav") || endsWith(".ogg") || endsWith(".m4a") || endsWith(".aac");
}

inline std::string getMusicDir() {
    std::string dir = std::string(RRO_GetDocumentsDir()) + "/element_music";
    mkdir(dir.c_str(), 0755);
    return dir;
}

inline void scanDirRecursive(const std::string& dir, int depth,
                             std::vector<Mp3Entry>& out,
                             std::unordered_set<std::string>& seenSources,
                             std::unordered_set<std::string>& seenNames) {
    if (depth > 3) return;
    DIR* d = opendir(dir.c_str());
    if (!d) return;
    struct dirent* ent;
    while ((ent = readdir(d)) != nullptr) {
        if (ent->d_name[0] == '.') continue;
        std::string full = dir + "/" + ent->d_name;
        struct stat st{};
        if (stat(full.c_str(), &st) != 0) continue;
        if (S_ISDIR(st.st_mode)) {
            scanDirRecursive(full, depth + 1, out, seenSources, seenNames);
        } else if (S_ISREG(st.st_mode) && endsWithAudio(ent->d_name)) {
            if (seenSources.insert(full).second && seenNames.insert(ent->d_name).second) {
                Mp3Entry e;
                e.displayName = ent->d_name;
                e.source = full;
                e.isContentUri = false;
                out.push_back(std::move(e));
            }
        }
    }
    closedir(d);
}

inline void scanMp3Files(bool requestPermIfEmpty = false) {
    (void)requestPermIfEmpty;
    g_mp3_scanned_once = true;
    std::vector<Mp3Entry> found;
    std::unordered_set<std::string> seenSources;
    std::unordered_set<std::string> seenNames;
    scanDirRecursive(getMusicDir(), 0, found, seenSources, seenNames);
    std::sort(found.begin(), found.end(), [](const Mp3Entry& a, const Mp3Entry& b) {
        return toLowerAscii(a.displayName) < toLowerAscii(b.displayName);
    });
    std::lock_guard<std::mutex> lk(g_mp3_mutex);
    g_mp3_list = std::move(found);
}

inline void requestAudioPermission() {
    g_perm_requested_once = true;
}

inline void openSystemMp3Picker() {
    g_picker_busy.store(true, std::memory_order_relaxed);
    RRO_Mp3OpenPicker(getMusicDir());
}

inline void pollSystemPickerResult() {
    int64_t tNow = nowMs();
    if (tNow - g_last_picker_poll_ms < 300) return;
    g_last_picker_poll_ms = tNow;

    std::string pPath, pName;
    if (RRO_Mp3PollPicked(pPath, pName)) {
        g_picker_busy.store(false, std::memory_order_relaxed);
        scanMp3Files(false);
        opt_custom_music_path = pPath;
        opt_custom_music_name = pName;
        opt_custom_music = true;
        g_custom_music_reload_req = true;
        g_picker_list_dirty.store(true, std::memory_order_relaxed);
    }
}

inline void pausePlayer() {
    if (g_mp_is_playing) {
        RRO_Mp3Pause();
        g_mp_is_playing = false;
    }
}

inline void stopAndReleasePlayer() {
    RRO_Mp3Stop();
    g_mp_is_playing = false;
    g_loaded_source.clear();
    g_mp_last_vol = -1.0f;
}

inline void ensurePlaying(const std::string& source, float vol) {
    if (source.empty()) return;
    if (g_custom_music_reload_req || g_loaded_source != source || !RRO_Mp3IsPlaying()) {
        g_custom_music_reload_req = false;
        if (RRO_Mp3Play(source, vol)) {
            g_loaded_source = source;
            g_mp_is_playing = true;
            g_mp_last_vol = vol;
        }
    } else if (fabsf(g_mp_last_vol - vol) > 0.02f) {
        RRO_Mp3SetVolume(vol);
        g_mp_last_vol = vol;
    }
}

inline int detectTrackSlot(const std::string& clipName, bool isMenu) {
    std::string low = toLowerAscii(clipName);
    if (isMenu || low.find("jungle") != std::string::npos) return 1;
    if (low.find("roller_genoa") != std::string::npos || low.find("hunter") != std::string::npos) return 2;
    if (low.find("taz96") != std::string::npos) return 3;
    if (low.find("mag seven") != std::string::npos || low.find("shitload") != std::string::npos) return 4;
    return 0;
}

inline void unmuteIfNeeded() {
    if (g_muted_source && fn_AudioSource_set_mute && fn_is_valid_unity_obj && fn_is_valid_unity_obj(g_muted_source)) {
        fn_AudioSource_set_mute(g_muted_source, false);
    }
    g_muted_source = nullptr;
}

inline void onMusicSourceTick(void* audioSource, bool isMenu) {
    if (g_shutting_down.load(std::memory_order_relaxed)) return;
    if (!audioSource || !fn_is_valid_unity_obj || !fn_is_valid_unity_obj(audioSource)) return;
    if (!fn_AudioSource_get_isPlaying || !fn_AudioSource_get_volume || !fn_AudioSource_set_mute) return;

    std::string clipName;
    if (fn_AudioSource_get_clip && fn_get_unity_obj_name) {
        void* clip = fn_AudioSource_get_clip(audioSource);
        if (clip && fn_is_valid_unity_obj(clip)) {
            clipName = fn_get_unity_obj_name(clip);
        }
    }
    g_current_game_track = clipName;
    int trackSlot = detectTrackSlot(clipName, isMenu);
    g_last_source_tick_ms = nowMs();

    bool slotMatch = (opt_custom_music_slot == 0)
        ? (isMenu || trackSlot >= 1)
        : (trackSlot == opt_custom_music_slot);
    bool isPlaying = fn_AudioSource_get_isPlaying(audioSource);
    float gameVol = fn_AudioSource_get_volume(audioSource);

    bool extOverride = g_external_override_active.load(std::memory_order_relaxed);
    if (extOverride) {
        if (g_muted_source && g_muted_source != audioSource) {
            if (g_muted_is_menu == isMenu) unmuteIfNeeded();
            else g_muted_source = nullptr;
        }
        fn_AudioSource_set_mute(audioSource, true);
        g_muted_source = audioSource;
        g_muted_is_menu = isMenu;
        if (g_mp_is_playing) pausePlayer();
        return;
    }

    bool shouldReplace = opt_custom_music && !opt_custom_music_path.empty() && isPlaying && (gameVol > 0.001f) && slotMatch;
    if (shouldReplace) {
        if (g_muted_source && g_muted_source != audioSource) {
            if (g_muted_is_menu == isMenu) unmuteIfNeeded();
            else g_muted_source = nullptr;
        }
        fn_AudioSource_set_mute(audioSource, true);
        g_muted_source = audioSource;
        g_muted_is_menu = isMenu;

        float finalVol = gameVol * opt_custom_music_volume;
        if (finalVol < 0.0f) finalVol = 0.0f;
        if (finalVol > 1.0f) finalVol = 1.0f;

        int64_t now = nowMs();
        if (!g_mp_is_playing || g_custom_music_reload_req || g_loaded_source != opt_custom_music_path || (now - g_last_jni_sync_ms) >= 120) {
            g_last_jni_sync_ms = now;
            ensurePlaying(opt_custom_music_path, finalVol);
        }
    } else {
        if (g_muted_source == audioSource) {
            fn_AudioSource_set_mute(audioSource, false);
            g_muted_source = nullptr;
        }
        if (g_mp_is_playing) pausePlayer();
    }
}

inline void onMainTick() {
    if (g_shutting_down.load(std::memory_order_relaxed)) return;
    pollSystemPickerResult();

    if (g_external_override_active.load(std::memory_order_relaxed)) {
        if (g_mp_is_playing) pausePlayer();
        return;
    }
    if (!opt_custom_music || opt_custom_music_path.empty()) {
        if (g_muted_source) unmuteIfNeeded();
        if (g_mp_is_playing) pausePlayer();
        return;
    }
    if (g_mp_is_playing && g_last_source_tick_ms > 0 && (nowMs() - g_last_source_tick_ms) > 500) {
        pausePlayer();
        g_muted_source = nullptr;
    }
}

inline void onRoomExit() {
    if (!g_muted_is_menu) g_muted_source = nullptr;
}

inline void onShutdown() {
    g_shutting_down.store(true, std::memory_order_relaxed);
    g_muted_source = nullptr;
    stopAndReleasePlayer();
}

} // namespace music_mod
