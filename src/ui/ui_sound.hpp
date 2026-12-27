#ifndef ELEMENT_UI_SOUND_HPP
#define ELEMENT_UI_SOUND_HPP

#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>

namespace ui_sound {

enum SoundKind : uint8_t {
    SND_NONE = 0,
    SND_CLICK,
    SND_TOGGLE_ON,
    SND_TOGGLE_OFF,
    SND_SLIDER_TICK,
    SND_TAB,
    SND_OPEN,
    SND_CLOSE,
    SND_OK,
    SND_ERR
};

static constexpr int kSampleRate = 44100;
static constexpr int kQueueCap   = 32;
static constexpr int kMaxVoices  = 12;

struct Event {
    uint8_t kind;
    float   param;
};

struct Voice {
    bool     active = false;
    uint8_t  kind   = SND_NONE;
    float    t      = 0.0f;
    float    dur    = 0.02f;
    float    param  = 0.5f;
    double   ph1    = 0.0;
    double   ph2    = 0.0;
    float    lp     = 0.0f;
    float    hp     = 0.0f;
};

struct Engine {
    std::atomic<bool>  enabled{true};
    std::atomic<float> volume{0.40f};
    std::atomic<void(*)()> startFn{nullptr};

    Event q[kQueueCap]{};
    std::atomic<uint32_t> head{0};
    std::atomic<uint32_t> tail{0};

    Voice    voices[kMaxVoices]{};
    uint32_t rng = 0x51F02026u;

