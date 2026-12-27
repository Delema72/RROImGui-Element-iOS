#pragma once

#include "imgui.h"
#include "config.hpp"
#include "watermark.hpp"
#include "podval_style.hpp"
#include "manual_gearbox.hpp"
#include "gp_perfect_drift_data.hpp"
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <mutex>

namespace gp_drift {

    static constexpr float kPi      = 3.14159265358979323846f;
    static constexpr float kRad2Deg = 57.2957795130823208768f;
    static constexpr float kDeg2Rad = 0.01745329251994329577f;

    enum Phase : int {
        PHASE_OFF     = 0,
        PHASE_LAUNCH  = 1,
        PHASE_DRIVING = 2,
    };

    enum CamMode : int {
        CAM_AUTO      = 0,
        CAM_DRONE     = 1,
        CAM_WHEEL     = 2,
        CAM_FRONT     = 3,
        CAM_HELI      = 4,
        CAM_GAME      = 5,
        CAM_MODE_CNT  = 6,
    };

    struct HitRect {
        float x1 = 0.f, y1 = 0.f, x2 = 0.f, y2 = 0.f;
    };

    inline bool hitPad(const HitRect& r, float x, float y, float pad = 8.0f) {
        if (r.x2 <= r.x1 || r.y2 <= r.y1) return false;
        return x >= (r.x1 - pad) && x <= (r.x2 + pad) && y >= (r.y1 - pad) && y <= (r.y2 + pad);
    }

    inline float clampf(float v, float lo, float hi) {
        return v < lo ? lo : (v > hi ? hi : v);
    }

    inline float wrapDeg(float d) {
        while (d > 180.0f)  d -= 360.0f;
        while (d < -180.0f) d += 360.0f;
        return d;
    }

    inline float wrapS(float s) {
        float L = gp_drift_data::kLapLength;
        s = fmodf(s, L);
        if (s < 0.0f) s += L;
        return s;
    }

    inline ImU32 withAlpha(ImU32 col, int alpha) {
        if (alpha < 0) alpha = 0;
        if (alpha > 255) alpha = 255;
        return (col & 0x00FFFFFFu) | ((ImU32)alpha << 24);
    }

    inline ImU32 scaleAlpha(ImU32 col, float factor) {
        int baseA = (int)((col >> 24) & 0xFF);
        return withAlpha(col, (int)roundf((float)baseA * factor));
    }

    struct SampledPoint {
        float   x, y, z;
        float   tx, tz;
        float   rx, rz;
        float   speedMps;
        float   slipDeg;
        uint8_t flags;
        int     nodeIdx;
    };

    inline float catmull(float p0, float p1, float p2, float p3, float t) {
        float t2 = t * t;
        float t3 = t2 * t;
        return 0.5f * ((2.0f * p1) +
                       (-p0 + p2) * t +
                       (2.0f * p0 - 5.0f * p1 + 4.0f * p2 - p3) * t2 +
                       (-p0 + 3.0f * p1 - 3.0f * p2 + p3) * t3);
    }

