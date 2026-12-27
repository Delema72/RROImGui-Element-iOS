#pragma once

#include "imgui.h"
#include "config.hpp"
#include "liquid_glass.hpp"
#include "podval_style.hpp"
#include "auth_guard.hpp"
#include "esp_font.h"
#include "fa_data.h"
#include "logo_png.h"
#include "../ios_compat.hpp"
#include <cstdio>
#include <cmath>
#include <chrono>

#include "stb_image.h"

namespace menu { extern bool visible; extern int win_x, win_y, win_w, win_h; extern int wm_x, wm_y, wm_w, wm_h; }

namespace watermark {

    inline ImFont* espFont = nullptr;
    inline ImFont* iconFont = nullptr;
    inline ImTextureID logoTex = nullptr;

    inline float get_real_fps() {
        static auto last_time = std::chrono::steady_clock::now();
        static float display_fps = 60.0f;
        static int frame_count = 0;
        static float accumulated_time = 0.0f;

        auto now = std::chrono::steady_clock::now();
        float dt = std::chrono::duration<float>(now - last_time).count();
        last_time = now;

        if (dt > 0.0f && dt < 1.0f) {
            frame_count++;
            accumulated_time += dt;
            if (accumulated_time >= 0.25f) {
                display_fps = (float)frame_count / accumulated_time;
                frame_count = 0;
                accumulated_time = 0.0f;
            }
        }
        return display_fps;
    }

    inline void init_fonts() {
        if (espFont)
            return;
        ImGuiIO& io = ImGui::GetIO();
        ImFontConfig fc;
        fc.FontDataOwnedByAtlas = false;
        fc.RasterizerMultiply = 1.18f;
        fc.OversampleH = 3;
        fc.OversampleV = 2;

        static const ImWchar custom_ranges[] = {
            0x0020, 0x00FF,
            0x0400, 0x052F,
            0x2000, 0x206F,
            0x2DE0, 0x2DFF,
            0xA640, 0xA69F,
            0
        };
        espFont = io.Fonts->AddFontFromMemoryTTF(esp, sizeof(esp), 28, &fc, custom_ranges);

        static const ImWchar fa_ranges[] = {
            0xF000, 0xF3FF,
            0
        };
        ImFontConfig fa_cfg_merge;
        fa_cfg_merge.FontDataOwnedByAtlas = false;
        fa_cfg_merge.PixelSnapH = true;
        fa_cfg_merge.MergeMode = true;
        io.Fonts->AddFontFromMemoryTTF((void*)fa_ttf, fa_ttf_size, 28, &fa_cfg_merge, fa_ranges);

        ImFontConfig fa_cfg;
        fa_cfg.FontDataOwnedByAtlas = false;
        fa_cfg.PixelSnapH = true;
        iconFont = io.Fonts->AddFontFromMemoryTTF((void*)fa_ttf, fa_ttf_size, 20, &fa_cfg, fa_ranges);
    }

    inline void init_texture() {
        if (logoTex)
            return;
        int w = 0, h = 0, ch = 0;
        unsigned char* px = stbi_load_from_memory(logo_png, (int)sizeof(logo_png), &w, &h, &ch, 4);
        if (px && w > 0 && h > 0) {
            void* mtlTex = RRO_CreateMetalTextureFromRGBA(px, w, h);
            logoTex = reinterpret_cast<ImTextureID>(mtlTex);
            stbi_image_free(px);
        }
    }

    inline void init() {
        init_fonts();
        init_texture();
    }