    std::atomic<int64_t> lastTickMs{0};
    std::atomic<int>     lastTickBucket{-999};
};

inline Engine g_eng;

static inline int64_t nowMs() {
    using namespace std::chrono;
    return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
}

static inline float fastRand(uint32_t& s) {
    s ^= s << 13;
    s ^= s >> 17;
    s ^= s << 5;
    return (float)(int32_t)s * (1.0f / 2147483648.0f);
}

inline void registerStartCallback(void (*fn)()) {
    g_eng.startFn.store(fn, std::memory_order_release);
}

inline void setConfig(bool on, float vol01) {
    g_eng.enabled.store(on, std::memory_order_relaxed);
    float v = vol01 < 0.0f ? 0.0f : (vol01 > 1.0f ? 1.0f : vol01);
    g_eng.volume.store(v, std::memory_order_relaxed);
}

inline bool isEnabled() {
    return g_eng.enabled.load(std::memory_order_relaxed) &&
           g_eng.volume.load(std::memory_order_relaxed) > 0.005f;
}

inline void play(SoundKind kind, float param = 0.5f) {
    if (kind == SND_NONE || !isEnabled()) return;
    void (*fn)() = g_eng.startFn.load(std::memory_order_acquire);
    if (fn) fn();

    uint32_t h = g_eng.head.load(std::memory_order_relaxed);
    uint32_t t = g_eng.tail.load(std::memory_order_acquire);
    if (((h - t) & (kQueueCap - 1)) >= (kQueueCap - 1)) return;
    g_eng.q[h & (kQueueCap - 1)] = { (uint8_t)kind, param };
    g_eng.head.store(h + 1, std::memory_order_release);
}

inline void click()            { play(SND_CLICK, 0.5f); }
inline void tab()              { play(SND_TAB, 0.5f); }
inline void toggle(bool on)    { play(on ? SND_TOGGLE_ON : SND_TOGGLE_OFF, on ? 1.0f : 0.0f); }
inline void open()             { play(SND_OPEN, 0.5f); }
inline void close()            { play(SND_CLOSE, 0.5f); }
inline void ok()               { play(SND_OK, 0.5f); }
inline void err()              { play(SND_ERR, 0.5f); }

inline void sliderTick(float norm01, bool force = false) {
    if (!isEnabled()) return;
    float p = norm01 < 0.0f ? 0.0f : (norm01 > 1.0f ? 1.0f : norm01);
    int bucket = (int)roundf(p * 24.0f);
    int64_t tNow = nowMs();
    int64_t tPrev = g_eng.lastTickMs.load(std::memory_order_relaxed);
    int bPrev = g_eng.lastTickBucket.load(std::memory_order_relaxed);

    if (!force) {
        if (bucket == bPrev) return;
        if (tNow - tPrev < 32) return;
    }
    g_eng.lastTickMs.store(tNow, std::memory_order_relaxed);
    g_eng.lastTickBucket.store(bucket, std::memory_order_relaxed);
    play(SND_SLIDER_TICK, p);
}

inline void resetSliderTrack() {
    g_eng.lastTickBucket.store(-999, std::memory_order_relaxed);
}

static inline float soundDuration(uint8_t kind) {
    switch (kind) {
        case SND_CLICK:       return 0.022f;
        case SND_TOGGLE_ON:   return 0.048f;
        case SND_TOGGLE_OFF:  return 0.036f;
        case SND_SLIDER_TICK: return 0.016f;
        case SND_TAB:         return 0.034f;
        case SND_OPEN:        return 0.095f;
        case SND_CLOSE:       return 0.072f;
        case SND_OK:          return 0.145f;
        case SND_ERR:         return 0.120f;
        default:              return 0.01f;
    }
}

static inline void spawnVoice(const Event& ev) {
    int slot = 0;
    float maxT = -1.0f;
    for (int i = 0; i < kMaxVoices; ++i) {
        if (!g_eng.voices[i].active) { slot = i; break; }
        float frac = g_eng.voices[i].t / g_eng.voices[i].dur;
        if (frac > maxT) { maxT = frac; slot = i; }
    }
    Voice& v = g_eng.voices[slot];
    v.active = true;
    v.kind   = ev.kind;
    v.t      = 0.0f;
    v.dur    = soundDuration(ev.kind);
    v.param  = ev.param;
    v.ph1 = v.ph2 = 0.0;
    v.lp  = v.hp  = 0.0f;
}

static inline float stepVoice(Voice& v, float invSr, uint32_t& rng) {
    const float twoPi = 6.28318530718f;
    float t = v.t;
    v.t += invSr;
    if (t >= v.dur) {
        v.active = false;
        return 0.0f;
    }
    float n = fastRand(rng);
    float s = 0.0f;

    switch (v.kind) {
        case SND_CLICK: {

            float atk = t < 0.0012f ? (t / 0.0012f) : 1.0f;
            float f = 68.0f + 145.0f * expf(-t * 280.0f);
            v.ph1 += (double)(f * invSr); if (v.ph1 >= 1.0) v.ph1 -= 1.0;
            float body = sinf((float)v.ph1 * twoPi) * expf(-t * 175.0f);
            v.hp += (n - v.hp) * 0.42f;
            float tick = (n - v.hp) * expf(-t * 720.0f) * 0.30f;
            s = (body * 0.72f + tick) * atk;
            break;
        }
        case SND_TOGGLE_ON: {

            float atk1 = t < 0.0012f ? (t / 0.0012f) : 1.0f;
            float f1 = 240.0f + 220.0f * (1.0f - expf(-t * 120.0f));
            v.ph1 += (double)(f1 * invSr); if (v.ph1 >= 1.0) v.ph1 -= 1.0;
            float p1 = sinf((float)v.ph1 * twoPi) * expf(-t * 140.0f) * 0.55f * atk1;
            float p2 = 0.0f;
            if (t >= 0.015f) {
                float t2 = t - 0.015f;
                float atk2 = t2 < 0.0015f ? (t2 / 0.0015f) : 1.0f;
                v.ph2 += (double)(520.0f * invSr); if (v.ph2 >= 1.0) v.ph2 -= 1.0;
                p2 = sinf((float)v.ph2 * twoPi) * expf(-t2 * 135.0f) * 0.48f * atk2;
            }
            s = p1 + p2;
            break;
        }
        case SND_TOGGLE_OFF: {

            float atk = t < 0.0012f ? (t / 0.0012f) : 1.0f;
            float f = 140.0f + 175.0f * expf(-t * 165.0f);
            v.ph1 += (double)(f * invSr); if (v.ph1 >= 1.0) v.ph1 -= 1.0;
            s = sinf((float)v.ph1 * twoPi) * expf(-t * 135.0f) * 0.58f * atk;
            break;
        }
        case SND_SLIDER_TICK: {

            float p = v.param;
            bool edge = (p <= 0.015f || p >= 0.985f);
            float baseF = 290.0f + p * 360.0f;
            float atk = t < 0.0008f ? (t / 0.0008f) : 1.0f;
            v.ph1 += (double)(baseF * invSr); if (v.ph1 >= 1.0) v.ph1 -= 1.0;
            float env = expf(-t * (edge ? 260.0f : 380.0f));
            float body = sinf((float)v.ph1 * twoPi) * env * (edge ? 0.62f : 0.42f);
            v.hp += (n - v.hp) * 0.55f;
            float crisp = (n - v.hp) * expf(-t * 950.0f) * (edge ? 0.24f : 0.14f);
            s = (body + crisp) * atk;
            break;
        }
        case SND_TAB: {

            float atk = t < 0.0015f ? (t / 0.0015f) : 1.0f;
            float f = 115.0f + 110.0f * expf(-t * 190.0f);
            v.ph1 += (double)(f * invSr); if (v.ph1 >= 1.0) v.ph1 -= 1.0;
            v.lp += (n - v.lp) * 0.18f;
            float body = sinf((float)v.ph1 * twoPi) * expf(-t * 130.0f) * 0.62f;
            float air  = v.lp * expf(-t * 180.0f) * 0.18f;
            s = (body + air) * atk;
            break;
        }
        case SND_OPEN: {

            float atk = t < 0.006f ? (t / 0.006f) : 1.0f;
            float env = expf(-t * 36.0f) * atk;
            v.ph1 += (double)(293.66f * invSr); if (v.ph1 >= 1.0) v.ph1 -= 1.0;
            v.ph2 += (double)(440.00f * invSr); if (v.ph2 >= 1.0) v.ph2 -= 1.0;
            v.lp += (n - v.lp) * 0.09f;
            float chord = (sinf((float)v.ph1 * twoPi) * 0.34f + sinf((float)v.ph2 * twoPi) * 0.26f) * env;
            float air = v.lp * expf(-t * 48.0f) * 0.14f * atk;
            s = chord + air;
            break;
        }
        case SND_CLOSE: {

            float atk = t < 0.003f ? (t / 0.003f) : 1.0f;
            float env = expf(-t * 48.0f) * atk;
            float f = 220.0f + 160.0f * expf(-t * 55.0f);
            v.ph1 += (double)(f * invSr); if (v.ph1 >= 1.0) v.ph1 -= 1.0;
            v.lp += (n - v.lp) * 0.08f;
            s = (sinf((float)v.ph1 * twoPi) * 0.36f + v.lp * 0.12f) * env;
            break;
        }
        case SND_OK: {

            float p1 = 0.0f, p2 = 0.0f;
            if (t < 0.085f) {
                float atk = t < 0.002f ? (t / 0.002f) : 1.0f;
                v.ph1 += (double)(440.0f * invSr); if (v.ph1 >= 1.0) v.ph1 -= 1.0;
                p1 = sinf((float)v.ph1 * twoPi) * expf(-t * 36.0f) * 0.42f * atk;
            }
            if (t >= 0.045f) {
                float t2 = t - 0.045f;
                float atk = t2 < 0.002f ? (t2 / 0.002f) : 1.0f;
                v.ph2 += (double)(659.25f * invSr); if (v.ph2 >= 1.0) v.ph2 -= 1.0;
                p2 = sinf((float)v.ph2 * twoPi) * expf(-t2 * 30.0f) * 0.46f * atk;
            }
            s = p1 + p2;
            break;
        }
        case SND_ERR: {

            float f = 148.0f - 28.0f * (t / v.dur);
            v.ph1 += (double)(f * invSr); if (v.ph1 >= 1.0) v.ph1 -= 1.0;
            float env1 = (t < 0.050f) ? expf(-t * 65.0f) : 0.0f;
            float env2 = (t >= 0.058f) ? expf(-(t - 0.058f) * 60.0f) : 0.0f;
            s = sinf((float)v.ph1 * twoPi) * (env1 * 0.50f + env2 * 0.44f);
            break;
        }
        default: break;
    }
    return s;
}

inline void mixIntoBlock(int16_t* out, int frames) {

    uint32_t t = g_eng.tail.load(std::memory_order_relaxed);
    uint32_t h = g_eng.head.load(std::memory_order_acquire);
    while (t != h) {
        spawnVoice(g_eng.q[t & (kQueueCap - 1)]);
        t++;
    }
    g_eng.tail.store(t, std::memory_order_release);

    bool anyActive = false;
    for (int i = 0; i < kMaxVoices; ++i) {
        if (g_eng.voices[i].active) { anyActive = true; break; }
    }
    if (!anyActive) return;

    const float vol = g_eng.volume.load(std::memory_order_relaxed);
    const float invSr = 1.0f / (float)kSampleRate;

    for (int i = 0; i < frames; ++i) {
        float mix = 0.0f;
        for (int v = 0; v < kMaxVoices; ++v) {
            if (g_eng.voices[v].active) {
                mix += stepVoice(g_eng.voices[v], invSr, g_eng.rng);
            }
        }

        float uiSample = tanhf(mix * 1.1f) * vol;
        int32_t pcm = (int32_t)out[i] + (int32_t)(uiSample * 24000.0f);
        if (pcm >  32767) pcm =  32767;
        if (pcm < -32768) pcm = -32768;
        out[i] = (int16_t)pcm;
    }
}

}

#endif