    inline SampledPoint sampleTrack(float sMeters) {
        const int N = gp_drift_data::kPointCount;
        float s = wrapS(sMeters);
        float fIdx = (s / gp_drift_data::kLapLength) * (float)N;
        int i1 = ((int)floorf(fIdx)) % N;
        if (i1 < 0) i1 += N;
        float t = fIdx - floorf(fIdx);

        int i0 = (i1 - 1 + N) % N;
        int i2 = (i1 + 1) % N;
        int i3 = (i1 + 2) % N;

        const auto& n0 = gp_drift_data::kTrack[i0];
        const auto& n1 = gp_drift_data::kTrack[i1];
        const auto& n2 = gp_drift_data::kTrack[i2];
        const auto& n3 = gp_drift_data::kTrack[i3];

        SampledPoint sp{};
        sp.x = catmull(n0.x, n1.x, n2.x, n3.x, t);
        sp.y = catmull(n0.y, n1.y, n2.y, n3.y, t);
        sp.z = catmull(n0.z, n1.z, n2.z, n3.z, t);

        float tNext = t + 0.04f;
        float nx, nz;
        if (tNext <= 1.0f) {
            nx = catmull(n0.x, n1.x, n2.x, n3.x, tNext);
            nz = catmull(n0.z, n1.z, n2.z, n3.z, tNext);
        } else {
            int i4 = (i1 + 3) % N;
            const auto& n4 = gp_drift_data::kTrack[i4];
            float tn = tNext - 1.0f;
            nx = catmull(n1.x, n2.x, n3.x, n4.x, tn);
            nz = catmull(n1.z, n2.z, n3.z, n4.z, tn);
        }
        float dx = nx - sp.x;
        float dz = nz - sp.z;
        float len = sqrtf(dx * dx + dz * dz);
        if (len > 1e-4f) {
            sp.tx = dx / len;
            sp.tz = dz / len;
        } else {
            sp.tx = -1.0f;
            sp.tz = 0.0f;
        }
        sp.rx = sp.tz;
        sp.rz = -sp.tx;

        sp.speedMps = n1.speedMps + (n2.speedMps - n1.speedMps) * t;
        sp.slipDeg  = n1.slipDeg  + (n2.slipDeg  - n1.slipDeg)  * t;
        sp.flags    = (t < 0.5f) ? n1.flags : n2.flags;
        sp.nodeIdx  = i1;
        return sp;
    }

    inline float projectOntoTrack(float px, float pz, float hintS, float windowBack = 20.0f, float windowFwd = 60.0f) {
        const int N = gp_drift_data::kPointCount;
        const float step = gp_drift_data::kStepMeters;
        int centerIdx = ((int)roundf((wrapS(hintS) / gp_drift_data::kLapLength) * (float)N)) % N;
        if (centerIdx < 0) centerIdx += N;

        int backNodes = (int)ceilf(windowBack / step);
        int fwdNodes  = (int)ceilf(windowFwd / step);

        float bestDistSq = 1e18f;
        int bestIdx = centerIdx;

        for (int off = -backNodes; off <= fwdNodes; ++off) {
            int idx = (centerIdx + off + N * 4) % N;
            const auto& nd = gp_drift_data::kTrack[idx];
            float dx = nd.x - px;
            float dz = nd.z - pz;
            float d2 = dx * dx + dz * dz;
            if (d2 < bestDistSq) {
                bestDistSq = d2;
                bestIdx = idx;
            }
        }

        int prevIdx = (bestIdx - 1 + N) % N;
        int nextIdx = (bestIdx + 1) % N;
        const auto& nb = gp_drift_data::kTrack[bestIdx];
        const auto& nn = gp_drift_data::kTrack[nextIdx];
        const auto& np = gp_drift_data::kTrack[prevIdx];

        float vx = nn.x - nb.x, vz = nn.z - nb.z;
        float vLen2 = vx * vx + vz * vz + 1e-6f;
        float projFwd = ((px - nb.x) * vx + (pz - nb.z) * vz) / vLen2;

        float frac = 0.0f;
        if (projFwd >= 0.0f) {
            frac = clampf(projFwd, 0.0f, 1.0f);
        } else {
            float bx = nb.x - np.x, bz = nb.z - np.z;
            float bLen2 = bx * bx + bz * bz + 1e-6f;
            float projBack = ((px - np.x) * bx + (pz - np.z) * bz) / bLen2;
            frac = clampf(projBack, 0.0f, 1.0f) - 1.0f;
        }

        float sOut = ((float)bestIdx + frac) * (gp_drift_data::kLapLength / (float)N);
        return wrapS(sOut);
    }

    inline int findShotForNode(int nodeIdx) {
        for (int i = 0; i < gp_drift_data::kShotCount; ++i) {
            if (nodeIdx >= (int)gp_drift_data::kShots[i].startIdx &&
                nodeIdx <= (int)gp_drift_data::kShots[i].endIdx) {
                return i;
            }
        }
        return 0;
    }

