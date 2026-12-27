#pragma once

#include "imgui.h"
#include "config.hpp"
#include "liquid_glass.hpp"
#include <cmath>
#include <cstdio>

namespace podval_ui {

    inline constexpr ImU32 kWhite    = IM_COL32(255, 255, 255, 255);
    inline constexpr ImU32 kText     = IM_COL32(236, 236, 240, 255);
    inline constexpr ImU32 kGrey     = IM_COL32(171, 170, 173, 255);
    inline constexpr ImU32 kMuted    = IM_COL32(138, 138, 144, 255);
    inline constexpr ImU32 kKnobDark = IM_COL32(20, 20, 23, 255);
    inline constexpr ImU32 kKnobOff  = IM_COL32(186, 186, 192, 255);

    inline ImU32 shade(int v, int a = 255) {
        if (v < 0) v = 0;
        if (v > 255) v = 255;
        if (a < 0) a = 0;
        if (a > 255) a = 255;
        return IM_COL32(v, v, v, a);
    }

    inline ImU32 withAlpha(ImU32 col, int a) {
        if (a < 0) a = 0;
        if (a > 255) a = 255;
        return (col & 0x00FFFFFFu) | (static_cast<ImU32>(a) << 24);
    }

    inline ImU32 scaleAlpha(ImU32 col, float mul) {
        if (mul < 0.0f) mul = 0.0f;
        if (mul > 1.0f) mul = 1.0f;
        int a = static_cast<int>(((col >> 24) & 0xFF) * mul);
        return withAlpha(col, a);
    }

    inline ImU32 colFromVec4(const ImVec4& c, float alphaMul = 1.0f) {
        auto cl = [](float x) -> int {
            if (x < 0.0f) return 0;
            if (x > 1.0f) return 255;
            return static_cast<int>(x * 255.0f + 0.5f);
        };
        return IM_COL32(cl(c.x), cl(c.y), cl(c.z), cl(c.w * alphaMul));
    }

    inline ImU32 activeAccentCol(const ThemeColors& theme, float alphaMul = 1.0f) {
        if (opt_podval_accent_mode == 1) {
            return scaleAlpha(theme.accent, alphaMul);
        }
        return shade(255, static_cast<int>(255.0f * alphaMul));
    }

    inline ImU32 accentKnobCol(const ThemeColors& theme, float alphaMul = 1.0f) {
        if (opt_podval_accent_mode == 1) {
            int r = (theme.accent >> 0) & 0xFF;
            int g = (theme.accent >> 8) & 0xFF;
            int b = (theme.accent >> 16) & 0xFF;
            float lum = (0.299f * r + 0.587f * g + 0.114f * b) / 255.0f;
            return (lum > 0.56f) ? scaleAlpha(kKnobDark, alphaMul)
                                 : shade(255, static_cast<int>(255.0f * alphaMul));
        }
        return scaleAlpha(kKnobDark, alphaMul);
    }

    inline float clampedPanelPct() {
        float p = opt_podval_panel;
        if (p < 50.0f) p = 50.0f;
        if (p > 100.0f) p = 100.0f;
        return p;
    }

    inline float panelTintDarkness() {
        float t = (clampedPanelPct() - 50.0f) / 50.0f;
        return 0.36f + t * 0.34f;
    }

    inline void drawTextEx(ImDrawList* dl, ImFont* font, float sizePx, ImVec2 pos, ImU32 col, const char* str, bool bold = false) {
        if (!dl || !str || !*str) return;
        if (!font) font = ImGui::GetFont();
        if (!font) return;
        dl->AddText(font, sizePx, pos, col, str);
        if (bold) {
            float off = fmaxf(0.42f, sizePx * 0.030f);
            dl->AddText(font, sizePx, ImVec2(pos.x + off, pos.y), col, str);
        }
    }

