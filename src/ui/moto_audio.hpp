#ifndef ELEMENT_MOTO_AUDIO_HPP
#define ELEMENT_MOTO_AUDIO_HPP

#include <AudioToolbox/AudioQueue.h>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>
#include "ui_sound.hpp"

namespace moto_audio {

static constexpr int kSampleRate = 44100;
static constexpr int kBufFrames  = 512;

struct SynthState {
    std::atomic<bool>  active{false};
    std::atomic<float> speedKmh{0.0f};
    std::atomic<float> throttle{0.0f};
    std::atomic<float> volume{0.75f};

    std::atomic<bool>  screamTrigger{false};
    bool   screamPlaying = false;
    float  screamTime    = 0.0f;
    double scrPh1 = 0.0, scrPh2 = 0.0, scrPh3 = 0.0, scrSubPh = 0.0, scrModPh = 0.0;
    float  scrLp = 0.0f;

    float rpm        = 1350.0f;
    float smoothVol  = 0.0f;
    float prevThr    = 0.0f;
    int   gear       = 1;
    float shiftCut   = 0.0f;
    float popTimer   = 0.0f;
    float popEnv     = 0.0f;

    double ph1 = 0.0, ph2 = 0.0, ph3 = 0.0, ph4 = 0.0, phHalf = 0.0, ph15 = 0.0;
    float  lpState = 0.0f, bpState = 0.0f, hpState = 0.0f;
    uint32_t rng = 0x10005100u;

    AudioQueueRef       audioQueue = nullptr;
    AudioQueueBufferRef aqBufs[2]{};