    inline std::atomic<bool>    g_onGrandPrix{false};
    inline std::atomic<bool>    g_active{false};
    inline std::atomic<bool>    g_startRequested{false};
    inline std::atomic<bool>    g_stopRequested{false};
    inline std::atomic<int>     g_camMode{CAM_AUTO};
    inline std::atomic<int>     g_speedPreset{0};
    inline std::atomic<bool>    g_cinemaBars{true};

    inline std::atomic<int>     g_phase{PHASE_OFF};
    inline std::atomic<int>     g_lapNum{1};
    inline std::atomic<int>     g_shotIdx{0};
    inline std::atomic<float>   g_speedKmh{0.0f};
    inline std::atomic<float>   g_slipDeg{0.0f};
    inline std::atomic<float>   g_progress01{0.0f};
    inline std::atomic<uint8_t> g_actionFlags{0};

    struct HudLayout {
        float   dispW = 1920.f;
        float   dispH = 1080.f;
        float   sc    = 1.f;
        HitRect startBtn{};
        HitRect spdBtn{};
        HitRect camBtn{};
        HitRect cinemaBtn{};
        HitRect stopBtn{};
    };

    inline std::mutex g_uiMutex;
    inline HudLayout  g_layout{};

    inline int g_startFid  = -1;
    inline int g_spdFid    = -1;
    inline int g_camFid    = -1;
    inline int g_cinemaFid = -1;
    inline int g_stopFid   = -1;

    inline void resetTouchFids() {
        g_startFid = g_spdFid = g_camFid = g_cinemaFid = g_stopFid = -1;
    }

    inline void onRoomExit() {
        g_onGrandPrix.store(false, std::memory_order_relaxed);
        g_active.store(false, std::memory_order_relaxed);
        g_startRequested.store(false, std::memory_order_relaxed);
        g_stopRequested.store(false, std::memory_order_relaxed);
        g_phase.store(PHASE_OFF, std::memory_order_relaxed);
        resetTouchFids();
    }

    inline HudLayout computeLayout(float dispW, float dispH, bool isActive, bool cinemaOn) {
        HudLayout L{};
        L.dispW = dispW;
        L.dispH = dispH;
        float sc = dispH / 1080.0f;
        if (sc < 0.72f) sc = 0.72f;
        if (sc > 1.45f) sc = 1.45f;
        L.sc = sc;

        float sbW = 344.f * sc;
        float sbH = 44.f * sc;
        float sbx = (dispW - sbW) * 0.5f;
        float sby = 20.f * sc;
        L.startBtn = { sbx, sby, sbx + sbW, sby + sbH };

        float barH = cinemaOn ? clampf(dispH * 0.082f, 52.f * sc, 90.f * sc) : 56.f * sc;
        float btnH = 34.f * sc;
        float btnY = (barH - btnH) * 0.5f + (cinemaOn ? 0.f : 10.f * sc);
        float gap  = 10.f * sc;
        float padR = 26.f * sc;

        float stopW = 94.f * sc;
        float cinW  = 98.f * sc;
        float camW  = 140.f * sc;
        float spdW  = 78.f * sc;

        float sx2 = dispW - padR;
        float sx1 = sx2 - stopW;
        L.stopBtn = { sx1, btnY, sx2, btnY + btnH };

        float cx2 = sx1 - gap;
        float cx1 = cx2 - cinW;
        L.cinemaBtn = { cx1, btnY, cx2, btnY + btnH };

        float mx2 = cx1 - gap;
        float mx1 = mx2 - camW;
        L.camBtn = { mx1, btnY, mx2, btnY + btnH };

        float vx2 = mx1 - gap;
        float vx1 = vx2 - spdW;
        L.spdBtn = { vx1, btnY, vx2, btnY + btnH };

        (void)isActive;
        return L;
    }