    inline void drawTextCentered(ImDrawList* dl, ImFont* font, float sizePx, ImVec2 centerPos, ImU32 col, const char* str, bool bold = false) {
        if (!dl || !str || !*str) return;
        if (!font) font = ImGui::GetFont();
        if (!font) return;
        ImVec2 sz = font->CalcTextSizeA(sizePx, FLT_MAX, 0.0f, str);
        drawTextEx(dl, font, sizePx, ImVec2(centerPos.x - sz.x * 0.5f, centerPos.y - sz.y * 0.5f), col, str, bold);
    }

    inline void drawSurface(ImDrawList* dl, float x, float y, float w, float h, float radius,
                            float alpha, float sc, bool noShadow = false, bool hudClear = false) {
        if (!dl || alpha <= 0.01f || w <= 2.0f || h <= 2.0f) return;
        ThemeColors theme = get_current_theme();
        bool lg = isLiquidGlassTheme();
        bool useThemeAcc = (opt_podval_accent_mode == 1);

        if (lg) {
            float bezel   = (hudClear ? 11.0f : 20.0f) * sc;
            float refract = (hudClear ? 14.0f : 22.0f) * sc;
            float tint    = hudClear ? 0.0f : panelTintDarkness();
            float shadA   = noShadow ? 0.0f : 0.22f;
            liquid_glass::addGlassPanel(dl, x, y, w, h, radius, bezel, refract, alpha, tint, shadA);

            dl->AddRect(ImVec2(x, y), ImVec2(x + w, y + h),
                        IM_COL32(255, 255, 255, static_cast<int>((hudClear ? 46.0f : 56.0f) * alpha)),
                        radius, 0, 1.0f);
        } else {
            int pA = static_cast<int>(((hudClear ? 0.86f : (clampedPanelPct() / 100.0f)) * 246.0f) * alpha);
            ImU32 bg = IM_COL32(11, 11, 13, pA);
            if (useThemeAcc) {
                int br = (theme.bg >> 0) & 0xFF;
                int bgc = (theme.bg >> 8) & 0xFF;
                int bb = (theme.bg >> 16) & 0xFF;
                if (br + bgc + bb < 400) {
                    bg = IM_COL32(br, bgc, bb, pA);
                }
            }
            dl->AddRectFilled(ImVec2(x, y), ImVec2(x + w, y + h), bg, radius);
            dl->AddRect(ImVec2(x, y), ImVec2(x + w, y + h),
                        IM_COL32(255, 255, 255, static_cast<int>(58.0f * alpha)),
                        radius, 0, 1.0f);
        }
    }

    inline void drawInnerCard(ImDrawList* dl, float x, float y, float w, float h, float radius,
                              bool active, bool searchMode, float pulse, float alpha, ImU32 accCol) {
        if (!dl || alpha <= 0.01f) return;
        int ar = (accCol >> 0) & 0xFF;
        int ag = (accCol >> 8) & 0xFF;
        int ab = (accCol >> 16) & 0xFF;
        if (isLiquidGlassTheme()) {
            liquid_glass::drawGlassSubCard(dl, x, y, w, h, radius, active, searchMode, pulse, alpha, ar, ag, ab);
        } else {
            dl->AddRectFilled(ImVec2(x, y), ImVec2(x + w, y + h),
                              IM_COL32(19, 19, 22, static_cast<int>(214.0f * alpha)), radius);
            if (searchMode) {
                dl->AddRect(ImVec2(x, y), ImVec2(x + w, y + h),
                            IM_COL32(ar, ag, ab, static_cast<int>((150 + 60 * pulse) * alpha)), radius, 0, 1.4f);
            } else {
                dl->AddRect(ImVec2(x, y), ImVec2(x + w, y + h),
                            active ? IM_COL32(ar, ag, ab, static_cast<int>(64.0f * alpha))
                                   : IM_COL32(255, 255, 255, static_cast<int>(28.0f * alpha)),
                            radius, 0, 1.0f);
            }
        }
    }