    int16_t buffers[2][kBufFrames];
    int     curBuf = 0;
    std::atomic<bool> initialized{false};
};

inline SynthState g_st;

static inline float fastRand(uint32_t& s) {
    s ^= s << 13; s ^= s >> 17; s ^= s << 5;
    return (float)(int32_t)s * (1.0f / 2147483648.0f);
}

static void renderBlock(int16_t* out, int frames) {
    const bool  act   = g_st.active.load(std::memory_order_relaxed);
    const float spd   = g_st.speedKmh.load(std::memory_order_relaxed);
    const float thr   = g_st.throttle.load(std::memory_order_relaxed);
    const float tgtV  = act ? g_st.volume.load(std::memory_order_relaxed) : 0.0f;

    static const float kGearMax[7] = { 0.0f, 128.0f, 174.0f, 218.0f, 256.0f, 288.0f, 325.0f };
    if (act) {
        int g = g_st.gear;
        if (g < 6 && spd > kGearMax[g] * 0.90f) {
            g++;
            g_st.shiftCut = 0.055f;
            g_st.popEnv   = 0.85f;
        } else if (g > 1 && spd < kGearMax[g - 1] * 0.62f) {
            g--;
            g_st.popEnv = 0.55f;
        }
        g_st.gear = g;
    } else {
        g_st.gear = 1;
    }

    float gearRatioRpm = 1350.0f + (spd / kGearMax[g_st.gear]) * 13000.0f;
    if (spd < 4.0f) {
        gearRatioRpm = 1350.0f + thr * 6800.0f;
    } else {
        gearRatioRpm += thr * 650.0f;
    }
    if (gearRatioRpm < 1300.0f) gearRatioRpm = 1300.0f;
    if (gearRatioRpm > 14600.0f) gearRatioRpm = 14600.0f;

    if (act && g_st.prevThr > 0.35f && thr < 0.12f && g_st.rpm > 5200.0f && g_st.popTimer <= 0.0f) {
        g_st.popTimer = 0.38f;
    }
    g_st.prevThr = thr;

    const float dtBlock = (float)frames / (float)kSampleRate;
    if (g_st.shiftCut > 0.0f) g_st.shiftCut -= dtBlock;
    if (g_st.popTimer > 0.0f) {
        g_st.popTimer -= dtBlock;
        if (fastRand(g_st.rng) > 0.72f) {
            g_st.popEnv = fmaxf(g_st.popEnv, 0.50f + 0.45f * fabsf(fastRand(g_st.rng)));
        }
    }

    const float invSr = 1.0f / (float)kSampleRate;
    const float twoPi = 6.28318530718f;

    if (g_st.screamTrigger.exchange(false, std::memory_order_acq_rel)) {
        g_st.screamPlaying = true;
        g_st.screamTime    = 0.0f;
        g_st.scrPh1 = g_st.scrPh2 = g_st.scrPh3 = g_st.scrSubPh = g_st.scrModPh = 0.0;
        g_st.scrLp = 0.0f;
    }

    for (int i = 0; i < frames; ++i) {

        if (g_st.screamPlaying) {
            float t = g_st.screamTime;
            g_st.screamTime += invSr;
            if (t >= 2.45f) {
                g_st.screamPlaying = false;
                out[i] = 0;
                continue;
            }
            float n = fastRand(g_st.rng);
            float sample = 0.0f;
            if (t < 2.18f) {

                float env = (t < 0.003f) ? (t / 0.003f) : (t > 2.02f ? fmaxf(0.0f, 1.0f - (t - 2.02f) / 0.16f) : 1.0f);

                float subEnv1 = expf(-t * 6.5f);
                float subEnv2 = (t >= 1.82f) ? expf(-(t - 1.82f) * 10.0f) * 1.4f : 0.0f;
                float fSub = 28.0f + 62.0f * expf(-t * 12.0f);
                g_st.scrSubPh += (double)(fSub * invSr); if (g_st.scrSubPh >= 1.0) g_st.scrSubPh -= 1.0;
                float sub = sinf((float)g_st.scrSubPh * twoPi) * (subEnv1 * 1.85f + subEnv2);

                g_st.scrModPh += (double)((16.0f + 5.5f * sinf(t * 7.0f)) * invSr);
                if (g_st.scrModPh >= 1.0) g_st.scrModPh -= 1.0;
                float vib = sinf((float)g_st.scrModPh * twoPi);

                float fBase  = (960.0f - 240.0f * (t / 2.18f)) + vib * 115.0f;
                float fMetal = 1360.0f + 290.0f * sinf(t * 19.0f) + vib * 185.0f;
                float fGrowl = 92.0f + 24.0f * vib;
                g_st.scrPh1 += (double)(fBase  * invSr); if (g_st.scrPh1 >= 1.0) g_st.scrPh1 -= 1.0;
                g_st.scrPh2 += (double)(fMetal * invSr); if (g_st.scrPh2 >= 1.0) g_st.scrPh2 -= 1.0;
                g_st.scrPh3 += (double)(fGrowl * invSr); if (g_st.scrPh3 >= 1.0) g_st.scrPh3 -= 1.0;

                float saw1 = (float)(2.0 * g_st.scrPh1 - 1.0);
                float sqr2 = (g_st.scrPh2 < 0.5) ? 1.0f : -1.0f;
                float saw3 = (float)(2.0 * g_st.scrPh3 - 1.0);

                g_st.scrLp += (n - g_st.scrLp) * 0.32f;
                float shriek = saw1 * 0.65f + sqr2 * 0.48f + saw3 * 0.52f + (n - g_st.scrLp * 0.35f) * 0.72f;

                shriek = tanhf(shriek * (6.8f + 1.8f * fabsf(vib)));
                sample = tanhf((shriek * 1.15f + sub) * 1.65f) * env;
            } else {

                float stEnv = fmaxf(0.0f, 1.0f - (t - 2.18f) / 0.27f);
                float gate = (sinf(t * 110.0f) > -0.35f) ? 1.0f : 0.30f;
                sample = tanhf(n * 3.2f) * 0.85f * stEnv * gate;
            }

            int32_t pcm = (int32_t)(sample * 32700.0f);
            if (pcm >  32767) pcm =  32767;
            if (pcm < -32768) pcm = -32768;
            out[i] = (int16_t)pcm;
            continue;
        }

        g_st.smoothVol += (tgtV - g_st.smoothVol) * 0.0018f;
        if (g_st.smoothVol < 0.0005f && !act) {
            out[i] = 0;
            continue;
        }
        float rpmRate = (gearRatioRpm > g_st.rpm) ? 0.0016f : 0.0009f;
        g_st.rpm += (gearRatioRpm - g_st.rpm) * rpmRate;

        float fFire = (g_st.rpm / 60.0f) * 2.0f;
        float rpmNorm = (g_st.rpm - 1300.0f) / 13300.0f;
        if (rpmNorm < 0.0f) rpmNorm = 0.0f;
        if (rpmNorm > 1.0f) rpmNorm = 1.0f;

        g_st.phHalf += (double)(fFire * 0.5f * invSr); if (g_st.phHalf >= 1.0) g_st.phHalf -= 1.0;
        g_st.ph1    += (double)(fFire * 1.0f * invSr); if (g_st.ph1    >= 1.0) g_st.ph1    -= 1.0;
        g_st.ph15   += (double)(fFire * 1.5f * invSr); if (g_st.ph15   >= 1.0) g_st.ph15   -= 1.0;
        g_st.ph2    += (double)(fFire * 2.0f * invSr); if (g_st.ph2    >= 1.0) g_st.ph2    -= 1.0;
        g_st.ph3    += (double)(fFire * 3.0f * invSr); if (g_st.ph3    >= 1.0) g_st.ph3    -= 1.0;
        g_st.ph4    += (double)(fFire * 4.0f * invSr); if (g_st.ph4    >= 1.0) g_st.ph4    -= 1.0;

        float sHalf = sinf((float)g_st.phHalf * twoPi) * (0.28f - 0.16f * rpmNorm);
        float s1    = sinf((float)g_st.ph1    * twoPi) * (0.52f + 0.18f * rpmNorm);
        float s15   = sinf((float)g_st.ph15   * twoPi) * (0.14f + 0.10f * thr);
        float s2    = sinf((float)g_st.ph2    * twoPi) * (0.34f + 0.28f * rpmNorm);
        float s3    = sinf((float)g_st.ph3    * twoPi) * (0.12f + 0.26f * rpmNorm * (0.4f + 0.6f * thr));
        float s4    = sinf((float)g_st.ph4    * twoPi) * (0.06f + 0.18f * rpmNorm * rpmNorm);

        float engine = sHalf + s1 + s15 + s2 + s3 + s4;

        float drive = 1.45f + 1.15f * thr + 0.65f * rpmNorm;
        engine = tanhf(engine * drive);

        float n = fastRand(g_st.rng);
        g_st.lpState += (n - g_st.lpState) * (0.06f + 0.14f * rpmNorm);
        float rasp = g_st.lpState * (0.14f + 0.24f * thr + 0.16f * rpmNorm);

        float cutGain = (g_st.shiftCut > 0.0f) ? 0.12f : 1.0f;
        float pop = 0.0f;
        if (g_st.popEnv > 0.002f) {
            g_st.hpState += (n - g_st.hpState) * 0.25f;
            pop = (n - g_st.hpState * 0.5f) * g_st.popEnv * 0.95f;
            g_st.popEnv *= 0.9965f;
        }

        float loadGain = 0.42f + 0.36f * thr + 0.22f * rpmNorm;
        float sample = (engine * 0.68f + rasp) * cutGain * loadGain + pop;
        sample = tanhf(sample * 1.15f) * g_st.smoothVol;

        int32_t pcm = (int32_t)(sample * 28000.0f);
        if (pcm >  32767) pcm =  32767;
        if (pcm < -32768) pcm = -32768;
        out[i] = (int16_t)pcm;
    }

    ui_sound::mixIntoBlock(out, frames);
}

static void aqCallback(void*, AudioQueueRef aq, AudioQueueBufferRef buf) {
    renderBlock(static_cast<int16_t*>(buf->mAudioData), kBufFrames);
    buf->mAudioDataByteSize = kBufFrames * sizeof(int16_t);
    AudioQueueEnqueueBuffer(aq, buf, 0, nullptr);
}

inline void ensureStarted() {
    if (g_st.initialized.load(std::memory_order_acquire)) return;
    bool expected = false;
    static std::atomic<bool> starting{false};
    if (!starting.compare_exchange_strong(expected, true)) return;

    AudioStreamBasicDescription fmt{};
    fmt.mSampleRate       = kSampleRate;
    fmt.mFormatID         = kAudioFormatLinearPCM;
    fmt.mFormatFlags      = kLinearPCMFormatFlagIsSignedInteger | kLinearPCMFormatFlagIsPacked;
    fmt.mFramesPerPacket  = 1;
    fmt.mChannelsPerFrame = 1;
    fmt.mBitsPerChannel   = 16;
    fmt.mBytesPerFrame    = 2;
    fmt.mBytesPerPacket   = 2;

    if (AudioQueueNewOutput(&fmt, aqCallback, nullptr, nullptr, nullptr, 0, &g_st.audioQueue) != noErr || !g_st.audioQueue) {
        return;
    }
    const UInt32 byteSize = kBufFrames * sizeof(int16_t);
    for (int i = 0; i < 2; ++i) {
        if (AudioQueueAllocateBuffer(g_st.audioQueue, byteSize, &g_st.aqBufs[i]) == noErr && g_st.aqBufs[i]) {
            memset(g_st.aqBufs[i]->mAudioData, 0, byteSize);
            g_st.aqBufs[i]->mAudioDataByteSize = byteSize;
            AudioQueueEnqueueBuffer(g_st.audioQueue, g_st.aqBufs[i], 0, nullptr);
        }
    }
    AudioQueueStart(g_st.audioQueue, nullptr);
    g_st.initialized.store(true, std::memory_order_release);
}

inline void update(bool active, float speedKmh, float throttle01, float volume01) {
    if (active) ensureStarted();
    g_st.active.store(active, std::memory_order_relaxed);
    g_st.speedKmh.store(speedKmh < 0.0f ? 0.0f : speedKmh, std::memory_order_relaxed);
    g_st.throttle.store(throttle01 < 0.0f ? 0.0f : (throttle01 > 1.0f ? 1.0f : throttle01), std::memory_order_relaxed);
    g_st.volume.store(volume01 < 0.0f ? 0.0f : (volume01 > 1.0f ? 1.0f : volume01), std::memory_order_relaxed);
}

inline void triggerScreamer() {
    ensureStarted();
    g_st.screamTrigger.store(true, std::memory_order_release);
}

struct UiSoundBridgeReg {
    UiSoundBridgeReg() { ui_sound::registerStartCallback(&ensureStarted); }
};
inline UiSoundBridgeReg g_ui_sound_bridge_reg;

}

#endif