    inline void pollTouches(bool menuVisible) {
        if (!g_onGrandPrix.load(std::memory_order_relaxed) || menuVisible) {
            resetTouchFids();
            return;
        }
        if (!manual_gearbox::fn_Input_get_touchCount || !manual_gearbox::fn_Input_GetTouch_Injected) {
            return;
        }

        HudLayout L{};
        {
            std::lock_guard<std::mutex> lk(g_uiMutex);
            L = g_layout;
        }
        if (L.dispW <= 1.f || L.dispH <= 1.f) return;

        bool active = g_active.load(std::memory_order_relaxed);
        int count = manual_gearbox::fn_Input_get_touchCount(nullptr);
        if (count < 0) count = 0;
        if (count > 10) count = 10;

        bool sAlive = false, vAlive = false, cAlive = false, kAlive = false, xAlive = false;
        float pad = 12.f * L.sc;

        for (int i = 0; i < count; ++i) {
            manual_gearbox::UnityTouch t{};
            manual_gearbox::fn_Input_GetTouch_Injected(i, &t, nullptr);
            float ix = t.posX;
            float iy = L.dispH - t.posY;
            bool ended = (t.phase == 3 || t.phase == 4);

            if (!active) {
                if (t.fingerId == g_startFid) {
                    if (ended) {
                        g_startFid = -1;
                        if (hitPad(L.startBtn, ix, iy, pad)) {
                            g_startRequested.store(true, std::memory_order_release);
                        }
                    } else {
                        sAlive = true;
                    }
                    continue;
                }
                if (t.phase == 0 && g_startFid < 0 && hitPad(L.startBtn, ix, iy, pad)) {
                    g_startFid = t.fingerId;
                    sAlive = true;
                }
            } else {
                if (t.fingerId == g_stopFid) {
                    if (ended) {
                        g_stopFid = -1;
                        if (hitPad(L.stopBtn, ix, iy, pad)) {
                            g_stopRequested.store(true, std::memory_order_release);
                        }
                    } else {
                        xAlive = true;
                    }
                    continue;
                }
                if (t.fingerId == g_spdFid) {
                    if (ended) {
                        g_spdFid = -1;
                        if (hitPad(L.spdBtn, ix, iy, pad)) {
                            int cur = g_speedPreset.load(std::memory_order_relaxed);
                            g_speedPreset.store((cur + 1) % 3, std::memory_order_relaxed);
                        }
                    } else {
                        vAlive = true;
                    }
                    continue;
                }
                if (t.fingerId == g_camFid) {
                    if (ended) {
                        g_camFid = -1;
                        if (hitPad(L.camBtn, ix, iy, pad)) {
                            int cur = g_camMode.load(std::memory_order_relaxed);
                            g_camMode.store((cur + 1) % CAM_MODE_CNT, std::memory_order_relaxed);
                        }
                    } else {
                        cAlive = true;
                    }
                    continue;
                }
                if (t.fingerId == g_cinemaFid) {
                    if (ended) {
                        g_cinemaFid = -1;
                        if (hitPad(L.cinemaBtn, ix, iy, pad)) {
                            bool cur = g_cinemaBars.load(std::memory_order_relaxed);
                            g_cinemaBars.store(!cur, std::memory_order_relaxed);
                        }
                    } else {
                        kAlive = true;
                    }
                    continue;
                }

                if (t.phase == 0) {
                    if (g_stopFid < 0 && hitPad(L.stopBtn, ix, iy, pad)) {
                        g_stopFid = t.fingerId; xAlive = true; continue;
                    }
                    if (g_camFid < 0 && hitPad(L.camBtn, ix, iy, pad)) {
                        g_camFid = t.fingerId; cAlive = true; continue;
                    }
                    if (g_spdFid < 0 && hitPad(L.spdBtn, ix, iy, pad)) {
                        g_spdFid = t.fingerId; vAlive = true; continue;
                    }
                    if (g_cinemaFid < 0 && hitPad(L.cinemaBtn, ix, iy, pad)) {
                        g_cinemaFid = t.fingerId; kAlive = true; continue;
                    }
                }
            }
        }

        if (!sAlive) g_startFid  = -1;
        if (!vAlive) g_spdFid    = -1;
        if (!cAlive) g_camFid    = -1;
        if (!kAlive) g_cinemaFid = -1;
        if (!xAlive) g_stopFid   = -1;
    }

