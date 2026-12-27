#pragma once

#include "imgui.h"
#include "config.hpp"
#include "watermark.hpp"
#include "podval_style.hpp"
#include "manual_gearbox.hpp"
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <mutex>

namespace god_flight_hud {

    struct HitRect {
        float x1 = 0.f, y1 = 0.f, x2 = 0.f, y2 = 0.f;
    };

    inline bool hitPad(const HitRect& r, float x, float y, float pad = 6.0f) {
        if (r.x2 <= r.x1 || r.y2 <= r.y1) return false;
        return x >= (r.x1 - pad) && x <= (r.x2 + pad) && y >= (r.y1 - pad) && y <= (r.y2 + pad);
    }

    struct HudLayout {
        float dispW = 1920.f;
        float dispH = 1080.f;
        float sc = 1.f;
        float joyCx = 0.f, joyCy = 0.f, joyR = 86.f, knobR = 30.f;
        HitRect upRect{};
        HitRect downRect{};
        HitRect pillRect{};
        HitRect closeRect{};
    };

    inline std::mutex g_uiMutex;
    inline HudLayout  g_layout{};

    inline std::atomic<bool>  g_inMatch{false};
    inline std::atomic<float> g_joyX{0.0f};
    inline std::atomic<float> g_joyY{0.0f};
    inline std::atomic<bool>  g_joyActive{false};
    inline std::atomic<bool>  g_upPressed{false};
    inline std::atomic<bool>  g_downPressed{false};
    inline std::atomic<float> g_altMeters{0.0f};
    inline std::atomic<float> g_speedKmh{0.0f};

    inline int g_joyFid  = -1;
    inline int g_upFid   = -1;
    inline int g_downFid = -1;
    inline int g_clsFid  = -1;

    inline ImU32 withAlpha(ImU32 col, int alpha) {
        if (alpha < 0) alpha = 0;
        if (alpha > 255) alpha = 255;
        return (col & 0x00FFFFFFu) | ((ImU32)alpha << 24);
    }

    inline ImU32 scaleAlpha(ImU32 col, float factor) {
        int baseA = (int)((col >> 24) & 0xFF);
        return withAlpha(col, (int)roundf((float)baseA * factor));
    }

    inline float clampf(float v, float lo, float hi) {
        return v < lo ? lo : (v > hi ? hi : v);
    }

    inline void resetInputs() {
        g_joyX.store(0.0f, std::memory_order_relaxed);
        g_joyY.store(0.0f, std::memory_order_relaxed);
        g_joyActive.store(false, std::memory_order_relaxed);
        g_upPressed.store(false, std::memory_order_relaxed);
        g_downPressed.store(false, std::memory_order_relaxed);
        g_joyFid = g_upFid = g_downFid = g_clsFid = -1;
    }

    inline HudLayout computeLayout(float dispW, float dispH) {
        HudLayout L{};
        L.dispW = dispW;
        L.dispH = dispH;
        float sc = dispH / 1080.0f;
        if (sc < 0.72f) sc = 0.72f;
        if (sc > 1.45f) sc = 1.45f;
        L.sc = sc;

        L.joyR  = 116.f * sc;
        L.knobR = 40.f * sc;
        L.joyCx = 250.f * sc;
        L.joyCy = dispH - 195.f * sc;

        float btnW = 152.f * sc;
        float btnH = 104.f * sc;
        float gap  = 18.f * sc;
        float rx2  = dispW - 110.f * sc;
        float rx1  = rx2 - btnW;
        float dy2  = dispH - 76.f * sc;
        float dy1  = dy2 - btnH;
        float uy2  = dy1 - gap;
        float uy1  = uy2 - btnH;

        L.downRect = { rx1, dy1, rx2, dy2 };
        L.upRect   = { rx1, uy1, rx2, uy2 };

        float pillW = 310.f * sc;
        float pillH = 38.f * sc;
        float px1 = (dispW - pillW) * 0.5f;
        float py1 = 22.f * sc;
        L.pillRect  = { px1, py1, px1 + pillW, py1 + pillH };
        L.closeRect = { px1 + pillW - 36.f * sc, py1 + 4.f * sc, px1 + pillW - 4.f * sc, py1 + pillH - 4.f * sc };
        return L;
    }