    inline void drawPodvalToggle(ImDrawList* dl, float x, float y, float w, float h, float animT,
                                 float alphaMul, ImU32 accCol, ImU32 knobCol) {
        if (!dl || alphaMul <= 0.01f) return;
        if (animT < 0.0f) animT = 0.0f;
        if (animT > 1.0f) animT = 1.0f;
        float r = h * 0.5f;

        int onR = (accCol >> 0) & 0xFF;
        int onG = (accCol >> 8) & 0xFF;
        int onB = (accCol >> 16) & 0xFF;

        int trR = static_cast<int>(58.0f + (onR - 58.0f) * animT);
        int trG = static_cast<int>(58.0f + (onG - 58.0f) * animT);
        int trB = static_cast<int>(64.0f + (onB - 64.0f) * animT);
        int trA = static_cast<int>((196.0f + 59.0f * animT) * alphaMul);

        dl->AddRectFilled(ImVec2(x, y), ImVec2(x + w, y + h), IM_COL32(trR, trG, trB, trA), r);
        dl->AddRect(ImVec2(x, y), ImVec2(x + w, y + h),
                    IM_COL32(255, 255, 255, static_cast<int>((30.0f + 24.0f * animT) * alphaMul)),
                    r, 0, 1.0f);

        float knobR = h * 0.355f;
        float pad   = r;
        float kx    = x + pad + (w - pad * 2.0f) * animT;
        float ky    = y + r;

        int kOnR = (knobCol >> 0) & 0xFF;
        int kOnG = (knobCol >> 8) & 0xFF;
        int kOnB = (knobCol >> 16) & 0xFF;
        int kR = static_cast<int>(184.0f + (kOnR - 184.0f) * animT);
        int kG = static_cast<int>(184.0f + (kOnG - 184.0f) * animT);
        int kB = static_cast<int>(190.0f + (kOnB - 190.0f) * animT);
        dl->AddCircleFilled(ImVec2(kx, ky), knobR, IM_COL32(kR, kG, kB, static_cast<int>(255.0f * alphaMul)), 24);
    }

    inline void drawCloseBtn(ImDrawList* dl, float x, float y, float sz, bool hovered, float alpha, float k) {
        if (!dl || alpha <= 0.01f) return;
        float rad = sz * 0.28f;
        ImU32 bg = hovered
            ? IM_COL32(255, 255, 255, static_cast<int>(38.0f * alpha))
            : IM_COL32(255, 255, 255, static_cast<int>(15.0f * alpha));
        ImU32 brd = IM_COL32(255, 255, 255, static_cast<int>((hovered ? 95.0f : 38.0f) * alpha));
        dl->AddRectFilled(ImVec2(x, y), ImVec2(x + sz, y + sz), bg, rad);
        dl->AddRect(ImVec2(x, y), ImVec2(x + sz, y + sz), brd, rad, 0, 1.0f);

        float cx = x + sz * 0.5f;
        float cy = y + sz * 0.5f;
        float d  = sz * 0.19f;
        ImU32 xCol = IM_COL32(255, 255, 255, static_cast<int>((hovered ? 255.0f : 215.0f) * alpha));
        float th = fmaxf(1.2f, 1.5f * k);
        dl->AddLine(ImVec2(cx - d, cy - d), ImVec2(cx + d, cy + d), xCol, th);
        dl->AddLine(ImVec2(cx + d, cy - d), ImVec2(cx - d, cy + d), xCol, th);
    }

    inline void drawButton(ImDrawList* dl, ImFont* font, float x, float y, float w, float h, float rad,
                           const char* label, float fontSize, bool primary, bool hovered, float alpha,
                           ImU32 accCol, ImU32 knobCol) {
        if (!dl || alpha <= 0.01f) return;
        if (primary) {
            ImU32 fill = scaleAlpha(accCol, (hovered ? 1.0f : 0.94f) * alpha);
            dl->AddRectFilled(ImVec2(x, y), ImVec2(x + w, y + h), fill, rad);
            drawTextCentered(dl, font, fontSize, ImVec2(x + w * 0.5f, y + h * 0.5f),
                             scaleAlpha(knobCol, alpha), label, true);
        } else {
            dl->AddRectFilled(ImVec2(x, y), ImVec2(x + w, y + h),
                              IM_COL32(255, 255, 255, static_cast<int>((hovered ? 34.0f : 18.0f) * alpha)), rad);
            dl->AddRect(ImVec2(x, y), ImVec2(x + w, y + h),
                        IM_COL32(255, 255, 255, static_cast<int>((hovered ? 78.0f : 38.0f) * alpha)), rad, 0, 1.0f);
            drawTextCentered(dl, font, fontSize, ImVec2(x + w * 0.5f, y + h * 0.5f),
                             scaleAlpha(kText, alpha), label, true);
        }
    }