    inline const char* camModeLabel(int mode) {
        switch (mode) {
            case CAM_AUTO:  return "КАМ: АВТО";
            case CAM_DRONE: return "КАМ: ДРОН";
            case CAM_WHEEL: return "КАМ: КОЛЕСО";
            case CAM_FRONT: return "КАМ: ВПЕРЕДИ";
            case CAM_HELI:  return "КАМ: ВЕРТОЛЁТ";
            case CAM_GAME:  return "КАМ: ОБЫЧНАЯ";
            default:        return "КАМ: АВТО";
        }
    }

    inline const char* shotTypeRu(uint8_t shotType) {
        switch (shotType) {
            case gp_drift_data::SHOT_LOW_FENDER:   return "НИЗКИЙ ПЛАН • КРЫЛО";
            case gp_drift_data::SHOT_TRACKSIDE:    return "ТЕЛЕКАМЕРА У АПЕКСА";
            case gp_drift_data::SHOT_FPV_DRONE:    return "FPV-ДРОН • КРЕН";
            case gp_drift_data::SHOT_FRONT_DRIFT:  return "ВСТРЕЧНЫЙ ДРИФТ";
            case gp_drift_data::SHOT_LOW_WHEEL:    return "КРУПНЫЙ ПЛАН • КОЛЕСО";
            case gp_drift_data::SHOT_HELI_SWEEP:   return "ВЕРТОЛЁТНЫЙ ПРОЛЁТ";
            case gp_drift_data::SHOT_TUNNEL_SPEED: return "ТОННЕЛЬ • ГИПЕРСКОРОСТЬ";
            case gp_drift_data::SHOT_FINISH_HERO:  return "ФИНИШНЫЙ ПРОЛЁТ";
            default:                               return "КИНО-РЕЖИССЁР";
        }
    }

