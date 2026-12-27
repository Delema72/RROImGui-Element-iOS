#pragma once

#include "imgui.h"
#include "config.hpp"
#include "watermark.hpp"
#include "auth_guard.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>

namespace telekinesis_hud {

    inline ImU32 withAlpha(ImU32 col, int alpha) {
        if (alpha < 0) alpha = 0;
        if (alpha > 255) alpha = 255;
        return (col & 0x00FFFFFFu) | ((ImU32)alpha << 24);
    }

    inline ImU32 scaleAlpha(ImU32 col, float factor) {
        int baseA = (int)((col >> 24) & 0xFF);
        int a = (int)roundf((float)baseA * factor);
        return withAlpha(col, a);
    }

    inline float clampf(float v, float lo, float hi) {
        return v < lo ? lo : (v > hi ? hi : v);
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

    inline void addIconCentered(ImDrawList* dl, ImFont* iconF, ImFont* textF, float sz,
                                float cx, float cy, ImU32 col, const char* glyph) {
        ImFont* f = iconF ? iconF : textF;
        if (!f || !glyph) return;
        ImVec2 isz = f->CalcTextSizeA(sz, FLT_MAX, 0.0f, glyph);
        dl->AddText(f, sz, ImVec2(cx - isz.x * 0.5f, cy - isz.y * 0.5f), col, glyph);
    }

    inline void render() {
        static float s_hudAlpha = 0.0f;
        static float s_dockAlpha = 0.0f;
        static int   s_lastTargetVid = -1;
        static float s_lockScale = 1.0f;

        ImGuiIO& io = ImGui::GetIO();
        float dt = io.DeltaTime;
        if (dt <= 0.0f || dt > 0.25f) dt = 0.016f;
        float kStep = std::min(1.0f, dt * 14.0f);

        bool menuBlocking = menu::visible || g_show_version_dialog || g_show_key_dialog || g_show_token_dialog;
        bool activeFeature = opt_telekinesis && auth_guard::isProAuthorized() && !menuBlocking;
        int targetVid = activeFeature ? telekinesis::g_targetViewId.load() : -1;

        s_hudAlpha += ((activeFeature ? 1.0f : 0.0f) - s_hudAlpha) * kStep;
        s_dockAlpha += (((activeFeature && targetVid > 0) ? 1.0f : 0.0f) - s_dockAlpha) * kStep;

        if (targetVid > 0 && targetVid != s_lastTargetVid) {
            s_lockScale = 1.22f;
        }
        s_lastTargetVid = targetVid;
        s_lockScale += (1.0f - s_lockScale) * std::min(1.0f, dt * 16.0f);

        if (!activeFeature || targetVid <= 0) {
            telekinesis::g_pipValid.store(false, std::memory_order_release);
            std::lock_guard<std::mutex> lk(telekinesis::g_uiMutex);
            telekinesis::g_dockRect = {};
            telekinesis::g_pipRect = {};
            telekinesis::g_pipCloseRect = {};
            for (int i = 0; i < 5; i++) telekinesis::g_btnRects[i] = {};
        }

        if (s_hudAlpha < 0.02f) return;

        float dispW = io.DisplaySize.x;
        float dispH = io.DisplaySize.y;
        if (dispW <= 1.0f || dispH <= 1.0f) return;

        float sc = dispH / 1080.0f;
        if (sc < 0.72f) sc = 0.72f;
        if (sc > 1.45f) sc = 1.45f;

        ImDrawList* dl = ImGui::GetForegroundDrawList();
        if (!dl) return;

        ImFont* textF = watermark::espFont ? watermark::espFont : ImGui::GetFont();
        ImFont* iconF = watermark::iconFont ? watermark::iconFont : textF;
        if (!textF) return;

        ThemeColors theme = get_current_theme();
        ImU32 pvAcc  = podval_ui::activeAccentCol(theme, 1.0f);
        ImU32 pvKnob = podval_ui::accentKnobCol(theme, 1.0f);

        ImU32 surfaceCol = IM_COL32(13, 13, 16, 232);
        ImU32 borderCol  = IM_COL32(255, 255, 255, 42);
        ImU32 divCol     = IM_COL32(255, 255, 255, 28);
        ImU32 btnBgCol   = IM_COL32(255, 255, 255, 16);
        ImU32 btnBrdCol  = IM_COL32(255, 255, 255, 36);
        ImU32 dangerCol  = IM_COL32(255, 92, 96, 255);

        if (targetVid <= 0) {
            if (!activeFeature) return;
            const char* titleTxt = "Телекинез";
            const char* sepTxt   = "·";
            const char* hintTxt  = "2x тап по авто";

            float fsTitle = 15.0f * sc;
            float fsHint  = 14.0f * sc;
            float iconSz  = 14.5f * sc;

            ImVec2 szT = textF->CalcTextSizeA(fsTitle, FLT_MAX, 0.0f, titleTxt);
            ImVec2 szS = textF->CalcTextSizeA(fsHint, FLT_MAX, 0.0f, sepTxt);
            ImVec2 szH = textF->CalcTextSizeA(fsHint, FLT_MAX, 0.0f, hintTxt);

            float padX = 16.0f * sc;
            float gap  = 8.0f * sc;
            float pillW = padX * 2.0f + iconSz + gap + szT.x + gap + szS.x + gap + szH.x;
            float pillH = 36.0f * sc;
            float px = (dispW - pillW) * 0.5f;
            float py = 18.0f * sc;
            float rad = 13.0f * sc;

            podval_ui::drawSurface(dl, px, py, pillW, pillH, rad, s_hudAlpha, sc,  true,  true);

            float cx = px + padX + iconSz * 0.5f;
            float cy = py + pillH * 0.5f;
            addIconCentered(dl, iconF, textF, iconSz, cx, cy, scaleAlpha(pvAcc, s_hudAlpha), fa::magnet);

            float tx = px + padX + iconSz + gap;
            podval_ui::drawTextEx(dl, textF, fsTitle, ImVec2(tx, cy - szT.y * 0.5f), scaleAlpha(podval_ui::kWhite, s_hudAlpha), titleTxt, true);
            tx += szT.x + gap;
            dl->AddText(textF, fsHint, ImVec2(tx, cy - szS.y * 0.5f), scaleAlpha(podval_ui::kGrey, s_hudAlpha), sepTxt);
            tx += szS.x + gap;
            dl->AddText(textF, fsHint, ImVec2(tx, cy - szH.y * 0.5f), scaleAlpha(podval_ui::kGrey, s_hudAlpha), hintTxt);
            return;
        }

        std::string nick;
        Vector3 sp, throwEndSp;
        float throwSpd = 0.0f, distM = 0.0f, twistDeg = 0.0f;
        int sw = 1920, sh = 1080;
        {
            std::lock_guard<std::mutex> lk(telekinesis::g_uiMutex);
            nick       = telekinesis::g_uiNick;
            sp         = telekinesis::g_uiScreenPos;
            throwEndSp = telekinesis::g_uiThrowEndScreenPos;
            throwSpd   = telekinesis::g_uiThrowSpeed;
            distM      = telekinesis::g_uiDistMeters;
            twistDeg   = telekinesis::g_uiTwistDeg;
            sw         = telekinesis::g_uiScreenW;
            sh         = telekinesis::g_uiScreenH;
        }
        if (nick.empty()) nick = "Игрок";

        int gState     = telekinesis::g_gestureState.load();
        int pressedBtn = telekinesis::g_pressedBtn.load();

        if (sp.z > 0.4f && sw > 0 && sh > 0) {
            float sx = sp.x * (dispW / (float)sw);
            float sy = (float)(sh - sp.y) * (dispH / (float)sh);

            float distFactor = 900.0f / std::max(8.0f, distM);
            float baseHalf = std::max(26.0f, std::min(52.0f, distFactor)) * sc * s_lockScale;
            float arm = std::max(9.0f * sc, baseHalf * 0.36f);
            float thick = (gState > 0 ? 2.6f : 2.1f) * sc;

            ImU32 brCol = (gState == 3) ? dangerCol : theme.accent;
            brCol = scaleAlpha(brCol, s_dockAlpha);

            float x1 = sx - baseHalf, y1 = sy - baseHalf;
            float x2 = sx + baseHalf, y2 = sy + baseHalf;

            ImU32 brShadow = scaleAlpha(IM_COL32(0, 0, 0, 120), s_dockAlpha);
            auto drawBracket = [&](float bx, float by, float dx, float dy) {
                dl->AddLine(ImVec2(bx, by), ImVec2(bx + dx, by), brShadow, thick + 1.8f);
                dl->AddLine(ImVec2(bx, by), ImVec2(bx, by + dy), brShadow, thick + 1.8f);
                dl->AddLine(ImVec2(bx, by), ImVec2(bx + dx, by), brCol, thick);
                dl->AddLine(ImVec2(bx, by), ImVec2(bx, by + dy), brCol, thick);
            };
            drawBracket(x1, y1,  arm,  arm);
            drawBracket(x2, y1, -arm,  arm);
            drawBracket(x1, y2,  arm, -arm);
            drawBracket(x2, y2, -arm, -arm);

            char tagBuf[96];
            snprintf(tagBuf, sizeof(tagBuf), "%s · %d м", nick.c_str(), (int)roundf(distM));
            float tagFs = 13.5f * sc;
            ImVec2 tSz = textF->CalcTextSizeA(tagFs, FLT_MAX, 0.0f, tagBuf);
            float tagW = tSz.x + 16.0f * sc;
            float tagH = 24.0f * sc;
            float tagX = sx - tagW * 0.5f;
            float tagY = y1 - tagH - 8.0f * sc;
            if (tagY < 78.0f * sc) tagY = y2 + 8.0f * sc;

            podval_ui::drawSurface(dl, tagX, tagY, tagW, tagH, 9.f * sc, s_dockAlpha, sc,  true,  true);
            dl->AddText(textF, tagFs, ImVec2(tagX + 8.0f * sc, tagY + (tagH - tSz.y) * 0.5f),
                        scaleAlpha(podval_ui::kWhite, s_dockAlpha), tagBuf);

            if (gState == 1 && throwSpd > 2.0f && throwEndSp.z > 0.4f) {
                float ex = throwEndSp.x * (dispW / (float)sw);
                float ey = (float)(sh - throwEndSp.y) * (dispH / (float)sh);
                float ldx = ex - sx, ldy = ey - sy;
                float llen = sqrtf(ldx * ldx + ldy * ldy);
                if (llen > 14.0f * sc) {
                    float maxLen = 190.0f * sc;
                    if (llen > maxLen) {
                        ex = sx + (ldx / llen) * maxLen;
                        ey = sy + (ldy / llen) * maxLen;
                        llen = maxLen;
                    }
                    float ux = (ex - sx) / llen;
                    float uy = (ey - sy) / llen;
                    ImU32 vecCol = scaleAlpha(theme.accent, 0.88f * s_dockAlpha);
                    dl->AddLine(ImVec2(sx, sy), ImVec2(ex, ey), brShadow, 4.0f * sc);
                    dl->AddLine(ImVec2(sx, sy), ImVec2(ex, ey), vecCol, 2.2f * sc);
                    float ah = 10.0f * sc;
                    float pxn = -uy, pyn = ux;
                    ImVec2 pTip(ex, ey);
                    ImVec2 pL(ex - ux * ah + pxn * (ah * 0.55f), ey - uy * ah + pyn * (ah * 0.55f));
                    ImVec2 pR(ex - ux * ah - pxn * (ah * 0.55f), ey - uy * ah - pyn * (ah * 0.55f));
                    dl->AddTriangleFilled(pTip, pL, pR, vecCol);
                }
            }

            if (gState == 2) {
                float arcR = baseHalf + 8.0f * sc;
                float baseAng = twistDeg * (3.14159265f / 180.0f);
                dl->PathClear();
                dl->PathArcTo(ImVec2(sx, sy), arcR, baseAng - 0.85f, baseAng + 0.85f, 20);
                dl->PathStroke(scaleAlpha(theme.accent, 0.9f * s_dockAlpha), 0, 2.4f * sc);
                dl->PathClear();
                dl->PathArcTo(ImVec2(sx, sy), arcR, baseAng + 3.14159265f - 0.85f, baseAng + 3.14159265f + 0.85f, 20);
                dl->PathStroke(scaleAlpha(theme.accent, 0.9f * s_dockAlpha), 0, 2.4f * sc);
            }

            if (gState == 3) {
                ImU32 slamCol = scaleAlpha(dangerCol, s_dockAlpha);
                for (int k = 0; k < 2; k++) {
                    float cyChev = y2 + (10.0f + k * 9.0f) * sc;
                    float cw = 9.0f * sc;
                    float ch = 5.0f * sc;
                    dl->AddLine(ImVec2(sx - cw, cyChev), ImVec2(sx, cyChev + ch), slamCol, 2.4f * sc);
                    dl->AddLine(ImVec2(sx, cyChev + ch), ImVec2(sx + cw, cyChev), slamCol, 2.4f * sc);
                }
            }
        }

        const char* subTxt = (gState == 3) ? "Удар об землю"
                           : (gState == 2) ? "Поворот · щипок — дистанция"
                           : (gState == 1) ? "Удержание · отпусти для броска"
                                           : "Хватай саму машину · пустой экран = камера";

        char headerBuf[96];
        snprintf(headerBuf, sizeof(headerBuf), "%s", nick.c_str());
        char distBuf[32];
        snprintf(distBuf, sizeof(distBuf), "· %d м", (int)roundf(distM));

        float fsName = 16.0f * sc;
        float fsDist = 14.0f * sc;
        float fsSub  = 12.5f * sc;

        ImVec2 szName = textF->CalcTextSizeA(fsName, FLT_MAX, 0.0f, headerBuf);
        ImVec2 szDist = textF->CalcTextSizeA(fsDist, FLT_MAX, 0.0f, distBuf);
        ImVec2 szSub  = textF->CalcTextSizeA(fsSub,  FLT_MAX, 0.0f, subTxt);

        float textColW = std::max(szName.x + 6.0f * sc + szDist.x, szSub.x);
        if (textColW < 185.0f * sc) textColW = 185.0f * sc;
        if (textColW > 320.0f * sc) textColW = 320.0f * sc;

        float dockPadX = 14.0f * sc;
        float barW     = 3.5f * sc;
        float barGap   = 11.0f * sc;
        float divGap   = 12.0f * sc;
        float btnW     = 40.0f * sc;
        float btnH     = 38.0f * sc;
        float btnGap   = 6.0f * sc;
        float dockH    = 54.0f * sc;

        float dockW = dockPadX + barW + barGap + textColW + divGap + 1.0f + divGap + (btnW * 5.0f + btnGap * 4.0f) + dockPadX;
        float dx = (dispW - dockW) * 0.5f;
        float dy = 16.0f * sc;

        podval_ui::drawSurface(dl, dx, dy, dockW, dockH, 15.f * sc, s_dockAlpha, sc,  true,  true);

        ImU32 markerCol = (gState == 3) ? dangerCol : pvAcc;
        float barX = dx + dockPadX;
        float barY = dy + (dockH - 28.0f * sc) * 0.5f;
        dl->AddRectFilled(ImVec2(barX, barY), ImVec2(barX + barW, barY + 28.0f * sc),
                          scaleAlpha(markerCol, s_dockAlpha), barW * 0.5f);

        float txtX = barX + barW + barGap;
        float txtRight = txtX + textColW;
        float row1Y = dy + 9.0f * sc;
        float row2Y = dy + 31.0f * sc;

        dl->PushClipRect(ImVec2(txtX, dy + 4.0f * sc), ImVec2(txtRight, dy + dockH - 4.0f * sc), true);
        podval_ui::drawTextEx(dl, textF, fsName, ImVec2(txtX, row1Y), scaleAlpha(podval_ui::kWhite, s_dockAlpha), headerBuf, true);
        dl->AddText(textF, fsDist, ImVec2(txtX + szName.x + 6.0f * sc, row1Y + (szName.y - szDist.y) * 0.6f),
                    scaleAlpha(podval_ui::kGrey, s_dockAlpha), distBuf);
        ImU32 subCol = (gState == 3) ? dangerCol : (gState > 0 ? podval_ui::kWhite : podval_ui::kGrey);
        dl->AddText(textF, fsSub, ImVec2(txtX, row2Y), scaleAlpha(subCol, s_dockAlpha), subTxt);
        dl->PopClipRect();

        float divX = txtRight + divGap;
        dl->AddLine(ImVec2(divX, dy + 12.0f * sc), ImVec2(divX, dy + dockH - 12.0f * sc), scaleAlpha(divCol, s_dockAlpha), 1.0f);

        const char* btnIcons[5] = { fa::magnet, fa::arrow_up, fa::sync, fa::bolt, fa::times };
        float btnStartX = divX + 1.0f + divGap;
        float btnY = dy + (dockH - btnH) * 0.5f;
        float btnRad = 10.0f * sc;
        float btnIconSz = 15.5f * sc;

        telekinesis::HudRect newBtnRects[5]{};
        for (int i = 0; i < 5; i++) {
            float bx = btnStartX + i * (btnW + btnGap);
            float by = btnY;
            newBtnRects[i] = { bx, by, bx + btnW, by + btnH };

            bool isPressed = (pressedBtn == i + 1);
            bool isDestructive = (i == 4);
            float inset = isPressed ? (1.4f * sc) : 0.0f;

            ImU32 bg = btnBgCol;
            ImU32 br = btnBrdCol;
            ImU32 ic = isDestructive ? dangerCol : podval_ui::kWhite;

            if (isPressed) {
                if (isDestructive) {
                    bg = dangerCol;
                    br = dangerCol;
                    ic = podval_ui::kWhite;
                } else {
                    bg = pvAcc;
                    br = pvAcc;
                    ic = pvKnob;
                }
            } else if (isDestructive) {
                bg = withAlpha(dangerCol, 28);
                br = withAlpha(dangerCol, 85);
            }

            dl->AddRectFilled(ImVec2(bx + inset, by + inset), ImVec2(bx + btnW - inset, by + btnH - inset),
                              scaleAlpha(bg, s_dockAlpha), btnRad);
            dl->AddRect(ImVec2(bx + inset, by + inset), ImVec2(bx + btnW - inset, by + btnH - inset),
                        scaleAlpha(br, s_dockAlpha), btnRad, 0, 1.0f);
            addIconCentered(dl, iconF, textF, btnIconSz * (isPressed ? 0.93f : 1.0f),
                            bx + btnW * 0.5f, by + btnH * 0.5f, scaleAlpha(ic, s_dockAlpha), btnIcons[i]);
        }

        telekinesis::HudRect newPipRect{};
        telekinesis::HudRect newPipViewRect{};
        telekinesis::HudRect newPipCloseRect{};
        bool showPip = (activeFeature && targetVid > 0 && opt_tk_pip_cam && !opt_drone_enabled);
        if (showPip) {
            float margin = 8.0f * sc;
            float psc = clampf(opt_tk_pip_scale, 0.70f, 1.50f);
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

            float px = (opt_tk_pip_x >= 0.0f) ? opt_tk_pip_x : (dispW - pipW - 24.0f * sc);
            float py = (opt_tk_pip_y >= 0.0f) ? opt_tk_pip_y : (dy + dockH + 12.0f * sc);
            px = clampf(px, margin, std::max(margin, dispW - pipW - margin));
            py = clampf(py, margin, std::max(margin, dispH - pipH - margin));

            newPipRect     = { px, py, px + pipW, py + pipH };
            newPipViewRect = { px + pad, py + hdrH, px + pipW - pad, py + hdrH + viewH };

            float closeW = 26.0f * sc;
            float closeH = 22.0f * sc;
            float ctrlY1 = py + (hdrH - closeH) * 0.5f;
            newPipCloseRect = { px + pipW - 6.0f * sc - closeW, ctrlY1, px + pipW - 6.0f * sc, ctrlY1 + closeH };

            float vx = newPipViewRect.x1;
            float vy = newPipViewRect.y1;
            float vw = newPipViewRect.x2 - newPipViewRect.x1;
            float vh = newPipViewRect.y2 - newPipViewRect.y1;
            float nx = clampf(vx / dispW, 0.005f, 0.95f);
            float ny = clampf(1.0f - (vy + vh) / dispH, 0.005f, 0.95f);
            float nw = clampf(vw / dispW, 0.04f, 0.99f - nx);
            float nh = clampf(vh / dispH, 0.04f, 0.99f - ny);
            telekinesis::g_pipNormX.store(nx, std::memory_order_relaxed);
            telekinesis::g_pipNormY.store(ny, std::memory_order_relaxed);
            telekinesis::g_pipNormW.store(nw, std::memory_order_relaxed);
            telekinesis::g_pipNormH.store(nh, std::memory_order_relaxed);
            telekinesis::g_pipValid.store(true, std::memory_order_release);

            const auto& pr = newPipRect;
            const auto& vr = newPipViewRect;
            float rad = 10.0f * sc;
            bool pDrag = telekinesis::g_pipDragging.load(std::memory_order_relaxed);
            float spd = telekinesis::g_pipSpeedKmh.load(std::memory_order_relaxed);

            dl->AddRectFilled(ImVec2(pr.x1, pr.y1), ImVec2(pr.x2, vr.y1),
                              scaleAlpha(surfaceCol, 0.94f * s_dockAlpha), rad, ImDrawFlags_RoundCornersTop);
            dl->AddRectFilled(ImVec2(pr.x1, vr.y1), ImVec2(vr.x1 + 0.5f, pr.y2), scaleAlpha(surfaceCol, 0.94f * s_dockAlpha));
            dl->AddRectFilled(ImVec2(vr.x2 - 0.5f, vr.y1), ImVec2(pr.x2, pr.y2), scaleAlpha(surfaceCol, 0.94f * s_dockAlpha));
            dl->AddRectFilled(ImVec2(pr.x1, vr.y2 - 0.5f), ImVec2(pr.x2, pr.y2), scaleAlpha(surfaceCol, 0.94f * s_dockAlpha),
                              3.0f * sc, ImDrawFlags_RoundCornersBottom);

            dl->AddLine(ImVec2(pr.x1, vr.y1), ImVec2(pr.x2, vr.y1),
                        scaleAlpha(pDrag ? theme.accent : borderCol, s_dockAlpha), 1.1f * sc);
            dl->AddRect(ImVec2(pr.x1, pr.y1), ImVec2(pr.x2, pr.y2),
                        scaleAlpha(pDrag ? theme.accent : borderCol, s_dockAlpha), 4.0f * sc, 0, 2.5f * sc);

            float bArm = std::min(vw, vh) * 0.085f;
            float bPad = 7.0f * sc;
            ImU32 bCol = scaleAlpha(theme.accent, 0.65f * s_dockAlpha);
            float bTh = 1.6f * sc;
            auto drawCorner = [&](float cx, float cy, float dxOff, float dyOff) {
                dl->AddLine(ImVec2(cx, cy), ImVec2(cx + dxOff, cy), bCol, bTh);
                dl->AddLine(ImVec2(cx, cy), ImVec2(cx, cy + dyOff), bCol, bTh);
            };
            drawCorner(vr.x1 + bPad, vr.y1 + bPad,  bArm,  bArm);
            drawCorner(vr.x2 - bPad, vr.y1 + bPad, -bArm,  bArm);
            drawCorner(vr.x1 + bPad, vr.y2 - bPad,  bArm, -bArm);
            drawCorner(vr.x2 - bPad, vr.y2 - bPad, -bArm, -bArm);

            float hMidY = pr.y1 + hdrH * 0.5f;
            drawGripDots(dl, pr.x1 + 12.0f * sc, hMidY, sc * 0.78f, scaleAlpha(theme.subText, 0.85f * s_dockAlpha));
            addIconCentered(dl, iconF, textF, 13.0f * sc, pr.x1 + 27.0f * sc, hMidY,
                            scaleAlpha(theme.accent, s_dockAlpha), fa::camera);

            char pipHdr[96];
            snprintf(pipHdr, sizeof(pipHdr), "%s · %d км/ч", nick.c_str(), (int)roundf(spd));
            float hFs = 12.2f * sc;
            float txtStart = pr.x1 + 40.0f * sc;
            float txtLimit = newPipCloseRect.x1 - 6.0f * sc;
            if (txtLimit > txtStart + 10.0f * sc) {
                dl->PushClipRect(ImVec2(txtStart, pr.y1 + 2.0f * sc), ImVec2(txtLimit, vr.y1 - 2.0f * sc), true);
                ImVec2 hTs = textF->CalcTextSizeA(hFs, FLT_MAX, 0.0f, pipHdr);
                dl->AddText(textF, hFs, ImVec2(txtStart, hMidY - hTs.y * 0.5f),
                            scaleAlpha(theme.mainText, s_dockAlpha), pipHdr);
                dl->PopClipRect();
            }

            {
                const auto& cr = newPipCloseRect;
                dl->AddRectFilled(ImVec2(cr.x1, cr.y1), ImVec2(cr.x2, cr.y2),
                                  scaleAlpha(dangerCol, 0.22f * s_dockAlpha), 6.0f * sc);
                float cx = (cr.x1 + cr.x2) * 0.5f;
                float cy = (cr.y1 + cr.y2) * 0.5f;
                float d  = 4.2f * sc;
                ImU32 xCol = scaleAlpha(dangerCol, s_dockAlpha);
                dl->AddLine(ImVec2(cx - d, cy - d), ImVec2(cx + d, cy + d), xCol, 1.8f * sc);
                dl->AddLine(ImVec2(cx + d, cy - d), ImVec2(cx - d, cy + d), xCol, 1.8f * sc);
            }
        } else {
            telekinesis::g_pipValid.store(false, std::memory_order_release);
        }

        {
            std::lock_guard<std::mutex> lk(telekinesis::g_uiMutex);
            telekinesis::g_dockRect = { dx, dy, dx + dockW, dy + dockH };
            telekinesis::g_pipRect = newPipRect;
            telekinesis::g_pipCloseRect = newPipCloseRect;
            for (int i = 0; i < 5; i++) telekinesis::g_btnRects[i] = newBtnRects[i];
            telekinesis::g_uiDispW = dispW;
            telekinesis::g_uiDispH = dispH;
        }
    }

}