    inline void render() {
        init_fonts();
        init_texture();

        ImFont* font = espFont ? espFont : ImGui::GetFont();

        ImGuiIO& io = ImGui::GetIO();
        float sw = io.DisplaySize.x;
        if (sw <= 1.f) return;
        float sc = sw / 1920.f;
        float dt = (io.DeltaTime > 0.f && io.DeltaTime < 0.12f) ? io.DeltaTime : 0.016f;

        static float wm_open_anim = 0.f;
        float open_tgt = menu::visible ? 1.f : 0.f;
        float ak = 12.f * dt;
        if (ak > 1.f) ak = 1.f;
        wm_open_anim += (open_tgt - wm_open_anim) * ak;

        bool is_pro_wm = auth_guard::isProAuthorized();
        bool is_pp_wm  = is_pro_wm && isProPlusAuthorized();
        std::string title_tag = is_pp_wm ? OBF_STR("ElementMOD [PRO+]") : (is_pro_wm ? OBF_STR("ElementMOD [PRO]") : OBF_STR("ElementMOD [FREE]"));
        auth_guard::verifyAuthorWatermark(title_tag.c_str());

        const char* brand_str = "ElementMod";
        const char* tier_str  = is_pp_wm ? "PRO+" : (is_pro_wm ? "PRO" : "FREE");

        float pad_x     = 11.f * sc;
        float pad_y     = 8.f * sc;
        float logo_box  = 30.f * sc;
        float logo_r    = 9.f * sc;
        float gap_sm    = 8.f * sc;
        float gap_div   = 11.f * sc;
        float brand_sz  = 18.5f * sc;
        float tier_sz   = 11.5f * sc;
        float num_sz    = 17.5f * sc;
        float unit_sz   = 12.8f * sc;
        float content_h = logo_box + pad_y * 2.f;
        float rounding  = 14.f * sc;

        ImVec2 brand_ts = font ? font->CalcTextSizeA(brand_sz, FLT_MAX, 0.f, brand_str) : ImVec2(106.f * sc, brand_sz);
        ImVec2 tier_ts  = font ? font->CalcTextSizeA(tier_sz,  FLT_MAX, 0.f, tier_str)  : ImVec2(30.f * sc, tier_sz);
        float tier_pad_x = 8.f * sc;
        float tier_w     = tier_ts.x + tier_pad_x * 2.f;
        float tier_h     = 20.f * sc;

        char fps_num[16];
        snprintf(fps_num, sizeof(fps_num), "%.0f", get_real_fps());
        const char* fps_unit = " FPS";
        ImVec2 fps_num_ts  = font ? font->CalcTextSizeA(num_sz,  FLT_MAX, 0.f, fps_num)  : ImVec2(24.f * sc, num_sz);
        ImVec2 fps_min_ts  = font ? font->CalcTextSizeA(num_sz,  FLT_MAX, 0.f, "120")    : ImVec2(30.f * sc, num_sz);
        ImVec2 fps_unit_ts = font ? font->CalcTextSizeA(unit_sz, FLT_MAX, 0.f, fps_unit) : ImVec2(28.f * sc, unit_sz);
        float fps_num_w = (fps_num_ts.x > fps_min_ts.x) ? fps_num_ts.x : fps_min_ts.x;

        bool show_wm_ping = opt_watermark_ping;
        bool wm_conn = false;
        int  wm_ping = -1;
        char ping_num[16] = "";
        const char* ping_unit = " мс";
        ImVec2 ping_num_ts(0, 0), ping_min_ts(0, 0), ping_unit_ts(0, 0);
        float ping_num_w = 0.f;
        float ping_dot_r = 3.0f * sc;
        float ping_seg_w = 0.f;
        if (show_wm_ping) {
            wm_conn = g_wm_ping_connected.load(std::memory_order_relaxed);
            wm_ping = g_wm_ping_ms.load(std::memory_order_relaxed);
            if (wm_conn && wm_ping >= 0) snprintf(ping_num, sizeof(ping_num), "%d", wm_ping);
            else snprintf(ping_num, sizeof(ping_num), "--");
            if (font) {
                ping_num_ts  = font->CalcTextSizeA(num_sz,  FLT_MAX, 0.f, ping_num);
                ping_min_ts  = font->CalcTextSizeA(num_sz,  FLT_MAX, 0.f, "99");
                ping_unit_ts = font->CalcTextSizeA(unit_sz, FLT_MAX, 0.f, ping_unit);
            }
            ping_num_w = (ping_num_ts.x > ping_min_ts.x) ? ping_num_ts.x : ping_min_ts.x;
            ping_seg_w = gap_div * 2.f + 1.f + (ping_dot_r * 2.f + 6.f * sc) + ping_num_w + ping_unit_ts.x;
        }

        float pad_r = pad_x + 3.f * sc;
        float content_w = pad_x + logo_box + 10.f * sc + brand_ts.x + gap_sm + tier_w
                        + (gap_div * 2.f + 1.f) + fps_num_w + fps_unit_ts.x
                        + ping_seg_w
                        + pad_r;

        float cx = sw * 0.5f;
        float cy = 96.f * sc;
        float rx = cx - content_w * 0.5f;
        float ry = cy - content_h * 0.5f;

        menu::wm_x = (int)rx;
        menu::wm_y = (int)ry;
        menu::wm_w = (int)content_w;
        menu::wm_h = (int)content_h;

        if (!menu::visible) {
            menu::win_x = menu::wm_x;
            menu::win_y = menu::wm_y;
            menu::win_w = menu::wm_w;
            menu::win_h = menu::wm_h;
        }

        ImDrawList* dl = ImGui::GetForegroundDrawList();
        float wmA = opt_watermark_alpha / 100.0f;
        if (wmA < 0.20f) wmA = 0.20f;
        if (wmA > 1.00f) wmA = 1.00f;

        ThemeColors theme = get_current_theme();
        ImU32 accCol  = podval_ui::activeAccentCol(theme, wmA);
        ImU32 knobCol = podval_ui::accentKnobCol(theme, wmA);
        ImU32 whiteA  = podval_ui::scaleAlpha(podval_ui::kWhite, wmA);
        ImU32 greyA   = podval_ui::scaleAlpha(podval_ui::kGrey, wmA);
        int acc_r = (accCol >> 0) & 0xFF, acc_g = (accCol >> 8) & 0xFF, acc_b = (accCol >> 16) & 0xFF;
        bool use_theme_acc = (opt_podval_accent_mode == 1);

        podval_ui::drawSurface(dl, rx, ry, content_w, content_h, rounding, wmA, sc,  true,  true);
        if (wm_open_anim > 0.02f) {
            dl->AddRect(ImVec2(rx, ry), ImVec2(rx + content_w, ry + content_h),
                        IM_COL32(acc_r, acc_g, acc_b, (int)(74.f * wm_open_anim * wmA)), rounding, 0, 1.1f);
        }

        float cur_x = rx + pad_x;
        float logo_y = ry + (content_h - logo_box) * 0.5f;
        dl->AddRectFilled(ImVec2(cur_x, logo_y), ImVec2(cur_x + logo_box, logo_y + logo_box),
                          IM_COL32(255, 255, 255, (int)(18.f * wmA)), logo_r);
        if (logoTex) {
            dl->AddImageRounded(logoTex, ImVec2(cur_x + 1.f * sc, logo_y + 1.f * sc),
                                ImVec2(cur_x + logo_box - 1.f * sc, logo_y + logo_box - 1.f * sc),
                                ImVec2(0, 0), ImVec2(1, 1), whiteA, logo_r - 1.f * sc);
        }
        dl->AddRect(ImVec2(cur_x, logo_y), ImVec2(cur_x + logo_box, logo_y + logo_box),
                    IM_COL32(255, 255, 255, (int)(42.f * wmA)), logo_r, 0, 1.0f);
        cur_x += logo_box + 10.f * sc;

        ImU32 divCol = IM_COL32(255, 255, 255, (int)(34.f * wmA));
        if (font) {
            podval_ui::drawTextEx(dl, font, brand_sz, ImVec2(cur_x, ry + (content_h - brand_ts.y) * 0.5f), whiteA, brand_str, true);
        }
        cur_x += brand_ts.x + gap_sm;

        float tier_y = ry + (content_h - tier_h) * 0.5f;
        float tier_r = 6.5f * sc;
        ImU32 tier_bg, tier_brd, tier_txt;
        if (is_pp_wm) {
            tier_bg  = accCol;
            tier_brd = accCol;
            tier_txt = knobCol;
        } else if (is_pro_wm) {
            tier_bg  = use_theme_acc ? IM_COL32(acc_r, acc_g, acc_b, (int)(38.f * wmA)) : IM_COL32(255, 255, 255, (int)(24.f * wmA));
            tier_brd = use_theme_acc ? IM_COL32(acc_r, acc_g, acc_b, (int)(130.f * wmA)) : IM_COL32(255, 255, 255, (int)(68.f * wmA));
            tier_txt = whiteA;
        } else {
            tier_bg  = IM_COL32(255, 255, 255, (int)(14.f * wmA));
            tier_brd = IM_COL32(255, 255, 255, (int)(36.f * wmA));
            tier_txt = greyA;
        }
        dl->AddRectFilled(ImVec2(cur_x, tier_y), ImVec2(cur_x + tier_w, tier_y + tier_h), tier_bg, tier_r);
        dl->AddRect(ImVec2(cur_x, tier_y), ImVec2(cur_x + tier_w, tier_y + tier_h), tier_brd, tier_r, 0, 1.0f);
        if (font) {
            podval_ui::drawTextCentered(dl, font, tier_sz, ImVec2(cur_x + tier_w * 0.5f, tier_y + tier_h * 0.5f), tier_txt, tier_str, true);
        }
        cur_x += tier_w + gap_div;

        float div_h = 18.f * sc;
        float div_y0 = ry + (content_h - div_h) * 0.5f;
        dl->AddLine(ImVec2(cur_x, div_y0), ImVec2(cur_x, div_y0 + div_h), divCol, 1.0f);
        cur_x += 1.f + gap_div;

        if (font) {
            float num_y  = ry + (content_h - fps_num_ts.y) * 0.5f;
            float unit_y = num_y + (fps_num_ts.y - fps_unit_ts.y) - 0.8f * sc;
            podval_ui::drawTextEx(dl, font, num_sz,  ImVec2(cur_x + (fps_num_w - fps_num_ts.x), num_y), whiteA, fps_num, true);
            podval_ui::drawTextEx(dl, font, unit_sz, ImVec2(cur_x + fps_num_w, unit_y), greyA, fps_unit, false);
        }
        cur_x += fps_num_w + fps_unit_ts.x;

        if (show_wm_ping) {
            cur_x += gap_div;
            dl->AddLine(ImVec2(cur_x, div_y0), ImVec2(cur_x, div_y0 + div_h), divCol, 1.0f);
            cur_x += 1.f + gap_div;

            ImU32 pCol = podval_ui::scaleAlpha(getPingColor(wm_conn, wm_ping), wmA);
            ImVec2 dotC(cur_x + ping_dot_r, ry + content_h * 0.5f);
            dl->AddCircleFilled(dotC, ping_dot_r, pCol, 14);
            cur_x += ping_dot_r * 2.f + 6.f * sc;

            if (font) {
                float pnum_y  = ry + (content_h - ping_num_ts.y) * 0.5f;
                float punit_y = pnum_y + (ping_num_ts.y - ping_unit_ts.y) - 0.8f * sc;
                podval_ui::drawTextEx(dl, font, num_sz,  ImVec2(cur_x + (ping_num_w - ping_num_ts.x), pnum_y),
                                      (wm_conn && wm_ping >= 0) ? whiteA : greyA, ping_num, true);
                podval_ui::drawTextEx(dl, font, unit_sz, ImVec2(cur_x + ping_num_w, punit_y), greyA, ping_unit, false);
            }
            cur_x += ping_num_w + ping_unit_ts.x;
        }

        static bool prev_down = false;
        bool down = io.MouseDown[0];
        bool pressed = down && !prev_down;
        prev_down = down;
        if (pressed) {
            float mx = io.MousePos.x, my = io.MousePos.y;
            if (mx >= rx && mx <= rx + content_w && my >= ry && my <= ry + content_h) {
                if (auth_guard::getVersionMode() == 0) {
                    g_show_version_dialog = true;
                    menu::visible = false;
                } else {
                    menu::visible = !menu::visible;
                }
            }
        }
    }

}
