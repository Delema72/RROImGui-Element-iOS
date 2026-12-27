#pragma once

#include "../ios_compat.hpp"
#include <atomic>
#include <chrono>
#include <mutex>
#include <string>

#include "imgui.h"
#include "podval_style.hpp"
#include "ui_sound.hpp"
#include "music_mod.hpp"

namespace vk_music {

static constexpr const char* kVkMusicUrl = "https://m.vk.com/audio";

inline std::atomic<bool> g_open{false};
inline std::atomic<bool> g_is_playing{false};
inline void (*g_on_start_playback)() = nullptr;
inline int64_t g_last_poll_ms = 0;

static inline int64_t nowMs() {
    using namespace std::chrono;
    return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
}

static inline void openOrResumeWebPlayer() {
    if (g_on_start_playback) g_on_start_playback();
    RRO_VkMusicOpen();
    g_last_poll_ms = nowMs();
    g_is_playing = true;
    music_mod::g_external_override_active.store(true, std::memory_order_relaxed);
}

static inline void stop() {
    g_open = false;
    g_is_playing = false;
    music_mod::g_external_override_active.store(false, std::memory_order_relaxed);
    RRO_VkMusicStop();
}

static inline void tick() {
    if (!g_is_playing.load()) return;
    int64_t tNow = nowMs();
    if (tNow - g_last_poll_ms < 800) return;
    g_last_poll_ms = tNow;
    if (!RRO_VkMusicIsOpen()) {
        g_is_playing = false;
        music_mod::g_external_override_active.store(false, std::memory_order_relaxed);
    }
}

static inline void renderWindow(ImDrawList*, float, float, float,
                                bool, bool, bool, float, float,
                                const ThemeColors&) {
    if (g_open.exchange(false)) {
        openOrResumeWebPlayer();
    }
    tick();
}

} // namespace vk_music
