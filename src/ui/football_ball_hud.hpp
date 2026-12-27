#pragma once

#include "imgui.h"
#include "config.hpp"
#include "watermark.hpp"
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <mutex>

namespace football_ball_hud {

    struct HitRect {
        float x1 = 0.f, y1 = 0.f, x2 = 0.f, y2 = 0.f;
    };

    inline bool hitPad(const HitRect& r, float x, float y, float pad = 4.0f) {
        if (r.x2 <= r.x1 || r.y2 <= r.y1) return false;
        return x >= (r.x1 - pad) && x <= (r.x2 + pad) && y >= (r.y1 - pad) && y <= (r.y2 + pad);
    }

    struct HudLayout {
        float dispW = 1920.0f;
        float dispH = 1080.0f;
        float sc = 1.0f;

        HitRect btnRect{};

        bool    ctrlVisible = false;
        float   joyCx = 0.f, joyCy = 0.f, joyR = 76.f, knobR = 26.f;
        HitRect joyHandleRect{};
        HitRect kickRect{};
        HitRect hopRect{};

        HitRect pipRect{};
        HitRect pipViewRect{};
        HitRect pipLockRect{};
        HitRect pipCloseRect{};
    };

    inline std::mutex g_uiMutex;
    inline HudLayout  g_layout{};

    inline std::atomic<bool>  g_inFootball{false};
    inline std::atomic<bool>  g_capturingTouch{false};
    inline std::atomic<int>   g_activeTouchFid0{-1};
    inline std::atomic<int>   g_activeTouchFid1{-1};

    inline std::atomic<bool>  g_pendingKick{false};
    inline std::atomic<bool>  g_pendingHop{false};

    inline std::atomic<float> g_joyX{0.0f};
    inline std::atomic<float> g_joyY{0.0f};
    inline std::atomic<bool>  g_joyTouching{false};
    inline std::atomic<bool>  g_joyDragging{false};
    inline std::atomic<bool>  g_btnPressed{false};
    inline std::atomic<bool>  g_kickPressed{false};
    inline std::atomic<bool>  g_hopPressed{false};
    inline std::atomic<bool>  g_pipDragging{false};

    inline std::atomic<float> g_ballSpeedKmh{0.0f};
    inline std::atomic<float> g_camYawDeg{0.0f};
    inline std::atomic<bool>  g_isOwner{false};

    inline std::atomic<bool>  g_pipValid{false};
    inline std::atomic<float> g_pipNormX{0.78f};
    inline std::atomic<float> g_pipNormY{0.70f};
    inline std::atomic<float> g_pipNormW{0.18f};
    inline std::atomic<float> g_pipNormH{0.18f};

    inline bool ownsFingerId(int fid) {
        if (fid < 0) return false;
        return g_activeTouchFid0.load(std::memory_order_relaxed) == fid ||
               g_activeTouchFid1.load(std::memory_order_relaxed) == fid;
    }