    inline void pollTouches(bool menuVisible) {
        if (!opt_god_flight || !g_inMatch.load(std::memory_order_relaxed) || menuVisible) {
            resetInputs();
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

        int count = manual_gearbox::fn_Input_get_touchCount(nullptr);
        if (count < 0) count = 0;
        if (count > 10) count = 10;

        bool joyAlive = false;
        bool upAlive = false;
        bool downAlive = false;
        bool clsAlive = false;

        for (int i = 0; i < count; ++i) {
            manual_gearbox::UnityTouch t{};
            manual_gearbox::fn_Input_GetTouch_Injected(i, &t, nullptr);
            float ix = t.posX;
            float iy = L.dispH - t.posY;
            bool ended = (t.phase == 3 || t.phase == 4);

            if (t.fingerId == g_joyFid) {
                if (ended) {
                    g_joyFid = -1;
                } else {
                    joyAlive = true;
                    float dx = ix - L.joyCx;
                    float dy = iy - L.joyCy;
                    float dist = sqrtf(dx * dx + dy * dy);
                    float maxR = L.joyR;
                    if (dist > maxR && dist > 0.001f) {
                        dx = dx * (maxR / dist);
                        dy = dy * (maxR / dist);
                    }
                    g_joyX.store(clampf(dx / maxR, -1.f, 1.f), std::memory_order_relaxed);
                    g_joyY.store(clampf(-dy / maxR, -1.f, 1.f), std::memory_order_relaxed);
                    g_joyActive.store(true, std::memory_order_relaxed);
                }
                continue;
            }
            if (t.fingerId == g_upFid) {
                if (ended) g_upFid = -1;
                else { upAlive = true; g_upPressed.store(true, std::memory_order_relaxed); }
                continue;
            }
            if (t.fingerId == g_downFid) {
                if (ended) g_downFid = -1;
                else { downAlive = true; g_downPressed.store(true, std::memory_order_relaxed); }
                continue;
            }
            if (t.fingerId == g_clsFid) {
                if (ended) {
                    g_clsFid = -1;
                    if (hitPad(L.closeRect, ix, iy, 12.f * L.sc)) {
                        opt_god_flight = false;
                        resetInputs();
                        return;
                    }
                } else {
                    clsAlive = true;
                }
                continue;
            }

            if (t.phase == 0) {
                if (g_clsFid < 0 && hitPad(L.closeRect, ix, iy, 10.f * L.sc)) {
                    g_clsFid = t.fingerId;
                    clsAlive = true;
                    continue;
                }
                if (g_upFid < 0 && hitPad(L.upRect, ix, iy, 10.f * L.sc)) {
                    g_upFid = t.fingerId;
                    upAlive = true;
                    g_upPressed.store(true, std::memory_order_relaxed);
                    continue;
                }
                if (g_downFid < 0 && hitPad(L.downRect, ix, iy, 10.f * L.sc)) {
                    g_downFid = t.fingerId;
                    downAlive = true;
                    g_downPressed.store(true, std::memory_order_relaxed);
                    continue;
                }
                float dx = ix - L.joyCx;
                float dy = iy - L.joyCy;
                if (g_joyFid < 0 && (dx * dx + dy * dy <= (L.joyR * 1.45f) * (L.joyR * 1.45f))) {
                    g_joyFid = t.fingerId;
                    joyAlive = true;
                    float dist = sqrtf(dx * dx + dy * dy);
                    float maxR = L.joyR;
                    if (dist > maxR && dist > 0.001f) {
                        dx = dx * (maxR / dist);
                        dy = dy * (maxR / dist);
                    }
                    g_joyX.store(clampf(dx / maxR, -1.f, 1.f), std::memory_order_relaxed);
                    g_joyY.store(clampf(-dy / maxR, -1.f, 1.f), std::memory_order_relaxed);
                    g_joyActive.store(true, std::memory_order_relaxed);
                    continue;
                }
            }
        }

        if (!joyAlive) {
            g_joyFid = -1;
            g_joyX.store(0.0f, std::memory_order_relaxed);
            g_joyY.store(0.0f, std::memory_order_relaxed);
            g_joyActive.store(false, std::memory_order_relaxed);
        }
        if (!upAlive) {
            g_upFid = -1;
            g_upPressed.store(false, std::memory_order_relaxed);
        }
        if (!downAlive) {
            g_downFid = -1;
            g_downPressed.store(false, std::memory_order_relaxed);
        }
        if (!clsAlive) {
            g_clsFid = -1;
        }
    }

    inline void render(bool menuVisible) {
        static float s_alpha = 0.0f;
        bool wantShow = opt_god_flight && g_inMatch.load(std::memory_order_relaxed) && !menuVisible;

        ImGuiIO& io = ImGui::GetIO();
        float dt = (io.DeltaTime > 0.0005f && io.DeltaTime < 0.1f) ? io.DeltaTime : 0.016f;
        float target = wantShow ? 1.0f : 0.0f;
        s_alpha += (target - s_alpha) * fminf(1.0f, dt * 11.0f);
        if (s_alpha < 0.015f) return;

        float dispW = io.DisplaySize.x;
        float dispH = io.DisplaySize.y;
        if (dispW <= 1.f || dispH <= 1.f) return;

        HudLayout L = computeLayout(dispW, dispH);
        {
            std::lock_guard<std::mutex> lk(g_uiMutex);
            g_layout = L;
        }

        ImDrawList* dl = ImGui::GetForegroundDrawList();
        if (!dl) return;
        ImFont* textF = watermark::espFont ? watermark::espFont : ImGui::GetFont();
        if (!textF) return;

        float sc = L.sc;
        float a = s_alpha;
        ThemeColors theme = get_current_theme();
        ImU32 pvAcc  = podval_ui::activeAccentCol(theme, a);
        ImU32 pvKnob = podval_ui::accentKnobCol(theme, a);
        ImU32 whiteA = podval_ui::scaleAlpha(podval_ui::kWhite, a);
        ImU32 greyA  = podval_ui::scaleAlpha(podval_ui::kGrey, a);

        {
            const HitRect& pr = L.pillRect;
            float pw = pr.x2 - pr.x1;
            float ph = pr.y2 - pr.y1;
            podval_ui::drawSurface(dl, pr.x1, pr.y1, pw, ph, ph * 0.5f, a, sc,  true,  true);

            float dotX = pr.x1 + 18.f * sc;
            float midY = pr.y1 + ph * 0.5f;
            dl->AddCircleFilled(ImVec2(dotX, midY), 5.5f * sc, scaleAlpha(pvAcc, 0.28f), 16);
            dl->AddCircleFilled(ImVec2(dotX, midY), 3.0f * sc, pvAcc, 16);

            char teleBuf[96];
            float alt = g_altMeters.load(std::memory_order_relaxed);
            int spd = (int)roundf(g_speedKmh.load(std::memory_order_relaxed));
            snprintf(teleBuf, sizeof(teleBuf), "ПОЛЁТ БОГА  •  %.1fм  •  %d км/ч", alt, spd);
            float fs = 13.f * sc;
            ImVec2 tsz = textF->CalcTextSizeA(fs, FLT_MAX, 0.f, teleBuf);
            podval_ui::drawTextEx(dl, textF, fs, ImVec2(pr.x1 + 30.f * sc, midY - tsz.y * 0.5f), whiteA, teleBuf, true);

            const HitRect& cr = L.closeRect;
            float crCx = (cr.x1 + cr.x2) * 0.5f;
            float crCy = (cr.y1 + cr.y2) * 0.5f;
            float crR  = (cr.x2 - cr.x1) * 0.44f;
            dl->AddCircleFilled(ImVec2(crCx, crCy), crR, IM_COL32(255, 88, 96, (int)(52.f * a)), 20);
            dl->AddCircle(ImVec2(crCx, crCy), crR, IM_COL32(255, 110, 118, (int)(130.f * a)), 20, 1.2f);
            float xOff = 4.2f * sc;
            ImU32 xCol = IM_COL32(255, 220, 222, (int)(245.f * a));
            dl->AddLine(ImVec2(crCx - xOff, crCy - xOff), ImVec2(crCx + xOff, crCy + xOff), xCol, 1.8f * sc);
            dl->AddLine(ImVec2(crCx + xOff, crCy - xOff), ImVec2(crCx - xOff, crCy + xOff), xCol, 1.8f * sc);
        }

        {
            float cx = L.joyCx, cy = L.joyCy, r = L.joyR;
            bool act = g_joyActive.load(std::memory_order_relaxed);
            float jx = g_joyX.load(std::memory_order_relaxed);
            float jy = g_joyY.load(std::memory_order_relaxed);

            dl->AddCircleFilled(ImVec2(cx, cy), r, IM_COL32(14, 15, 20, (int)(168.f * a)), 48);
            dl->AddCircleFilled(ImVec2(cx, cy), r * 0.62f, IM_COL32(255, 255, 255, (int)((act ? 16.f : 9.f) * a)), 40);
            dl->AddCircle(ImVec2(cx, cy), r, act ? scaleAlpha(pvAcc, 0.72f) : IM_COL32(255, 255, 255, (int)(44.f * a)), 48, 1.6f * sc);
            dl->AddCircle(ImVec2(cx, cy), r * 0.62f, IM_COL32(255, 255, 255, (int)(22.f * a)), 40, 1.0f * sc);

            float tDist = r * 0.80f;
            float tSz = 5.0f * sc;
            ImU32 tickCol = IM_COL32(255, 255, 255, (int)(85.f * a));

            dl->AddTriangleFilled(ImVec2(cx, cy - tDist - tSz), ImVec2(cx - tSz, cy - tDist + tSz * 0.4f), ImVec2(cx + tSz, cy - tDist + tSz * 0.4f), tickCol);

            dl->AddTriangleFilled(ImVec2(cx, cy + tDist + tSz), ImVec2(cx - tSz, cy + tDist - tSz * 0.4f), ImVec2(cx + tSz, cy + tDist - tSz * 0.4f), tickCol);

            dl->AddTriangleFilled(ImVec2(cx - tDist - tSz, cy), ImVec2(cx - tDist + tSz * 0.4f, cy - tSz), ImVec2(cx - tDist + tSz * 0.4f, cy + tSz), tickCol);

            dl->AddTriangleFilled(ImVec2(cx + tDist + tSz, cy), ImVec2(cx + tDist - tSz * 0.4f, cy - tSz), ImVec2(cx + tDist - tSz * 0.4f, cy + tSz), tickCol);

            float kx = cx + jx * (r - L.knobR * 0.55f);
            float ky = cy - jy * (r - L.knobR * 0.55f);
            if (act) {
                dl->AddLine(ImVec2(cx, cy), ImVec2(kx, ky), scaleAlpha(pvAcc, 0.50f), 3.0f * sc);
                dl->AddCircleFilled(ImVec2(kx, ky), L.knobR * 1.22f, scaleAlpha(pvAcc, 0.22f), 32);
            }
            dl->AddCircleFilled(ImVec2(kx, ky), L.knobR, act ? pvAcc : IM_COL32(235, 238, 246, (int)(210.f * a)), 32);
            dl->AddCircle(ImVec2(kx, ky), L.knobR, IM_COL32(255, 255, 255, (int)(110.f * a)), 32, 1.4f * sc);
            dl->AddCircleFilled(ImVec2(kx, ky), L.knobR * 0.34f, act ? pvKnob : IM_COL32(24, 26, 32, (int)(180.f * a)), 20);
        }

        auto drawAltBtn = [&](const HitRect& br, bool isUp, bool pressed) {
            float bw = br.x2 - br.x1;
            float bh = br.y2 - br.y1;
            float rad = 18.f * sc;
            if (pressed) {
                dl->AddRectFilled(ImVec2(br.x1, br.y1), ImVec2(br.x2, br.y2), scaleAlpha(pvAcc, 0.94f), rad);
                dl->AddRect(ImVec2(br.x1, br.y1), ImVec2(br.x2, br.y2), IM_COL32(255, 255, 255, (int)(150.f * a)), rad, 0, 1.4f * sc);
            } else {
                podval_ui::drawSurface(dl, br.x1, br.y1, bw, bh, rad, a, sc,  true,  true);
            }

            float midX = (br.x1 + br.x2) * 0.5f;
            float triY = br.y1 + bh * 0.36f;
            float tw = 11.f * sc, th = 9.f * sc;
            ImU32 icCol = pressed ? pvKnob : whiteA;
            if (isUp) {
                dl->AddTriangleFilled(ImVec2(midX, triY - th), ImVec2(midX - tw, triY + th * 0.65f), ImVec2(midX + tw, triY + th * 0.65f), icCol);
            } else {
                dl->AddTriangleFilled(ImVec2(midX, triY + th), ImVec2(midX - tw, triY - th * 0.65f), ImVec2(midX + tw, triY - th * 0.65f), icCol);
            }

            const char* lbl = isUp ? "ВВЕРХ" : "ВНИЗ";
            podval_ui::drawTextCentered(dl, textF, 12.5f * sc, ImVec2(midX, br.y1 + bh * 0.72f), pressed ? pvKnob : greyA, lbl, true);
        };

        drawAltBtn(L.upRect,   true,  g_upPressed.load(std::memory_order_relaxed));
        drawAltBtn(L.downRect, false, g_downPressed.load(std::memory_order_relaxed));
    }

}