    inline void drawDropdownBox(ImDrawList* dl, ImFont* font, float x, float y, float w, float h,
                                const char* value, float fontSize, bool hovered, float alpha, float k) {
        if (!dl || alpha <= 0.01f) return;
        float rad = 8.0f * k;
        dl->AddRectFilled(ImVec2(x, y), ImVec2(x + w, y + h),
                          IM_COL32(255, 255, 255, static_cast<int>((hovered ? 28.0f : 14.0f) * alpha)), rad);
        dl->AddRect(ImVec2(x, y), ImVec2(x + w, y + h),
                    IM_COL32(255, 255, 255, static_cast<int>((hovered ? 82.0f : 42.0f) * alpha)), rad, 0, 1.0f);

        float chevX = x + w - 13.0f * k;
        float cy    = y + h * 0.5f;
        float cs    = 3.4f * k;
        ImU32 cCol  = scaleAlpha(kGrey, alpha);
        dl->AddLine(ImVec2(chevX - cs, cy - cs * 0.45f), ImVec2(chevX, cy + cs * 0.55f), cCol, fmaxf(1.1f, 1.4f * k));
        dl->AddLine(ImVec2(chevX, cy + cs * 0.55f), ImVec2(chevX + cs, cy - cs * 0.45f), cCol, fmaxf(1.1f, 1.4f * k));

        if (font && value && *value) {
            float txtL = x + 7.0f * k;
            float txtR = chevX - 6.0f * k;
            float availW = txtR - txtL;
            dl->PushClipRect(ImVec2(txtL, y), ImVec2(txtR, y + h), true);
            float useFs = fontSize;
            ImVec2 sz = font->CalcTextSizeA(useFs, FLT_MAX, 0.0f, value);
            if (sz.x > availW) {
                float smallFs = fontSize * 0.86f;
                ImVec2 ssz = font->CalcTextSizeA(smallFs, FLT_MAX, 0.0f, value);
                if (ssz.x <= availW) {
                    useFs = smallFs;
                    sz = ssz;
                }
            }
            if (sz.x <= availW) {
                drawTextCentered(dl, font, useFs, ImVec2(txtL + availW * 0.5f, cy),
                                 scaleAlpha(kWhite, alpha), value, true);
            } else {
                drawTextEx(dl, font, useFs, ImVec2(txtL, cy - sz.y * 0.5f),
                           scaleAlpha(kWhite, alpha), value, true);
            }
            dl->PopClipRect();
        }
    }

    inline void drawTelegramBadge(ImDrawList* dl, float cx, float cy, float r, float alphaMul = 1.0f) {
        if (!dl || alphaMul <= 0.01f) return;
        ImU32 tgBlue = IM_COL32(38, 165, 228, static_cast<int>(255.0f * alphaMul));
        ImU32 wCol   = IM_COL32(255, 255, 255, static_cast<int>(255.0f * alphaMul));
        dl->AddCircleFilled(ImVec2(cx, cy), r, tgBlue, 28);
        dl->AddTriangleFilled(
            ImVec2(cx - r * 0.58f, cy - r * 0.04f),
            ImVec2(cx + r * 0.54f, cy - r * 0.48f),
            ImVec2(cx + r * 0.34f, cy + r * 0.52f),
            wCol
        );
        dl->AddTriangleFilled(
            ImVec2(cx - r * 0.22f, cy + r * 0.12f),
            ImVec2(cx + r * 0.36f, cy - r * 0.28f),
            ImVec2(cx - r * 0.08f, cy + r * 0.24f),
            tgBlue
        );
    }

}