    inline bool isPointInHud(float ix, float iy) {
        if (!opt_ball_hud_visible || !g_inFootball.load(std::memory_order_relaxed)) return false;
        std::lock_guard<std::mutex> lk(g_uiMutex);
        const HudLayout& L = g_layout;
        if (hitPad(L.btnRect, ix, iy, 8.0f)) return true;
        if (!L.ctrlVisible) return false;
        if (hitPad(L.joyHandleRect, ix, iy, 8.0f)) return true;
        if (hitPad(L.kickRect, ix, iy, 8.0f)) return true;
        if (hitPad(L.hopRect, ix, iy, 8.0f)) return true;
        if (hitPad(L.pipRect, ix, iy, 6.0f)) return true;
        float dx = ix - L.joyCx, dy = iy - L.joyCy;
        if (dx * dx + dy * dy <= (L.joyR * 1.28f) * (L.joyR * 1.28f)) return true;
        return false;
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

    inline float clampf(float v, float lo, float hi) {
        return v < lo ? lo : (v > hi ? hi : v);
    }

    inline HudLayout computeLayoutLocked(float dispW, float dispH, bool ctrlVisible) {
        HudLayout L{};
        L.dispW = dispW;
        L.dispH = dispH;
        float sc = dispH / 1080.0f;
        if (sc < 0.72f) sc = 0.72f;
        if (sc > 1.45f) sc = 1.45f;
        L.sc = sc;
        L.ctrlVisible = ctrlVisible;

        if (btn_reset_ball_hud) {
            btn_reset_ball_hud = false;
            opt_ball_btn_x = -1.0f;
            opt_ball_btn_y = -1.0f;
            opt_ball_joy_x = -1.0f;
            opt_ball_joy_y = -1.0f;
            opt_ball_pip_x = -1.0f;
            opt_ball_pip_y = -1.0f;
            saveConfig();
        }

        const float margin = 8.0f * sc;

        const float btnW = 164.0f * sc;
        const float btnH = 40.0f * sc;
        float bx = (opt_ball_btn_x >= 0.0f) ? opt_ball_btn_x : (28.0f * sc);
        float by = (opt_ball_btn_y >= 0.0f) ? opt_ball_btn_y : (dispH * 0.19f);
        bx = clampf(bx, margin, std::max(margin, dispW - btnW - margin));
        by = clampf(by, margin, std::max(margin, dispH - btnH - margin));
        L.btnRect = { bx, by, bx + btnW, by + btnH };

        if (!ctrlVisible) {
            return L;
        }

        L.joyR  = 74.0f * sc;
        L.knobR = 25.0f * sc;
        const float actGap = 14.0f * sc;
        const float actW   = 74.0f * sc;
        const float actH   = 36.0f * sc;
        const float hndW   = 96.0f * sc;
        const float hndH   = 22.0f * sc;
        const float hndGap = 6.0f * sc;

        float jcx = (opt_ball_joy_x >= 0.0f) ? opt_ball_joy_x : (144.0f * sc);
        float jcy = (opt_ball_joy_y >= 0.0f) ? opt_ball_joy_y : (dispH * 0.40f);
        jcx = clampf(jcx, L.joyR + margin, std::max(L.joyR + margin, dispW - L.joyR - actGap - actW - margin));
        jcy = clampf(jcy, L.joyR + hndH + hndGap + margin, std::max(L.joyR + hndH + hndGap + margin, dispH - L.joyR - margin));
        L.joyCx = jcx;
        L.joyCy = jcy;

        L.joyHandleRect = {
            jcx - hndW * 0.5f,
            jcy - L.joyR - hndGap - hndH,
            jcx + hndW * 0.5f,
            jcy - L.joyR - hndGap
        };

        float ax = jcx + L.joyR + actGap;
        L.kickRect = { ax, jcy - actH - 5.0f * sc, ax + actW, jcy - 5.0f * sc };
        L.hopRect  = { ax, jcy + 5.0f * sc,        ax + actW, jcy + actH + 5.0f * sc };

        float psc = clampf(opt_ball_pip_scale, 0.70f, 1.50f);
        float pipW  = 336.0f * sc * psc;
        float hdrH  = 30.0f * sc;
        float viewH = 190.0f * sc * psc;
        float pad   = 2.0f * sc;
        if (pipW > dispW * 0.46f) {
            float k = (dispW * 0.46f) / pipW;
            pipW  *= k;
            viewH *= k;
        }
        float pipH = hdrH + viewH + pad;

        float px = (opt_ball_pip_x >= 0.0f) ? opt_ball_pip_x : (dispW - pipW - 24.0f * sc);
        float py = (opt_ball_pip_y >= 0.0f) ? opt_ball_pip_y : (116.0f * sc);
        px = clampf(px, margin, std::max(margin, dispW - pipW - margin));
        py = clampf(py, margin, std::max(margin, dispH - pipH - margin));

        L.pipRect = { px, py, px + pipW, py + pipH };
        L.pipViewRect = { px + pad, py + hdrH, px + pipW - pad, py + hdrH + viewH };

        float closeW = 26.0f * sc;
        float closeH = 22.0f * sc;
        float ctrlY1 = py + (hdrH - closeH) * 0.5f;
        L.pipCloseRect = { px + pipW - 6.0f * sc - closeW, ctrlY1, px + pipW - 6.0f * sc, ctrlY1 + closeH };
        L.pipLockRect  = { L.pipCloseRect.x1 - 5.0f * sc - closeW, ctrlY1, L.pipCloseRect.x1 - 5.0f * sc, ctrlY1 + closeH };

        return L;
    }

    inline void drawSoccerBallIcon(ImDrawList* dl, float cx, float cy, float r,
                                   ImU32 ballCol, ImU32 seamCol, ImU32 ringCol) {
        dl->AddCircleFilled(ImVec2(cx, cy), r, ballCol, 20);

        ImVec2 pts[5];
        float pr = r * 0.42f;
        for (int i = 0; i < 5; i++) {
            float a = -1.5707963f + (float)i * 1.25663706f;
            pts[i] = ImVec2(cx + cosf(a) * pr, cy + sinf(a) * pr);
        }
        dl->AddConvexPolyFilled(pts, 5, seamCol);

        for (int i = 0; i < 5; i++) {
            float a = -1.5707963f + (float)i * 1.25663706f;
            dl->AddLine(pts[i], ImVec2(cx + cosf(a) * (r * 0.94f), cy + sinf(a) * (r * 0.94f)),
                        seamCol, std::max(1.0f, r * 0.13f));
        }
        dl->AddCircle(ImVec2(cx, cy), r, ringCol, 20, std::max(1.1f, r * 0.14f));
    }

    inline void drawGripDots(ImDrawList* dl, float cx, float cy, float sc, ImU32 col) {
        float dx = 4.2f * sc;
        float dy = 4.2f * sc;
        float dotR = 1.5f * sc;
        for (int c = -1; c <= 0; c++) {
            for (int r = -1; r <= 1; r++) {
                dl->AddCircleFilled(ImVec2(cx + (c + 0.5f) * dx, cy + r * dy), dotR, col, 8);
            }
        }
    }

    inline void render() {
        static float s_hudAlpha  = 0.0f;
        static float s_ctrlAlpha = 0.0f;

        ImGuiIO& io = ImGui::GetIO();
        float dt = io.DeltaTime;
        if (dt <= 0.0f || dt > 0.25f) dt = 0.016f;
        float kStep = std::min(1.0f, dt * 14.0f);

        bool menuBlocking = menu::visible || g_show_version_dialog || g_show_key_dialog || g_show_token_dialog;
        bool inFootball = g_inFootball.load(std::memory_order_relaxed) && opt_ball_hud_visible && !opt_drone_enabled;
        bool showHud = inFootball && !menuBlocking;
        bool showCtrl = showHud && opt_ball_ctrl_active;

        s_hudAlpha  += ((showHud  ? 1.0f : 0.0f) - s_hudAlpha)  * kStep;
        s_ctrlAlpha += ((showCtrl ? 1.0f : 0.0f) - s_ctrlAlpha) * kStep;

        float dispW = io.DisplaySize.x;
        float dispH = io.DisplaySize.y;
        if (dispW <= 1.0f || dispH <= 1.0f) {
            g_pipValid.store(false, std::memory_order_relaxed);
            return;
        }

        HudLayout L{};
        {
            std::lock_guard<std::mutex> lk(g_uiMutex);
            L = computeLayoutLocked(dispW, dispH, showCtrl);
            g_layout = L;
        }

        if (showCtrl) {
            float vx = L.pipViewRect.x1;
            float vy = L.pipViewRect.y1;
            float vw = L.pipViewRect.x2 - L.pipViewRect.x1;
            float vh = L.pipViewRect.y2 - L.pipViewRect.y1;
            float nx = clampf(vx / dispW, 0.005f, 0.95f);
            float ny = clampf(1.0f - (vy + vh) / dispH, 0.005f, 0.95f);
            float nw = clampf(vw / dispW, 0.04f, 0.99f - nx);
            float nh = clampf(vh / dispH, 0.04f, 0.99f - ny);
            g_pipNormX.store(nx, std::memory_order_relaxed);
            g_pipNormY.store(ny, std::memory_order_relaxed);
            g_pipNormW.store(nw, std::memory_order_relaxed);
            g_pipNormH.store(nh, std::memory_order_relaxed);
            g_pipValid.store(true, std::memory_order_release);
        } else {
            g_pipValid.store(false, std::memory_order_release);
        }

        if (s_hudAlpha < 0.02f) return;

        ImDrawList* dl = ImGui::GetForegroundDrawList();
        if (!dl) return;

        ImFont* textF = watermark::espFont ? watermark::espFont : ImGui::GetFont();
        if (!textF) return;

        float sc = L.sc;
        ThemeColors theme = get_current_theme();
        ImU32 pvAcc  = podval_ui::activeAccentCol(theme, 1.0f);
        ImU32 pvKnob = podval_ui::accentKnobCol(theme, 1.0f);

        ImU32 surfaceCol = IM_COL32(13, 13, 16, 230);
        ImU32 cardCol    = IM_COL32(22, 22, 26, 224);
        ImU32 borderCol  = IM_COL32(255, 255, 255, 42);
        ImU32 greenCol   = IM_COL32(80, 232, 145, 255);
        ImU32 amberCol   = IM_COL32(255, 200, 75, 255);
        ImU32 dangerCol  = IM_COL32(255, 92, 96, 255);

        {
            const HitRect& br = L.btnRect;
            float bh = br.y2 - br.y1;
            float rad = 14.f * sc;
            bool btnDown = g_btnPressed.load(std::memory_order_relaxed);
            bool active  = opt_ball_ctrl_active;

            if (active || btnDown) {
                dl->AddRectFilled(ImVec2(br.x1, br.y1), ImVec2(br.x2, br.y2), scaleAlpha(pvAcc, (btnDown ? 1.0f : 0.94f) * s_hudAlpha), rad);
            } else {
                podval_ui::drawSurface(dl, br.x1, br.y1, br.x2 - br.x1, bh, rad, s_hudAlpha, sc,  true,  true);
            }

            float ballX = br.x1 + 20.0f * sc;
            float ballY = br.y1 + bh * 0.5f;
            drawSoccerBallIcon(dl, ballX, ballY, 10.5f * sc,
                               scaleAlpha(IM_COL32(246, 248, 252, 255), s_hudAlpha),
                               scaleAlpha(IM_COL32(20, 20, 24, 255), s_hudAlpha),
                               active ? scaleAlpha(pvKnob, s_hudAlpha) : scaleAlpha(borderCol, s_hudAlpha));

            const char* label = active ? "МЯЧ · ВКЛ" : "МЯЧ · ВЫКЛ";
            float fs = 14.5f * sc;
            ImVec2 tSz = textF->CalcTextSizeA(fs, FLT_MAX, 0.0f, label);
            podval_ui::drawTextEx(dl, textF, fs, ImVec2(br.x1 + 38.0f * sc, ballY - tSz.y * 0.5f),
                                  scaleAlpha((active || btnDown) ? pvKnob : podval_ui::kWhite, s_hudAlpha), label, true);

            drawGripDots(dl, br.x2 - 16.0f * sc, ballY, sc * 0.85f,
                         scaleAlpha((active || btnDown) ? pvKnob : podval_ui::kGrey, 0.78f * s_hudAlpha));
        }

        if (s_ctrlAlpha < 0.02f) return;

        {
            float jx = g_joyX.load(std::memory_order_relaxed);
            float jy = g_joyY.load(std::memory_order_relaxed);
            bool jDown = g_joyTouching.load(std::memory_order_relaxed);
            bool jDrag = g_joyDragging.load(std::memory_order_relaxed);

            const HitRect& hr = L.joyHandleRect;
            float hRad = (hr.y2 - hr.y1) * 0.5f;
            dl->AddRectFilled(ImVec2(hr.x1, hr.y1), ImVec2(hr.x2, hr.y2),
                              scaleAlpha(surfaceCol, 0.90f * s_ctrlAlpha), hRad);
            dl->AddRect(ImVec2(hr.x1, hr.y1), ImVec2(hr.x2, hr.y2),
                        scaleAlpha(jDrag ? theme.accent : borderCol, s_ctrlAlpha), hRad, 0, jDrag ? 1.4f * sc : 1.0f);
            float hMidY = (hr.y1 + hr.y2) * 0.5f;
            drawGripDots(dl, hr.x1 + 14.0f * sc, hMidY, sc * 0.75f, scaleAlpha(theme.subText, 0.85f * s_ctrlAlpha));
            const char* hTxt = "ДЖОЙСТИК";
            float hFs = 11.5f * sc;
            ImVec2 hSz = textF->CalcTextSizeA(hFs, FLT_MAX, 0.0f, hTxt);
            dl->AddText(textF, hFs, ImVec2(hr.x1 + 26.0f * sc, hMidY - hSz.y * 0.5f),
                        scaleAlpha(theme.subText, s_ctrlAlpha), hTxt);

            float jcx = L.joyCx, jcy = L.joyCy, jr = L.joyR;
            dl->AddCircleFilled(ImVec2(jcx, jcy), jr,
                                scaleAlpha(surfaceCol, 0.78f * s_ctrlAlpha), 48);
            dl->AddCircle(ImVec2(jcx, jcy), jr * 0.50f,
                          scaleAlpha(borderCol, 0.55f * s_ctrlAlpha), 36, 1.0f);
            dl->AddCircle(ImVec2(jcx, jcy), jr,
                          scaleAlpha(jDown ? pvAcc : borderCol, jDown ? 0.90f * s_ctrlAlpha : 0.75f * s_ctrlAlpha),
                          48, jDown ? 1.8f * sc : 1.1f * sc);

            float chevY = jcy - jr + 11.0f * sc;
            float chw = 7.0f * sc, chh = 4.5f * sc;
            ImU32 chevCol = scaleAlpha(pvAcc, 0.80f * s_ctrlAlpha);
            dl->AddLine(ImVec2(jcx - chw, chevY + chh), ImVec2(jcx, chevY), chevCol, 1.8f * sc);
            dl->AddLine(ImVec2(jcx, chevY), ImVec2(jcx + chw, chevY + chh), chevCol, 1.8f * sc);

            float kx = jcx + jx * (jr - L.knobR * 0.35f);
            float ky = jcy - jy * (jr - L.knobR * 0.35f);
            if (jDown || fabsf(jx) > 0.05f || fabsf(jy) > 0.05f) {
                dl->AddLine(ImVec2(jcx, jcy), ImVec2(kx, ky), scaleAlpha(pvAcc, 0.40f * s_ctrlAlpha), 3.5f * sc);
            }
            dl->AddCircleFilled(ImVec2(kx, ky), L.knobR,
                                scaleAlpha(jDown ? pvAcc : cardCol, s_ctrlAlpha), 32);
            dl->AddCircle(ImVec2(kx, ky), L.knobR,
                          scaleAlpha(jDown ? IM_COL32(255, 255, 255, 240) : borderCol, s_ctrlAlpha), 32, 1.4f * sc);
            drawSoccerBallIcon(dl, kx, ky, L.knobR * 0.46f,
                               scaleAlpha(IM_COL32(246, 248, 252, 230), s_ctrlAlpha),
                               scaleAlpha(IM_COL32(22, 22, 26, 230), s_ctrlAlpha),
                               scaleAlpha(pvAcc, 0.75f * s_ctrlAlpha));

            auto drawActionPill = [&](const HitRect& r, const char* txt, bool pressed, ImU32  ) {
                float rRad = 12.0f * sc;
                if (pressed) {
                    dl->AddRectFilled(ImVec2(r.x1, r.y1), ImVec2(r.x2, r.y2), scaleAlpha(pvAcc, s_ctrlAlpha), rRad);
                } else {
                    podval_ui::drawSurface(dl, r.x1, r.y1, r.x2 - r.x1, r.y2 - r.y1, rRad, s_ctrlAlpha, sc,  true,  true);
                }
                podval_ui::drawTextCentered(dl, textF, 13.0f * sc, ImVec2((r.x1 + r.x2) * 0.5f, (r.y1 + r.y2) * 0.5f),
                                            scaleAlpha(pressed ? pvKnob : podval_ui::kWhite, s_ctrlAlpha), txt, true);
            };
            drawActionPill(L.kickRect, "УДАР", g_kickPressed.load(std::memory_order_relaxed), theme.accent);
            drawActionPill(L.hopRect,  "ПРЫГ", g_hopPressed.load(std::memory_order_relaxed),  amberCol);
        }

        {
            const HitRect& pr = L.pipRect;
            const HitRect& vr = L.pipViewRect;
            float hdrH = vr.y1 - pr.y1;
            float rad  = 10.0f * sc;
            bool pDrag = g_pipDragging.load(std::memory_order_relaxed);
            bool owner = g_isOwner.load(std::memory_order_relaxed);
            float spd  = g_ballSpeedKmh.load(std::memory_order_relaxed);

            dl->AddRectFilled(ImVec2(pr.x1, pr.y1), ImVec2(pr.x2, vr.y1),
                              scaleAlpha(surfaceCol, 0.94f * s_ctrlAlpha), rad, ImDrawFlags_RoundCornersTop);

            float frameW = 2.5f * sc;

            dl->AddRectFilled(ImVec2(pr.x1, vr.y1), ImVec2(vr.x1 + 0.5f, pr.y2), scaleAlpha(surfaceCol, 0.94f * s_ctrlAlpha));
            dl->AddRectFilled(ImVec2(vr.x2 - 0.5f, vr.y1), ImVec2(pr.x2, pr.y2), scaleAlpha(surfaceCol, 0.94f * s_ctrlAlpha));
            dl->AddRectFilled(ImVec2(pr.x1, vr.y2 - 0.5f), ImVec2(pr.x2, pr.y2), scaleAlpha(surfaceCol, 0.94f * s_ctrlAlpha),
                              3.0f * sc, ImDrawFlags_RoundCornersBottom);

            dl->AddLine(ImVec2(pr.x1, vr.y1), ImVec2(pr.x2, vr.y1),
                        scaleAlpha(pDrag ? theme.accent : borderCol, s_ctrlAlpha), 1.1f * sc);
            dl->AddRect(ImVec2(pr.x1, pr.y1), ImVec2(pr.x2, pr.y2),
                        scaleAlpha(pDrag ? theme.accent : borderCol, s_ctrlAlpha), 4.0f * sc, 0, frameW);

            float vw = vr.x2 - vr.x1, vh = vr.y2 - vr.y1;
            float bArm = std::min(vw, vh) * 0.085f;
            float bPad = 7.0f * sc;
            ImU32 bCol = scaleAlpha(theme.accent, 0.65f * s_ctrlAlpha);
            float bTh = 1.6f * sc;
            auto drawCorner = [&](float cx, float cy, float dx, float dy) {
                dl->AddLine(ImVec2(cx, cy), ImVec2(cx + dx, cy), bCol, bTh);
                dl->AddLine(ImVec2(cx, cy), ImVec2(cx, cy + dy), bCol, bTh);
            };
            drawCorner(vr.x1 + bPad, vr.y1 + bPad,  bArm,  bArm);
            drawCorner(vr.x2 - bPad, vr.y1 + bPad, -bArm,  bArm);
            drawCorner(vr.x1 + bPad, vr.y2 - bPad,  bArm, -bArm);
            drawCorner(vr.x2 - bPad, vr.y2 - bPad, -bArm, -bArm);

            float hMidY = pr.y1 + hdrH * 0.5f;
            drawGripDots(dl, pr.x1 + 12.0f * sc, hMidY, sc * 0.78f, scaleAlpha(theme.subText, 0.85f * s_ctrlAlpha));
            drawSoccerBallIcon(dl, pr.x1 + 27.0f * sc, hMidY, 7.2f * sc,
                               scaleAlpha(IM_COL32(246, 248, 252, 255), s_ctrlAlpha),
                               scaleAlpha(IM_COL32(28, 32, 42, 255), s_ctrlAlpha),
                               scaleAlpha(theme.accent, s_ctrlAlpha));

            char pipHdr[64];
            snprintf(pipHdr, sizeof(pipHdr), "КАМЕРА · %d км/ч", (int)roundf(spd));
            float hFs = 12.5f * sc;
            ImVec2 hTs = textF->CalcTextSizeA(hFs, FLT_MAX, 0.0f, pipHdr);
            dl->AddText(textF, hFs, ImVec2(pr.x1 + 40.0f * sc, hMidY - hTs.y * 0.5f),
                        scaleAlpha(theme.mainText, s_ctrlAlpha), pipHdr);

            float stX = pr.x1 + 46.0f * sc + hTs.x;
            ImU32 stCol = owner ? greenCol : amberCol;
            if (stX + 44.0f * sc < L.pipLockRect.x1) {
                dl->AddCircleFilled(ImVec2(stX + 4.0f * sc, hMidY), 3.5f * sc, scaleAlpha(stCol, s_ctrlAlpha), 12);
                const char* stTxt = owner ? "МОЙ" : "СЕТЬ";
                ImVec2 stSz = textF->CalcTextSizeA(11.0f * sc, FLT_MAX, 0.0f, stTxt);
                dl->AddText(textF, 11.0f * sc, ImVec2(stX + 11.0f * sc, hMidY - stSz.y * 0.5f),
                            scaleAlpha(stCol, s_ctrlAlpha), stTxt);
            }

            {
                const HitRect& lr = L.pipLockRect;
                bool locked = opt_ball_hold_owner;
                dl->AddRectFilled(ImVec2(lr.x1, lr.y1), ImVec2(lr.x2, lr.y2),
                                  scaleAlpha(locked ? greenCol : borderCol, locked ? 0.25f * s_ctrlAlpha : 0.45f * s_ctrlAlpha),
                                  6.0f * sc);

                float lx = (lr.x1 + lr.x2) * 0.5f;
                float ly = (lr.y1 + lr.y2) * 0.5f;
                ImU32 lc = scaleAlpha(locked ? greenCol : theme.subText, s_ctrlAlpha);
                float lw = 9.0f * sc, lh = 7.0f * sc;
                dl->AddRectFilled(ImVec2(lx - lw * 0.5f, ly - 0.5f * sc), ImVec2(lx + lw * 0.5f, ly + lh), lc, 1.8f * sc);
                dl->PathClear();
                if (locked) {
                    dl->PathArcTo(ImVec2(lx, ly - 0.5f * sc), 3.3f * sc, 3.14159f, 6.28318f, 10);
                } else {
                    dl->PathArcTo(ImVec2(lx + 1.5f * sc, ly - 2.0f * sc), 3.3f * sc, 3.14159f, 5.5f, 10);
                }
                dl->PathStroke(lc, 0, 1.6f * sc);
            }

            {
                const HitRect& cr = L.pipCloseRect;
                dl->AddRectFilled(ImVec2(cr.x1, cr.y1), ImVec2(cr.x2, cr.y2),
                                  scaleAlpha(dangerCol, 0.22f * s_ctrlAlpha), 6.0f * sc);
                float cx = (cr.x1 + cr.x2) * 0.5f;
                float cy = (cr.y1 + cr.y2) * 0.5f;
                float d  = 4.2f * sc;
                ImU32 xCol = scaleAlpha(dangerCol, s_ctrlAlpha);
                dl->AddLine(ImVec2(cx - d, cy - d), ImVec2(cx + d, cy + d), xCol, 1.8f * sc);
                dl->AddLine(ImVec2(cx + d, cy - d), ImVec2(cx - d, cy + d), xCol, 1.8f * sc);
            }
        }
    }

}