    inline void render(bool menuVisible) {
        static float s_idleAlpha = 0.0f;
        static float s_actAlpha  = 0.0f;
        static float s_barAnim   = 0.0f;

        bool onGp    = g_onGrandPrix.load(std::memory_order_relaxed);
        bool active  = g_active.load(std::memory_order_relaxed);
        bool cinBars = g_cinemaBars.load(std::memory_order_relaxed);

        bool blocked = menuVisible || opt_god_flight || opt_drone_enabled;

        ImGuiIO& io = ImGui::GetIO();
        float dt = (io.DeltaTime > 0.0005f && io.DeltaTime < 0.1f) ? io.DeltaTime : 0.016f;

        float wantIdle = (onGp && !active && !blocked) ? 1.0f : 0.0f;
        float wantAct  = (onGp && active && !menuVisible) ? 1.0f : 0.0f;
        float wantBar  = (onGp && active && cinBars && !menuVisible) ? 1.0f : 0.0f;

        s_idleAlpha += (wantIdle - s_idleAlpha) * fminf(1.0f, dt * 10.0f);
        s_actAlpha  += (wantAct  - s_actAlpha)  * fminf(1.0f, dt * 10.0f);
        s_barAnim   += (wantBar  - s_barAnim)   * fminf(1.0f, dt * 7.5f);

        if (s_idleAlpha < 0.015f && s_actAlpha < 0.015f && s_barAnim < 0.01f) return;

        float dispW = io.DisplaySize.x;
        float dispH = io.DisplaySize.y;
        if (dispW <= 1.f || dispH <= 1.f) return;

        HudLayout L = computeLayout(dispW, dispH, active, cinBars);
        {
            std::lock_guard<std::mutex> lk(g_uiMutex);
            g_layout = L;
        }

        ImDrawList* dl = ImGui::GetForegroundDrawList();
        if (!dl) return;
        ImFont* textF = watermark::espFont ? watermark::espFont : ImGui::GetFont();
        if (!textF) return;

        float sc = L.sc;
        ThemeColors theme = get_current_theme();

        if (s_idleAlpha >= 0.015f) {
            float a = s_idleAlpha;
            const HitRect& br = L.startBtn;
            float bw = br.x2 - br.x1;
            float bh = br.y2 - br.y1;
            float rad = bh * 0.5f;
            ImU32 pvAcc  = podval_ui::activeAccentCol(theme, a);
            ImU32 whiteA = podval_ui::scaleAlpha(podval_ui::kWhite, a);
            ImU32 greyA  = podval_ui::scaleAlpha(podval_ui::kGrey, a);

            podval_ui::drawSurface(dl, br.x1, br.y1, bw, bh, rad, a, sc,  false,  true);
            dl->AddRect(ImVec2(br.x1, br.y1), ImVec2(br.x2, br.y2), scaleAlpha(pvAcc, 0.55f), rad, 0, 1.35f * sc);

            float icR = 13.5f * sc;
            float icX = br.x1 + 23.f * sc;
            float midY = br.y1 + bh * 0.5f;
            dl->AddCircleFilled(ImVec2(icX, midY), icR, scaleAlpha(pvAcc, 0.22f), 24);
            dl->AddCircle(ImVec2(icX, midY), icR, scaleAlpha(pvAcc, 0.85f), 24, 1.2f * sc);
            float tri = 5.5f * sc;
            dl->AddTriangleFilled(
                ImVec2(icX - tri * 0.55f, midY - tri),
                ImVec2(icX - tri * 0.55f, midY + tri),
                ImVec2(icX + tri * 1.10f, midY),
                pvAcc
            );

            float fs1 = 13.8f * sc;
            const char* mainTxt = "ИДЕАЛЬНЫЙ ДРИФТ";
            ImVec2 msz = textF->CalcTextSizeA(fs1, FLT_MAX, 0.f, mainTxt);
            float tx = icX + icR + 12.f * sc;
            podval_ui::drawTextEx(dl, textF, fs1, ImVec2(tx, midY - msz.y * 0.5f), whiteA, mainTxt, true);

            float subX = tx + msz.x + 10.f * sc;
            dl->AddCircleFilled(ImVec2(subX, midY), 2.2f * sc, scaleAlpha(pvAcc, 0.85f), 10);
            float fs2 = 11.8f * sc;
            const char* subTxt = "ГРАН-ПРИ";
            ImVec2 ssz = textF->CalcTextSizeA(fs2, FLT_MAX, 0.f, subTxt);
            podval_ui::drawTextEx(dl, textF, fs2, ImVec2(subX + 9.f * sc, midY - ssz.y * 0.5f), greyA, subTxt, true);
        }

        float maxBarH = clampf(dispH * 0.082f, 52.f * sc, 90.f * sc);
        float curBarH = maxBarH * s_barAnim;
        if (curBarH > 1.0f) {
            ImU32 barCol  = IM_COL32(6, 7, 10, (int)(238.f * s_barAnim));
            ImU32 lineCol = IM_COL32(255, 255, 255, (int)(26.f * s_barAnim));

            dl->AddRectFilled(ImVec2(0.f, 0.f), ImVec2(dispW, curBarH), barCol);
            dl->AddLine(ImVec2(0.f, curBarH), ImVec2(dispW, curBarH), lineCol, 1.0f);

            dl->AddRectFilled(ImVec2(0.f, dispH - curBarH), ImVec2(dispW, dispH), barCol);
            dl->AddLine(ImVec2(0.f, dispH - curBarH), ImVec2(dispW, dispH - curBarH), lineCol, 1.0f);
        }

        if (s_actAlpha >= 0.015f) {
            float a = s_actAlpha;
            ImU32 pvAcc  = podval_ui::activeAccentCol(theme, a);
            ImU32 whiteA = podval_ui::scaleAlpha(podval_ui::kWhite, a);
            ImU32 greyA  = podval_ui::scaleAlpha(podval_ui::kGrey, a);

            int     phase  = g_phase.load(std::memory_order_relaxed);
            int     lap    = g_lapNum.load(std::memory_order_relaxed);
            int     spd    = (int)roundf(g_speedKmh.load(std::memory_order_relaxed));
            int     ang    = (int)roundf(fabsf(g_slipDeg.load(std::memory_order_relaxed)));
            float   prog   = clampf(g_progress01.load(std::memory_order_relaxed), 0.f, 1.f);
            uint8_t fl     = g_actionFlags.load(std::memory_order_relaxed);
            int     shIdx  = g_shotIdx.load(std::memory_order_relaxed);
            int     cMode  = g_camMode.load(std::memory_order_relaxed);
            if (shIdx < 0 || shIdx >= gp_drift_data::kShotCount) shIdx = 0;

            float topMidY = (cinBars && curBarH > 20.f) ? (curBarH * 0.5f) : (L.stopBtn.y1 + (L.stopBtn.y2 - L.stopBtn.y1) * 0.5f);

            float leftX = 28.f * sc;
            if (!cinBars) {

                podval_ui::drawSurface(dl, leftX - 12.f * sc, topMidY - 18.f * sc, 375.f * sc, 36.f * sc, 18.f * sc, a, sc, true, true);
            }

            char tele[96];
            snprintf(tele, sizeof(tele), "КРУГ %d   •   %d КМ/Ч   •   %d°", lap, spd, ang);
            float fsT = 13.5f * sc;
            ImVec2 tsz = textF->CalcTextSizeA(fsT, FLT_MAX, 0.f, tele);
            podval_ui::drawTextEx(dl, textF, fsT, ImVec2(leftX, topMidY - tsz.y * 0.5f), whiteA, tele, true);

            const char* badgeTxt = "ДРИФТ";
            ImU32 badgeBg  = scaleAlpha(pvAcc, 0.24f);
            ImU32 badgeCol = pvAcc;
            if (phase == PHASE_LAUNCH) {
                badgeTxt = "СТАРТ";
                badgeBg  = IM_COL32(255, 195, 45, (int)(54.f * a));
                badgeCol = IM_COL32(255, 215, 95, (int)(245.f * a));
            } else if (fl & gp_drift_data::kFlagTunnel) {
                badgeTxt = "ТОННЕЛЬ";
                badgeBg  = IM_COL32(175, 100, 255, (int)(54.f * a));
                badgeCol = IM_COL32(215, 165, 255, (int)(245.f * a));
            } else if (fl & gp_drift_data::kFlagHandbrake) {
                badgeTxt = "РУЧНИК";
                badgeBg  = IM_COL32(255, 190, 30, (int)(62.f * a));
                badgeCol = IM_COL32(255, 222, 95, (int)(250.f * a));
            } else if (fl & gp_drift_data::kFlagBrake) {
                badgeTxt = "ТОРМОЗ";
                badgeBg  = IM_COL32(255, 70, 78, (int)(62.f * a));
                badgeCol = IM_COL32(255, 130, 135, (int)(250.f * a));
            } else if (fl & gp_drift_data::kFlagTransition) {
                badgeTxt = "ПЕРЕКЛАДКА";
                badgeBg  = IM_COL32(60, 210, 255, (int)(54.f * a));
                badgeCol = IM_COL32(130, 232, 255, (int)(250.f * a));
            } else if (ang < 14) {
                badgeTxt = "РАЗГОН";
                badgeBg  = IM_COL32(80, 225, 140, (int)(45.f * a));
                badgeCol = IM_COL32(135, 245, 180, (int)(245.f * a));
            }

            float fsB = 11.2f * sc;
            ImVec2 bsz = textF->CalcTextSizeA(fsB, FLT_MAX, 0.f, badgeTxt);
            float bx1 = leftX + tsz.x + 14.f * sc;
            float bw  = bsz.x + 18.f * sc;
            float bh  = 22.f * sc;
            float by1 = topMidY - bh * 0.5f;
            dl->AddRectFilled(ImVec2(bx1, by1), ImVec2(bx1 + bw, by1 + bh), badgeBg, 11.f * sc);
            dl->AddRect(ImVec2(bx1, by1), ImVec2(bx1 + bw, by1 + bh), scaleAlpha(badgeCol, 0.65f), 11.f * sc, 0, 1.0f);
            podval_ui::drawTextCentered(dl, textF, fsB, ImVec2(bx1 + bw * 0.5f, topMidY), badgeCol, badgeTxt, true);

            auto drawPillBtn = [&](const HitRect& r, const char* txt, bool isStop, bool isLit) {
                float rw = r.x2 - r.x1;
                float rh = r.y2 - r.y1;
                float rad = rh * 0.5f;
                ImU32 bg = isStop
                    ? IM_COL32(225, 58, 68, (int)(86.f * a))
                    : (isLit ? scaleAlpha(pvAcc, 0.24f) : IM_COL32(255, 255, 255, (int)(22.f * a)));
                ImU32 bd = isStop
                    ? IM_COL32(255, 108, 116, (int)(175.f * a))
                    : (isLit ? scaleAlpha(pvAcc, 0.72f) : IM_COL32(255, 255, 255, (int)(58.f * a)));
                ImU32 tc = isStop
                    ? IM_COL32(255, 224, 226, (int)(250.f * a))
                    : whiteA;

                if (!cinBars) {
                    podval_ui::drawSurface(dl, r.x1, r.y1, rw, rh, rad, a, sc, true, true);
                }
                dl->AddRectFilled(ImVec2(r.x1, r.y1), ImVec2(r.x2, r.y2), bg, rad);
                dl->AddRect(ImVec2(r.x1, r.y1), ImVec2(r.x2, r.y2), bd, rad, 0, 1.15f * sc);
                podval_ui::drawTextCentered(dl, textF, 11.8f * sc, ImVec2(r.x1 + rw * 0.5f, r.y1 + rh * 0.5f), tc, txt, true);
            };

            int spdPre = g_speedPreset.load(std::memory_order_relaxed);
            const char* spdLbl = (spdPre == 1) ? "1.2x" : (spdPre == 2 ? "1.4x" : "1.0x");
            drawPillBtn(L.spdBtn,    spdLbl, false, spdPre > 0);
            drawPillBtn(L.camBtn,    camModeLabel(cMode), false, cMode == CAM_AUTO);
            drawPillBtn(L.cinemaBtn, cinBars ? "КИНО: ВКЛ" : "КИНО: ВЫКЛ", false, cinBars);
            drawPillBtn(L.stopBtn,   "СТОП", true, false);

            if (s_barAnim > 0.25f) {
                float ba = a * s_barAnim;
                float botTop = dispH - curBarH;
                float cx = dispW * 0.5f;

                const auto& sh = gp_drift_data::kShots[shIdx];
                const char* camSub = (phase == PHASE_LAUNCH)
                    ? "ВСТУПИТЕЛЬНЫЙ ОБЛЁТ • ПРОГРЕВ"
                    : (cMode == CAM_AUTO ? shotTypeRu(sh.type) : camModeLabel(cMode));

                char secLine[128];
                snprintf(secLine, sizeof(secLine), "%s   •   %s", sh.sectorName, camSub);
                podval_ui::drawTextCentered(dl, textF, 12.2f * sc, ImVec2(cx, botTop + curBarH * 0.36f),
                                            podval_ui::scaleAlpha(podval_ui::kWhite, ba * 0.92f), secLine, true);

                float pw = dispW * 0.38f;
                float ph = 4.0f * sc;
                float px1 = cx - pw * 0.5f;
                float py1 = botTop + curBarH * 0.70f;
                dl->AddRectFilled(ImVec2(px1, py1), ImVec2(px1 + pw, py1 + ph), IM_COL32(255, 255, 255, (int)(32.f * ba)), ph * 0.5f);
                if (prog > 0.002f) {
                    float fillW = fmaxf(ph, pw * prog);
                    dl->AddRectFilled(ImVec2(px1, py1), ImVec2(px1 + fillW, py1 + ph), scaleAlpha(pvAcc, ba * 0.95f), ph * 0.5f);
                }
            }
        }
    }

}
