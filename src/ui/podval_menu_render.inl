
static float anim = 0.f;

inline void render() {
    car_skin_previews::processPendingGlUploads();

    if (g_show_version_dialog || g_show_key_dialog || g_show_token_dialog) {
        visible = false;
        anim = 0.f;
        render_auth_dialogs();
        return;
    }

    ImGuiIO& io = ImGui::GetIO();
    float sw = io.DisplaySize.x;
    float sh = io.DisplaySize.y;
    if (sw <= 1.f || sh <= 1.f) return;
    float sc = sw / 1920.f;
    float dt = (io.DeltaTime > 0.f && io.DeltaTime < 0.12f) ? io.DeltaTime : 0.016f;

    if (visible) {
        float ak = 13.f * dt;
        if (ak > 1.f) ak = 1.f;
        anim += (1.f - anim) * ak;
        if (anim > 0.992f) anim = 1.f;
    } else {
        float ak = 14.f * dt;
        if (ak > 1.f) ak = 1.f;
        anim -= anim * ak;
        if (anim < 0.01f) anim = 0.f;
    }
    if (anim < 0.01f) {
        cpop = false;
        cpop_t = nullptr;
        return;
    }
    if (!visible) {
        g_room_tab_open.store(false, std::memory_order_relaxed);
        cpop = false;
        cpop_t = nullptr;
    }

    static float win_off_x = 0.f;
    static float win_off_y = 0.f;
    static bool win_drag = false;
    static float win_drag_start_x = 0.f;
    static float win_drag_start_y = 0.f;

    if (g_podval_reset_pos_req) {
        g_podval_reset_pos_req = false;
        win_off_x = 0.f;
        win_off_y = 0.f;
    }

    constexpr float kCanvasW = 800.f;
    constexpr float kCanvasH = 494.f;
    float top_safe = (wm_w > 0 && wm_h > 0) ? ((float)(wm_y + wm_h) + 10.f * sc) : (26.f * sc);
    float avail_w = sw - 36.f * sc;
    float avail_h = sh - top_safe - 16.f * sc;
    if (avail_h < 220.f * sc) avail_h = sh - 28.f * sc;

    float k0 = fminf(avail_w / (kCanvasW + 18.f), avail_h / (kCanvasH + 10.f));
    if (k0 < 0.45f) k0 = 0.45f;
    float k = k0 * (0.94f + 0.06f * anim);

    float mw = kCanvasW * k;
    float mh = kCanvasH * k;
    float base_x = (sw - mw) * 0.5f;
    float base_y = top_safe + fmaxf(0.f, (avail_h - mh) * 0.5f);
    float ox = base_x + win_off_x;
    float oy = base_y + (1.f - anim) * 22.f * sc + win_off_y;

    if (ox + mw < 120.f * k) { win_off_x += (120.f * k - (ox + mw)); ox = base_x + win_off_x; }
    if (ox > sw - 120.f * k) { win_off_x -= (ox - (sw - 120.f * k)); ox = base_x + win_off_x; }
    if (oy + mh < 90.f * k)  { win_off_y += (90.f * k - (oy + mh));  oy = base_y + (1.f - anim) * 22.f * sc + win_off_y; }
    if (oy > sh - 90.f * k)  { win_off_y -= (oy - (sh - 90.f * k));  oy = base_y + (1.f - anim) * 22.f * sc + win_off_y; }

    auto P = [&](float x, float y) -> ImVec2 { return ImVec2(ox + x * k, oy + y * k); };

    {
        int mx1 = (int)ox, my1 = (int)oy;
        int mx2 = mx1 + (int)mw, my2 = my1 + (int)mh;
        if (wm_w > 0 && wm_h > 0) {
            if (wm_x < mx1) mx1 = wm_x;
            if (wm_y < my1) my1 = wm_y;
            if (wm_x + wm_w > mx2) mx2 = wm_x + wm_w;
            if (wm_y + wm_h > my2) my2 = wm_y + wm_h;
        }
        win_x = mx1;
        win_y = my1;
        win_w = mx2 - mx1;
        win_h = my2 - my1;
    }

    bool any_popup = (picker_pop || pump_pop || cpop || confirm_pop || yandex_music::g_open.load() || vk_music::g_open.load() || g_show_version_dialog || g_show_key_dialog || g_show_token_dialog);
    if (any_popup) {
        win_x = 0;
        win_y = 0;
        win_w = (int)sw;
        win_h = (int)sh;
    }

    static bool pro_checked_on_start = false;
    if (!pro_checked_on_start) {
        pro_checked_on_start = true;
        if (auth_guard::getVersionMode() == 2 && auth_guard::hasProKey()) {
            std::string startKey = auth_guard::getProKeyCopy();
            validateProKeyAsync(startKey, false);
            auth_guard::secureZeroStr(startKey);
        }
    }

    static bool prev = false;
    bool down = io.MouseDown[0] && visible;
    bool press = down && !prev;
    bool release = !down && prev;
    prev = down;

    float io_mx = io.MousePos.x;
    float io_my = io.MousePos.y;

    static float scroll = 0.f;
    static float scroll_vel = 0.f;
    static float sb_scroll = 0.f;
    static float sb_scroll_vel = 0.f;
    static int   drag_zone = 0;
    static float s_sb_trTop = 0.f, s_sb_trBot = 0.f, s_sb_thY = 0.f, s_sb_thH = 32.f, s_sb_max = 0.f;
    static float s_sb_grab_off = 0.f;
    static bool  touch_drag = false;
    static float down_x = 0.f, down_y = 0.f;
    static float last_my = 0.f;
    static setting* s_drag = nullptr;
    if (!down) {
        s_drag = nullptr;
        drag_zone = 0;
    }

    bool in_drag_handle =
        inside(io_mx, io_my, P(188.f, 0.f).x, P(188.f, 0.f).y, P(740.f, 18.f).x, P(740.f, 18.f).y) ||
        inside(io_mx, io_my, P(0.f, 0.f).x, P(0.f, 0.f).y, P(187.f, 70.f).x, P(187.f, 70.f).y);

    if (press && !any_popup) {
        down_x = io_mx;
        down_y = io_my;
        last_my = io_my;
        touch_drag = false;
        if (in_drag_handle) {
            win_drag = true;
            win_drag_start_x = io_mx - win_off_x;
            win_drag_start_y = io_my - win_off_y;
            drag_zone = 0;
        } else if (inside(io_mx, io_my, P(0.f, 72.f).x, P(0.f, 72.f).y, P(187.f, 422.f).x, P(187.f, 422.f).y)) {
            drag_zone = 1;
            sb_scroll_vel = 0.f;
        } else if (s_sb_max > 2.f * k &&
                   inside(io_mx, io_my, P(kCanvasW - 24.f, 0.f).x, s_sb_trTop - 8.f * k, P(kCanvasW + 6.f, 0.f).x, s_sb_trBot + 8.f * k)) {

            drag_zone = 3;
            touch_drag = true;
            scroll_vel = 0.f;
            if (io_my >= s_sb_thY - 10.f * k && io_my <= s_sb_thY + s_sb_thH + 10.f * k) {
                s_sb_grab_off = io_my - s_sb_thY;
            } else {
                s_sb_grab_off = s_sb_thH * 0.5f;
                float denom = fmaxf(1.f, (s_sb_trBot - s_sb_trTop) - s_sb_thH);
                float t = (io_my - s_sb_grab_off - s_sb_trTop) / denom;
                if (t < 0.f) t = 0.f;
                if (t > 1.f) t = 1.f;
                scroll = t * s_sb_max;
            }
        } else if (inside(io_mx, io_my, P(188.f, 62.f).x, P(188.f, 62.f).y, P(kCanvasW, kCanvasH - 2.f).x, P(kCanvasW, kCanvasH - 2.f).y)) {
            drag_zone = 2;
            scroll_vel = 0.f;
        }
    }
    if (win_drag && down) {
        win_off_x = io_mx - win_drag_start_x;
        win_off_y = io_my - win_drag_start_y;
    }
    if (!down) {
        win_drag = false;
    }

    if (down && !any_popup && !win_drag && !s_drag && drag_zone != 0) {
        if (drag_zone == 3) {
            if (s_sb_max > 2.f * k) {
                float denom = fmaxf(1.f, (s_sb_trBot - s_sb_trTop) - s_sb_thH);
                float t = (io_my - s_sb_grab_off - s_sb_trTop) / denom;
                if (t < 0.f) t = 0.f;
                if (t > 1.f) t = 1.f;
                scroll = t * s_sb_max;
                scroll_vel = 0.f;
            }
            touch_drag = true;
            last_my = io_my;
        } else {
        float dy = io_my - last_my;
        last_my = io_my;
        if (touch_drag) {
            if (drag_zone == 1) {
                sb_scroll -= dy;
                sb_scroll_vel = sb_scroll_vel * 0.4f + (-dy) * 0.6f;
            } else {
                scroll -= dy;
                scroll_vel = scroll_vel * 0.4f + (-dy) * 0.6f;
            }
        } else {
            float ady = fabsf(io_my - down_y);
            float adx = fabsf(io_mx - down_x);
            if (ady > 10.f * k && ady > adx) {
                touch_drag = true;
            }
        }
        }
    } else if (!down) {
        if (fabsf(scroll_vel) > 0.15f) {
            scroll += scroll_vel * (dt * 60.f);
            scroll_vel *= powf(0.88f, dt * 60.f);
        } else {
            scroll_vel = 0.f;
        }
        if (fabsf(sb_scroll_vel) > 0.15f) {
            sb_scroll += sb_scroll_vel * (dt * 60.f);
            sb_scroll_vel *= powf(0.88f, dt * 60.f);
        } else {
            sb_scroll_vel = 0.f;
        }
    }

    static bool was = false;
    static bool suppress_tap = false;
    static int guard = 0;
    if (press) suppress_tap = false;
    if (visible && !was) { guard = 3; suppress_tap = true; }
    was = visible;
    if (guard > 0) guard--;
    bool tap = release && !touch_drag && !win_drag && !suppress_tap && guard == 0 && visible;
    bool mtap = tap && !any_popup;

    ThemeColors theme = get_current_theme();
    bool use_theme_acc = (opt_podval_accent_mode == 1);
    ImU32 accCol  = podval_ui::activeAccentCol(theme, anim);
    ImU32 knobCol = podval_ui::accentKnobCol(theme, anim);
    int acc_r = (accCol >> 0) & 0xFF;
    int acc_g = (accCol >> 8) & 0xFF;
    int acc_b = (accCol >> 16) & 0xFF;

    static int prev_theme = -1;
    static bool prev_ds4_en = true, prev_ds4_hud = true;
    static float prev_ds4_dz = 0.12f;
    static int prev_ds4_prof = 0;
    static float prev_pv_panel = 88.f, prev_pv_bg = 0.f;
    static int prev_pv_acc = 0;
    if (!down) {
        if (prev_theme == -1) {
            prev_theme = g_theme_idx;
            prev_ds4_en = opt_ds4_enabled;
            prev_ds4_hud = opt_ds4_hud;
            prev_ds4_dz = opt_ds4_deadzone;
            prev_ds4_prof = opt_ds4_bt_profile;
            prev_pv_panel = opt_podval_panel;
            prev_pv_bg = opt_podval_backdrop;
            prev_pv_acc = opt_podval_accent_mode;
        } else if (g_theme_idx != prev_theme || opt_ds4_enabled != prev_ds4_en || opt_ds4_hud != prev_ds4_hud ||
                   fabsf(opt_ds4_deadzone - prev_ds4_dz) > 0.005f || opt_ds4_bt_profile != prev_ds4_prof ||
                   fabsf(opt_podval_panel - prev_pv_panel) > 0.5f || fabsf(opt_podval_backdrop - prev_pv_bg) > 0.5f ||
                   opt_podval_accent_mode != prev_pv_acc) {
            prev_theme = g_theme_idx;
            prev_ds4_en = opt_ds4_enabled;
            prev_ds4_hud = opt_ds4_hud;
            prev_ds4_dz = opt_ds4_deadzone;
            prev_ds4_prof = opt_ds4_bt_profile;
            prev_pv_panel = opt_podval_panel;
            prev_pv_bg = opt_podval_backdrop;
            prev_pv_acc = opt_podval_accent_mode;
            saveConfig();
        }
    }

    ImDrawList* dl = ImGui::GetForegroundDrawList();
    ImFont* font = watermark::espFont ? watermark::espFont : ImGui::GetFont();
    ImFont* iconFont = watermark::iconFont;

    float clampedBackdrop = fmaxf(0.f, fminf(100.f, opt_podval_backdrop));
    if (clampedBackdrop > 0.5f) {
        int bgA = (int)((clampedBackdrop / 100.f) * 185.f * anim);
        dl->AddRectFilled(ImVec2(0, 0), ImVec2(sw, sh), IM_COL32(0, 0, 0, bgA));
    }

    float panelRad = 25.f * k;
    podval_ui::drawSurface(dl, P(0.f, 0.f).x, P(0.f, 0.f).y, kCanvasW * k, kCanvasH * k,
                           panelRad, anim, k,  false,  false);

    dl->AddLine(P(187.f, 1.f), P(187.f, kCanvasH - 1.f), podval_ui::shade(255, (int)(26.f * anim)), 1.0f);
    dl->AddRectFilled(P(380.f, 7.5f), P(420.f, 11.5f), podval_ui::shade(255, (int)(78.f * anim)), 2.f * k);

    bool is_pro = auth_guard::isProAuthorized();
    bool is_pp  = is_pro && isProPlusAuthorized();

    const char* tab0_name = is_pro ? "Инфо" : "Free Меню";
    const char* tabs_classic[14] = {
        tab0_name, "Телепорт", "Машина", "Дрифт", "Визуалы",
        "Объекты", "Приколюхи", "Игроки", "Настройки", OBF_STR("PRO Ключ"),
        "Сессия", "Моды", "Комната", "Фарм"
    };
    const char* tabs_modern[14] = {
        tab0_name, "Телепорт", "Машина", "Дрифт", "Визуалы",
        "Объекты", "Профиль", "Игроки", "Приколюхи", "Настройки",
        "Сессия", "Моды", "Комната", "Фарм"
    };
    const char* const* tabs = (opt_menu_layout == 1) ? tabs_modern : tabs_classic;

    ImU32 whiteA = podval_ui::scaleAlpha(podval_ui::kWhite, anim);
    ImU32 textA  = podval_ui::scaleAlpha(podval_ui::kText,  anim);
    ImU32 greyA  = podval_ui::scaleAlpha(podval_ui::kGrey,  anim);
    ImU32 mutedA = podval_ui::scaleAlpha(podval_ui::kMuted, anim);

    {

        dl->AddRectFilled(P(21.f, 22.f), P(59.f, 60.f), IM_COL32(255, 255, 255, (int)(20.f * anim)), 11.f * k);
        if (watermark::logoTex) {
            dl->AddImageRounded(watermark::logoTex, P(22.f, 23.f), P(58.f, 59.f), ImVec2(0, 0), ImVec2(1, 1), whiteA, 10.f * k);
        }
        dl->AddRect(P(21.f, 22.f), P(59.f, 60.f), podval_ui::shade(255, (int)(44.f * anim)), 11.f * k, 0, 1.0f);

        ImVec2 brSz = font->CalcTextSizeA(18.5f * k, FLT_MAX, 0.f, "ElementMOD");
        podval_ui::drawTextEx(dl, font, 18.5f * k, ImVec2(P(67.f, 0.f).x, P(0.f, 41.f).y - brSz.y * 0.5f), whiteA, "ElementMOD", true);

        struct NavRow {
            bool isHeader;
            int tabIdx;
            const char* label;
            const char* icon;
        };

        NavRow navRows[20];
        int navCount = 0;
        auto pushHdr = [&](const char* title) { navRows[navCount++] = { true, -1, title, nullptr }; };
        auto pushTab = [&](int tidx, const char* ic) { navRows[navCount++] = { false, tidx, tabs[tidx], ic }; };

        pushHdr("ГАРАЖ");
        pushTab(0, is_pro ? fa::shield : fa::unlock);
        pushTab(2, fa::car);
        pushTab(3, fa::fire);
        pushTab(1, fa::location);

        pushHdr("ВИЗУАЛЫ");
        pushTab(4, fa::eye);
        pushTab(11, fa::magic);

        pushHdr("ОНЛАЙН");
        pushTab(7, fa::users);
        pushTab(12, fa::compass);
        pushTab(13, fa::bolt);
        pushTab(5, fa::cube);
        if (opt_menu_layout == 1) {
            pushTab(6, fa::user);
            pushTab(8, fa::bolt);
        } else {
            pushTab(6, fa::bolt);
        }

        pushHdr("СИСТЕМА");
        if (opt_menu_layout == 1) {
            pushTab(9, fa::cogs);
        } else {
            pushTab(8, fa::cogs);
            pushTab(9, fa::crown);
        }
        pushTab(10, fa::key);

        float sb_top = 74.f;
        float sb_bot = 420.f;
        float sb_view_h = (sb_bot - sb_top) * k;

        static int s_last_sb_tab = -1;
        float curY = 0.f;
        float activeRowTop = 0.f, activeRowBot = 0.f;
        for (int r = 0; r < navCount; ++r) {
            float rh = navRows[r].isHeader ? 20.f : 34.f;
            if (!navRows[r].isHeader && navRows[r].tabIdx == tab) {
                activeRowTop = curY * k;
                activeRowBot = (curY + rh) * k;
            }
            curY += rh + 2.f;
        }
        float sb_total_h = curY * k;
        float sb_max_scroll = sb_total_h - sb_view_h;
        if (sb_max_scroll < 0.f) sb_max_scroll = 0.f;

        if (s_last_sb_tab != tab) {
            s_last_sb_tab = tab;
            if (activeRowTop < sb_scroll) sb_scroll = activeRowTop;
            else if (activeRowBot > sb_scroll + sb_view_h) sb_scroll = activeRowBot - sb_view_h;
        }
        if (sb_scroll < 0.f) { sb_scroll = 0.f; sb_scroll_vel = 0.f; }
        if (sb_scroll > sb_max_scroll) { sb_scroll = sb_max_scroll; sb_scroll_vel = 0.f; }

        dl->PushClipRect(P(4.f, sb_top), P(185.f, sb_bot), true);
        float ry = sb_top * k - sb_scroll;
        for (int r = 0; r < navCount; ++r) {
            const NavRow& row = navRows[r];
            if (row.isHeader) {
                float hh = 20.f * k;
                if (oy + ry + hh >= P(0.f, sb_top).y && oy + ry <= P(0.f, sb_bot).y) {
                    podval_ui::drawTextEx(dl, font, 10.5f * k, ImVec2(P(24.f, 0.f).x, oy + ry + 4.f * k),
                                          mutedA, row.label, true);
                }
                ry += hh + 2.f * k;
            } else {
                float bh = 34.f * k;
                float bx0 = P(14.f, 0.f).x;
                float bx1 = P(173.f, 0.f).x;
                float by0 = oy + ry;
                float by1 = by0 + bh;
                if (by1 >= P(0.f, sb_top).y && by0 <= P(0.f, sb_bot).y) {
                    bool isAct = (tab == row.tabIdx);
                    bool hov = inside(io_mx, io_my, bx0, by0, bx1, by1) &&
                               inside(io_mx, io_my, P(0.f, sb_top).x, P(0.f, sb_top).y, P(186.f, sb_bot).x, P(186.f, sb_bot).y);

                    if (isAct || hov) {
                        float pillRad = 11.f * k;

                        ImU32 bg = isAct
                            ? (use_theme_acc ? IM_COL32(acc_r, acc_g, acc_b, (int)(32.f * anim))
                                             : IM_COL32(255, 255, 255, (int)(26.f * anim)))
                            : IM_COL32(255, 255, 255, (int)(12.f * anim));
                        dl->AddRectFilled(ImVec2(bx0, by0), ImVec2(bx1, by1), bg, pillRad);
                        ImU32 brd = isAct
                            ? (use_theme_acc ? IM_COL32(acc_r, acc_g, acc_b, (int)(78.f * anim))
                                             : IM_COL32(255, 255, 255, (int)(38.f * anim)))
                            : IM_COL32(255, 255, 255, (int)(18.f * anim));
                        dl->AddRect(ImVec2(bx0, by0), ImVec2(bx1, by1), brd, pillRad, 0, 1.0f);
                    }

                    ImU32 col = isAct ? whiteA : (hov ? textA : greyA);
                    if (iconFont && row.icon) {
                        float isz = 13.5f * k;
                        ImVec2 iz = iconFont->CalcTextSizeA(isz, FLT_MAX, 0.f, row.icon);
                        dl->AddText(iconFont, isz, ImVec2(bx0 + 18.f * k - iz.x * 0.5f, by0 + (bh - iz.y) * 0.5f),
                                    isAct ? accCol : col, row.icon);
                    }

                    float lblMaxX = bx1 - (isAct ? 22.f * k : 10.f * k);
                    if ((row.tabIdx == 11 || row.tabIdx == 13) && !is_pp) lblMaxX = bx1 - 44.f * k;
                    dl->PushClipRect(ImVec2(bx0 + 34.f * k, by0), ImVec2(lblMaxX, by1), true);
                    ImVec2 tz = font->CalcTextSizeA(14.5f * k, FLT_MAX, 0.f, row.label);
                    podval_ui::drawTextEx(dl, font, 14.5f * k, ImVec2(bx0 + 35.f * k, by0 + (bh - tz.y) * 0.5f),
                                          col, row.label, isAct);
                    dl->PopClipRect();

                    if ((row.tabIdx == 11 || row.tabIdx == 13) && !is_pp) {
                        const char* pp = OBF_STR("PRO+");
                        ImVec2 psz = font->CalcTextSizeA(9.2f * k, FLT_MAX, 0.f, pp);
                        float pw_b = psz.x + 8.f * k;
                        float ph_b = 15.f * k;
                        float px_b = bx1 - pw_b - (isAct ? 14.f * k : 6.f * k);
                        float py_b = by0 + (bh - ph_b) * 0.5f;
                        dl->AddRectFilled(ImVec2(px_b, py_b), ImVec2(px_b + pw_b, py_b + ph_b),
                                          IM_COL32(255, 255, 255, (int)(26.f * anim)), 4.f * k);
                        dl->AddRect(ImVec2(px_b, py_b), ImVec2(px_b + pw_b, py_b + ph_b),
                                    IM_COL32(255, 255, 255, (int)(85.f * anim)), 4.f * k, 0, 0.9f);
                        podval_ui::drawTextCentered(dl, font, 9.2f * k, ImVec2(px_b + pw_b * 0.5f, py_b + ph_b * 0.5f),
                                                    whiteA, pp, true);
                    }

                    if (isAct) {
                        ImVec2 dotC(bx1 - 12.f * k, by0 + bh * 0.5f);
                        dl->AddCircleFilled(dotC, 4.6f * k, IM_COL32(acc_r, acc_g, acc_b, (int)(45.f * anim)), 16);
                        dl->AddCircleFilled(dotC, 2.3f * k, accCol, 16);
                    }

                    if (mtap && hov) {
                        ui_sound::tab();
                        set_tab(row.tabIdx);
                        scroll = 0.f;
                        scroll_vel = 0.f;
                        mtap = false;
                    }
                }
                ry += bh + 2.f * k;
            }
        }
        dl->PopClipRect();

        if (sb_max_scroll > 2.f) {
            float trH = sb_view_h;
            float thH = trH * (trH / sb_total_h);
            if (thH < 24.f * k) thH = 24.f * k;
            float thY = P(0.f, sb_top).y + (trH - thH) * (sb_scroll / sb_max_scroll);
            dl->AddRectFilled(ImVec2(P(182.f, 0.f).x, thY), ImVec2(P(184.5f, 0.f).x, thY + thH),
                              podval_ui::shade(255, (int)(62.f * anim)), 1.5f * k);
        }

        dl->AddLine(P(16.f, 424.f), P(171.f, 424.f), podval_ui::shade(255, (int)(26.f * anim)), 1.0f);
        bool footHov = inside(io_mx, io_my, P(12.f, 432.f).x, P(12.f, 432.f).y, P(175.f, 484.f).x, P(175.f, 484.f).y);
        if (footHov) {
            dl->AddRectFilled(P(12.f, 432.f), P(175.f, 484.f), IM_COL32(255, 255, 255, (int)(12.f * anim)), 11.f * k);
        }

        const char* tierTitle = is_pp ? OBF_STR("PRO+") : (is_pro ? OBF_STR("PRO") : OBF_STR("FREE"));
        podval_ui::drawTextEx(dl, font, 14.5f * k, P(24.f, 440.f), whiteA, tierTitle, true);
        char footSub[48];
        if (is_pro) {
            if (auth_guard::isLifetimePlan()) snprintf(footSub, sizeof(footSub), "Навсегда");
            else snprintf(footSub, sizeof(footSub), "Осталось: %d дн.", auth_guard::getDaysLeft());
        } else {
            snprintf(footSub, sizeof(footSub), "Бесплатная");
        }
        podval_ui::drawTextEx(dl, font, 11.8f * k, P(24.f, 461.f), greyA, footSub, false);
        if (mtap && footHov) {
            set_tab(opt_menu_layout == 1 ? 0 : 9);
            mtap = false;
        }
    }

    bool is_search_mode = !g_menu_search_query.empty();
    {
        const char* activeTitle = is_search_mode ? "Поиск" : tabs[tab];
        ImVec2 atSz = font->CalcTextSizeA(15.5f * k, FLT_MAX, 0.f, activeTitle);
        float pillW = fmaxf(108.f * k, atSz.x + 32.f * k);
        if (pillW > 210.f * k) pillW = 210.f * k;
        float pillH = 36.f * k;
        float pillX = P(204.f, 0.f).x;
        float pillY = P(0.f, 19.f).y;

        dl->AddRectFilled(ImVec2(pillX, pillY), ImVec2(pillX + pillW, pillY + pillH),
                          IM_COL32(255, 255, 255, (int)(18.f * anim)), 10.f * k);
        dl->AddRect(ImVec2(pillX, pillY), ImVec2(pillX + pillW, pillY + pillH),
                    IM_COL32(255, 255, 255, (int)(38.f * anim)), 10.f * k, 0, 1.0f);
        dl->PushClipRect(ImVec2(pillX + 6.f * k, pillY), ImVec2(pillX + pillW - 6.f * k, pillY + pillH), true);
        podval_ui::drawTextCentered(dl, font, 15.5f * k, ImVec2(pillX + pillW * 0.5f, pillY + pillH * 0.5f),
                                    whiteA, activeTitle, true);
        dl->PopClipRect();

        float clsSz = 34.f * k;
        float clsX  = P(782.f, 0.f).x - clsSz;
        float clsY  = P(0.f, 20.f).y;
        bool clsHov = inside(io_mx, io_my, clsX, clsY, clsX + clsSz, clsY + clsSz);
        podval_ui::drawCloseBtn(dl, clsX, clsY, clsSz, clsHov, anim, k);
        if (mtap && clsHov) {
            ui_sound::close();
            visible = false;
            mtap = false;
        }

        float srchH = 34.f * k;
        float srchY = P(0.f, 20.f).y;
        float srchRight = clsX - 10.f * k;
        float srchLeft  = fmaxf(pillX + pillW + 14.f * k, srchRight - 220.f * k);
        if (srchRight - srchLeft > 105.f * k) {
            bool srchHov = inside(io_mx, io_my, srchLeft, srchY, srchRight, srchY + srchH);
            dl->AddRectFilled(ImVec2(srchLeft, srchY), ImVec2(srchRight, srchY + srchH),
                              IM_COL32(255, 255, 255, (int)((is_search_mode ? 24.f : (srchHov ? 20.f : 12.f)) * anim)), 10.f * k);
            dl->AddRect(ImVec2(srchLeft, srchY), ImVec2(srchRight, srchY + srchH),
                        is_search_mode ? IM_COL32(acc_r, acc_g, acc_b, (int)(92.f * anim))
                                       : IM_COL32(255, 255, 255, (int)(32.f * anim)), 10.f * k, 0, 1.0f);

            if (iconFont) {
                ImVec2 iz = iconFont->CalcTextSizeA(12.5f * k, FLT_MAX, 0.f, fa::search);
                dl->AddText(iconFont, 12.5f * k, ImVec2(srchLeft + 11.f * k, srchY + (srchH - iz.y) * 0.5f),
                            is_search_mode ? accCol : greyA, fa::search);
            }

            float clrSz = is_search_mode ? (24.f * k) : 0.f;
            float txtR  = srchRight - (is_search_mode ? (clrSz + 8.f * k) : 10.f * k);
            dl->PushClipRect(ImVec2(srchLeft + 28.f * k, srchY), ImVec2(txtR, srchY + srchH), true);
            const char* sTxt = is_search_mode ? g_menu_search_query.c_str() : "Поиск функций...";
            ImVec2 stz = font->CalcTextSizeA(13.2f * k, FLT_MAX, 0.f, sTxt);
            podval_ui::drawTextEx(dl, font, 13.2f * k, ImVec2(srchLeft + 29.f * k, srchY + (srchH - stz.y) * 0.5f),
                                  is_search_mode ? whiteA : mutedA, sTxt, false);
            dl->PopClipRect();

            bool hitClear = false;
            if (is_search_mode) {
                float cx0 = srchRight - clrSz - 5.f * k;
                float cy0 = srchY + (srchH - clrSz) * 0.5f;
                bool cHov = inside(io_mx, io_my, cx0, cy0, cx0 + clrSz, cy0 + clrSz);
                podval_ui::drawCloseBtn(dl, cx0, cy0, clrSz, cHov, anim, k * 0.8f);
                if (mtap && cHov) {
                    g_menu_search_query.clear();
                    scroll = 0.f;
                    scroll_vel = 0.f;
                    hitClear = true;
                    mtap = false;
                }
            }
            if (mtap && !hitClear && srchHov) {
                openAndroidKeyboard(KB_TARGET_MENU_SEARCH, g_menu_search_query, "Поиск по меню", 0);
                mtap = false;
            }
        }
    }

    float cx_base = P(204.f, 0.f).x;
    float cw = P(782.f, 0.f).x - cx_base;
    float ctop = P(0.f, 68.f).y;

    static int last_anim_tab = 0;
    static float content_slide = 0.f;
    if (tab != last_anim_tab) {
        content_slide = (tab > last_anim_tab) ? 1.f : -1.f;
        last_anim_tab = tab;
    }
    {
        float sk = 13.f * dt;
        if (sk > 1.f) sk = 1.f;
        content_slide -= content_slide * sk;
        if (fabsf(content_slide) < 0.005f) content_slide = 0.f;
    }
    float cx = cx_base + content_slide * cw * 0.16f;

    bool show_free_subtabs = (tab == 0 && !is_pro && !is_search_mode);
    float subbar_h = 30.f * k;
    if (show_free_subtabs) {
        struct SubTabInfo { const char* title; const char* icon; };
        SubTabInfo subtabs_list[5] = {
            { "Дрифт", fa::fire },
            { "Стены & ТП", fa::ghost },
            { "Машина", fa::car },
            { "Визуалы", fa::eye },
            { "Моды", fa::magic }
        };
        float sub_gap = 6.f * k;
        float sub_w = (cw - 4.f * sub_gap) / 5.f;
        for (int s = 0; s < 5; ++s) {
            float sx = cx_base + s * (sub_w + sub_gap);
            float sy = ctop;
            bool s_act = (sub == s);
            bool s_hov = inside(io_mx, io_my, sx, sy, sx + sub_w, sy + subbar_h);
            ImU32 s_bg = s_act ? accCol : IM_COL32(255, 255, 255, (int)((s_hov ? 24.f : 12.f) * anim));
            dl->AddRectFilled(ImVec2(sx, sy), ImVec2(sx + sub_w, sy + subbar_h), s_bg, 9.f * k);
            if (!s_act) {
                dl->AddRect(ImVec2(sx, sy), ImVec2(sx + sub_w, sy + subbar_h),
                            IM_COL32(255, 255, 255, (int)(30.f * anim)), 9.f * k, 0, 1.0f);
            }
            ImU32 tCol = s_act ? knobCol : whiteA;
            podval_ui::drawTextCentered(dl, font, 12.5f * k, ImVec2(sx + sub_w * 0.5f, sy + subbar_h * 0.5f),
                                        tCol, subtabs_list[s].title, s_act);
            if (mtap && s_hov) {
                sub = s;
                scroll = 0.f;
                scroll_vel = 0.f;
                mtap = false;
            }
        }
    }

    float fty = show_free_subtabs ? (ctop + subbar_h + 10.f * k) : ctop;
    float view_bot = P(0.f, kCanvasH - 12.f).y;
    dl->PushClipRect(ImVec2(P(190.f, 0.f).x, fty), ImVec2(P(kCanvasW - 2.f, 0.f).x, view_bot), true);

    float cgap = 12.f * k;
    float cell_w = (cw - cgap) * 0.5f;
    float cell_h = 62.f * k;
    float set_h  = 34.f * k;
    float set_pad = 6.f * k;

    static float tog_anim[64] = { 0.f };
    static float set_bool_anim[64][16] = { { 0.f } };
    static float exp_a[64] = { 0.f };
    static int exp_key = -1;
    int ekey = is_search_mode ? (2000 + (int)g_menu_search_query.size()) : ((tab == 0 && !is_pro) ? (1000 + sub) : tab);
    if (ekey != exp_key) { exp_key = ekey; for (int i = 0; i < 64; ++i) exp_a[i] = 0.f; scroll = 0.f; scroll_vel = 0.f; }

    static float cascade_t = 0.f;
    static int cascade_key = -1;
    if (ekey != cascade_key) { cascade_key = ekey; cascade_t = 0.f; }
    cascade_t += dt;

    bool has_slider_bubble = false;
    float bubble_cx = 0.f, bubble_top_y = 0.f;
    std::string bubble_label;

    cell cs[64];
    int nc = 0;
    static std::string s_srch_names[64];
    static std::string s_srch_descs[64];
    if (!is_search_mode) {
        nc = build_cells(cs);
    } else {
        auto toLowerUtf8 = [](const std::string& src) -> std::string {
            std::string out;
            out.reserve(src.size());
            for (size_t idx = 0; idx < src.size(); ++idx) {
                unsigned char c0 = (unsigned char)src[idx];
                if (c0 < 0x80) {
                    out += (char)tolower(c0);
                } else if (c0 == 0xD0 && idx + 1 < src.size()) {
                    unsigned char c1 = (unsigned char)src[idx + 1];
                    if (c1 >= 0x90 && c1 <= 0x9F)      { out += (char)0xD0; out += (char)(c1 + 0x20); idx++; }
                    else if (c1 >= 0xA0 && c1 <= 0xAF) { out += (char)0xD1; out += (char)(c1 - 0x20); idx++; }
                    else if (c1 == 0x81)               { out += (char)0xD1; out += (char)0x91; idx++; }
                    else out += (char)c0;
                } else {
                    out += (char)c0;
                }
            }
            return out;
        };

        std::string ql = toLowerUtf8(g_menu_search_query);
        int saved_tab = tab, saved_sub = sub;
        cell tmp[64];
        std::vector<std::string> seenNames;
        auto collectMatching = [&](int maxItems) {
            int cnt = build_cells(tmp);
            for (int m = 0; m < cnt && nc < maxItems; ++m) {
                if (!tmp[m].name || tmp[m].is_separator) continue;
                std::string nm = tmp[m].name;
                std::string ds = tmp[m].desc ? tmp[m].desc : "";
                if (toLowerUtf8(nm).find(ql) != std::string::npos || toLowerUtf8(ds).find(ql) != std::string::npos) {
                    bool dup = false;
                    for (const auto& p : seenNames) if (p == nm) { dup = true; break; }
                    if (!dup) {
                        seenNames.push_back(nm);
                        s_srch_names[nc] = nm;
                        s_srch_descs[nc] = ds;
                        cs[nc] = tmp[m];
                        cs[nc].name = s_srch_names[nc].c_str();
                        cs[nc].desc = s_srch_descs[nc].c_str();
                        nc++;
                    }
                }
            }
        };
        if (!is_pro) {
            tab = 0;
            for (int sIdx = 0; sIdx < 5; ++sIdx) { sub = sIdx; collectMatching(60); }
            for (int tIdx = 1; tIdx < 13; ++tIdx) { tab = tIdx; sub = 0; collectMatching(60); }
        } else {
            for (int tIdx = 0; tIdx < 13; ++tIdx) { tab = tIdx; sub = 0; collectMatching(60); }
        }
        tab = saved_tab;
        sub = saved_sub;
        build_cells(tmp);
    }

    g_room_tab_open.store(visible && tab == 12 && !is_search_mode, std::memory_order_relaxed);
    float col_y[2] = { fty, fty };
    if (tab == 12 && !is_search_mode) {
        RoomLiveInfo ri;
        {
            std::lock_guard<std::mutex> lock(g_roomInfoMutex);
            ri = g_roomInfo;
        }
        float fy = fty - scroll;
        float gap = 10.f * k;
        float col_w = (cw - gap) * 0.5f;
        float rnd = 15.f * k;

        auto drawCompactBtn = [&](float bx, float by, float bw, float bh, const char* lbl, bool enabled, bool primary = false) -> bool {
            bool hov = enabled && inside(io_mx, io_my, bx, by, bx + bw, by + bh);
            podval_ui::drawButton(dl, font, bx, by, bw, bh, 8.f * k, lbl, 12.f * k, primary && enabled, hov, enabled ? anim : (anim * 0.45f), accCol, knobCol);
            if (mtap && hov) { mtap = false; return true; }
            return false;
        };

        {
            std::string rname = ri.inRoom ? (ri.name.empty() ? "(без имени)" : ri.name) : "Вы сейчас не в комнате";
            float btn_w = 104.f * k, btn_h = 28.f * k;
            float text_wrap = cw - 30.f * k - (ri.inRoom && !ri.name.empty() ? (btn_w + 12.f * k) : 0.f);
            ImVec2 nsz = font->CalcTextSizeA(15.f * k, text_wrap, text_wrap, rname.c_str());
            float card_h = fmaxf(62.f * k, 36.f * k + nsz.y);

            podval_ui::drawInnerCard(dl, cx, fy, cw, card_h, rnd, false, false, 0.f, anim, accCol);
            podval_ui::drawTextEx(dl, font, 10.5f * k, ImVec2(cx + 15.f * k, fy + 10.f * k), greyA, "НАЗВАНИЕ КОМНАТЫ", true);
            dl->AddText(font, 15.f * k, ImVec2(cx + 15.f * k, fy + 28.f * k), whiteA, rname.c_str(), nullptr, text_wrap);
            if (ri.inRoom && !ri.name.empty()) {
                if (drawCompactBtn(cx + cw - btn_w - 12.f * k, fy + (card_h - btn_h) * 0.5f, btn_w, btn_h, "Копировать", true, false)) {
                    copyToClipboard(ri.name, "Название комнаты");
                }
            }
            fy += card_h + gap;
        }

        {
            float card_h = 62.f * k;
            podval_ui::drawInnerCard(dl, cx, fy, col_w, card_h, rnd, false, false, 0.f, anim, accCol);
            std::string p_txt = ri.inRoom ? (std::to_string(ri.playerCount) + " из " + std::to_string(ri.maxPlayers) + " макс.") : "Нет активной комнаты";
            podval_ui::drawTextEx(dl, font, 10.5f * k, ImVec2(cx + 15.f * k, fy + 10.f * k), greyA, "ИГРОКИ В КОМНАТЕ", true);
            podval_ui::drawTextEx(dl, font, 15.f * k, ImVec2(cx + 15.f * k, fy + 31.f * k), whiteA, p_txt.c_str(), true);

            float rx = cx + col_w + gap;
            podval_ui::drawInnerCard(dl, rx, fy, col_w, card_h, rnd, false, false, 0.f, anim, accCol);
            std::string pass_txt = !ri.inRoom ? "Зайди в комнату" : (ri.password.empty() ? "Пароля нет" : ri.password);
            podval_ui::drawTextEx(dl, font, 10.5f * k, ImVec2(rx + 15.f * k, fy + 10.f * k), greyA, "ПАРОЛЬ КОМНАТЫ", true);
            podval_ui::drawTextEx(dl, font, 15.f * k, ImVec2(rx + 15.f * k, fy + 31.f * k), whiteA, pass_txt.c_str(), true);
            if (ri.inRoom && !ri.password.empty()) {
                float pbw = 88.f * k, pbh = 26.f * k;
                if (drawCompactBtn(rx + col_w - pbw - 12.f * k, fy + (card_h - pbh) * 0.5f, pbw, pbh, "Копировать", true, false)) {
                    copyToClipboard(ri.password, "Пароль комнаты");
                }
            }
            fy += card_h + gap;
        }

        {
            float card_h = 62.f * k;
            podval_ui::drawInnerCard(dl, cx, fy, col_w, card_h, rnd, false, false, 0.f, anim, accCol);
            ImU32 pingCol = podval_ui::scaleAlpha(getPingColor(ri.connected, ri.pingMs), anim);
            std::string pingStr = formatPingText(ri.connected, ri.pingMs);
            podval_ui::drawTextEx(dl, font, 10.5f * k, ImVec2(cx + 15.f * k, fy + 10.f * k), greyA, "ПИНГ PHOTON", true);
            dl->AddCircleFilled(ImVec2(cx + 20.f * k, fy + 40.f * k), 3.8f * k, pingCol, 14);
            podval_ui::drawTextEx(dl, font, 14.5f * k, ImVec2(cx + 30.f * k, fy + 32.f * k), whiteA, pingStr.c_str(), true);

            int activeBars = 0;
            if (ri.connected && ri.pingMs >= 0) {
                if (ri.pingMs <= 60) activeBars = 4;
                else if (ri.pingMs <= 110) activeBars = 3;
                else if (ri.pingMs <= 180) activeBars = 2;
                else activeBars = 1;
            }
            float barW = 4.f * k, barGap = 3.f * k;
            float bx0 = cx + col_w - 14.f * k - (4.f * barW + 3.f * barGap);
            float byBase = fy + card_h - 14.f * k;
            for (int b = 0; b < 4; ++b) {
                float bh = (7.f + b * 4.5f) * k;
                float bx = bx0 + b * (barW + barGap);
                dl->AddRectFilled(ImVec2(bx, byBase - bh), ImVec2(bx + barW, byBase),
                                  (b < activeBars) ? pingCol : IM_COL32(255, 255, 255, (int)(26.f * anim)), 1.5f * k);
            }

            float rx = cx + col_w + gap;
            podval_ui::drawInnerCard(dl, rx, fy, col_w, card_h, rnd, ri.inRoom && ri.isMasterClient, false, 0.f, anim, accCol);
            std::string role_txt = !ri.inRoom ? (ri.connected ? "В лобби (В сети)" : "Оффлайн")
                                              : (ri.isMasterClient ? "ХОСТ (Админ)" : "Игрок (Клиент)");
            podval_ui::drawTextEx(dl, font, 10.5f * k, ImVec2(rx + 15.f * k, fy + 10.f * k), greyA, "СТАТУС В КОМНАТЕ", true);
            podval_ui::drawTextEx(dl, font, 14.5f * k, ImVec2(rx + 15.f * k, fy + 32.f * k), whiteA, role_txt.c_str(), true);
            if (ri.inRoom && !ri.isMasterClient) {
                float mbw = 96.f * k, mbh = 26.f * k;
                if (drawCompactBtn(rx + col_w - mbw - 12.f * k, fy + (card_h - mbh) * 0.5f, mbw, mbh, "Стать хостом", true, true)) {
                    makeMeMaster();
                }
            }
            fy += card_h + gap;
        }

        {
            float card_h = 62.f * k;
            float b_w = 84.f * k, b_h = 26.f * k;
            podval_ui::drawInnerCard(dl, cx, fy, col_w, card_h, rnd, false, false, 0.f, anim, accCol);
            std::string v_txt = !ri.inRoom ? "Не в комнате" : (ri.isVisible ? "Видна всем" : "Скрыта");
            podval_ui::drawTextEx(dl, font, 10.5f * k, ImVec2(cx + 15.f * k, fy + 10.f * k), greyA, "ВИДНА В СПИСКЕ", true);
            podval_ui::drawTextEx(dl, font, 14.5f * k, ImVec2(cx + 15.f * k, fy + 32.f * k),
                                  ri.inRoom ? (ri.isVisible ? IM_COL32(120, 235, 155, (int)(255.f * anim)) : IM_COL32(255, 125, 125, (int)(255.f * anim))) : whiteA,
                                  v_txt.c_str(), true);
            if (ri.inRoom && drawCompactBtn(cx + col_w - b_w - 12.f * k, fy + (card_h - b_h) * 0.5f, b_w, b_h, ri.isVisible ? "Скрыть" : "Показать", true)) {
                g_room_cmd_set_visible.store(ri.isVisible ? 0 : 1, std::memory_order_release);
            }

            float rx = cx + col_w + gap;
            podval_ui::drawInnerCard(dl, rx, fy, col_w, card_h, rnd, false, false, 0.f, anim, accCol);
            std::string o_txt = !ri.inRoom ? "Не в комнате" : (ri.isOpen ? "Открыта" : "Закрыта");
            podval_ui::drawTextEx(dl, font, 10.5f * k, ImVec2(rx + 15.f * k, fy + 10.f * k), greyA, "ВХОД В КОМНАТУ", true);
            podval_ui::drawTextEx(dl, font, 14.5f * k, ImVec2(rx + 15.f * k, fy + 32.f * k),
                                  ri.inRoom ? (ri.isOpen ? IM_COL32(120, 235, 155, (int)(255.f * anim)) : IM_COL32(255, 125, 125, (int)(255.f * anim))) : whiteA,
                                  o_txt.c_str(), true);
            if (ri.inRoom && drawCompactBtn(rx + col_w - b_w - 12.f * k, fy + (card_h - b_h) * 0.5f, b_w, b_h, ri.isOpen ? "Закрыть" : "Открыть", true)) {
                g_room_cmd_set_open.store(ri.isOpen ? 0 : 1, std::memory_order_release);
            }
            fy += card_h + gap;
        }

        {
            float card_h = 84.f * k;
            podval_ui::drawInnerCard(dl, cx, fy, cw, card_h, rnd, false, false, 0.f, anim, accCol);
            int cur_mp = (int)lroundf(opt_room_custom_max_players);
            if (cur_mp < 1) cur_mp = 1;
            if (cur_mp > 199) cur_mp = 199;
            podval_ui::drawTextEx(dl, font, 10.5f * k, ImVec2(cx + 15.f * k, fy + 11.f * k), greyA, "МАКСИМУМ ИГРОКОВ (ДО 199)", true);

            float abw = 104.f * k, abh = 28.f * k;
            float vboxW = 46.f * k, vboxH = 24.f * k;
            float sl_x = cx + 16.f * k;
            float sl_w = cw - 32.f * k - abw - vboxW - 26.f * k;
            float sl_y = fy + 53.f * k;

            static bool s_room_sl_drag = false;
            if (press && inside(io_mx, io_my, sl_x - 14.f * k, sl_y - 20.f * k, sl_x + sl_w + 14.f * k, sl_y + 20.f * k)) s_room_sl_drag = true;
            if (!down) s_room_sl_drag = false;
            if (down && s_room_sl_drag) {
                touch_drag = false;
                float t = fmaxf(0.f, fminf(1.f, (io_mx - sl_x) / sl_w));
                opt_room_custom_max_players = (float)(1 + (int)lroundf(t * 198.f));
                cur_mp = (int)lroundf(opt_room_custom_max_players);
            }
            float frac = fmaxf(0.f, fminf(1.f, (opt_room_custom_max_players - 1.f) / 198.f));
            float tx = sl_x + sl_w * frac;
            dl->AddLine(ImVec2(sl_x, sl_y), ImVec2(sl_x + sl_w, sl_y), IM_COL32(255, 255, 255, (int)(44.f * anim)), 2.5f * k);
            dl->AddLine(ImVec2(sl_x, sl_y), ImVec2(tx, sl_y), accCol, 2.5f * k);
            dl->AddCircleFilled(ImVec2(tx, sl_y), (s_room_sl_drag ? 6.5f : 5.2f) * k, accCol, 20);

            float vx = sl_x + sl_w + 12.f * k;
            float vy = sl_y - vboxH * 0.5f;
            dl->AddRectFilled(ImVec2(vx, vy), ImVec2(vx + vboxW, vy + vboxH), IM_COL32(255, 255, 255, (int)(16.f * anim)), 6.f * k);
            dl->AddRect(ImVec2(vx, vy), ImVec2(vx + vboxW, vy + vboxH), IM_COL32(255, 255, 255, (int)(36.f * anim)), 6.f * k, 0, 1.0f);
            char mpBuf[16];
            snprintf(mpBuf, sizeof(mpBuf), "%d", cur_mp);
            podval_ui::drawTextCentered(dl, font, 12.5f * k, ImVec2(vx + vboxW * 0.5f, sl_y), whiteA, mpBuf, true);

            if (drawCompactBtn(cx + cw - abw - 14.f * k, sl_y - abh * 0.5f, abw, abh, "Применить", true, true)) {
                opt_room_custom_max_on_create = true;
                g_room_cmd_set_max_players.store(cur_mp, std::memory_order_release);
            }
            fy += card_h + gap;
        }
        col_y[0] = col_y[1] = fy + scroll;
        nc = 0;
    }

    if (tab == 13 && !is_search_mode) {
        if (!is_pp) {
            float fy = fty - scroll;
            float gap = 10.f * k;
            float rnd = 15.f * k;
            float card_h = 138.f * k;
            podval_ui::drawInnerCard(dl, cx, fy, cw, card_h, rnd, true, false, 0.f, anim, accCol);
            podval_ui::drawTextCentered(dl, font, 11.f * k, ImVec2(cx + cw * 0.5f, fy + 24.f * k), greyA, OBF_STR("ТОЛЬКО ДЛЯ ПОДПИСКИ PRO+"), true);
            podval_ui::drawTextCentered(dl, font, 16.5f * k, ImVec2(cx + cw * 0.5f, fy + 50.f * k), whiteA, OBF_STR("Вкладка «Фарм» доступна только с PRO+"), true);
            podval_ui::drawTextCentered(dl, font, 12.f * k, ImVec2(cx + cw * 0.5f, fy + 74.f * k), greyA, OBF_STR("Активируйте PRO+ ключ или приобретите подписку у @matveu_zov"), false);

            float bw = 196.f * k, bh = 32.f * k;
            float bx = cx + (cw - bw) * 0.5f;
            float by = fy + 94.f * k;
            bool hov = inside(io_mx, io_my, bx, by, bx + bw, by + bh);
            podval_ui::drawButton(dl, font, bx, by, bw, bh, 9.f * k, OBF_STR("Купить PRO+ (@matveu_zov)"), 12.5f * k, true, hov, anim, accCol, knobCol);
            if (mtap && hov) {
                mtap = false;
                actBuyProPlusTg();
            }

            fy += card_h + gap;
            col_y[0] = col_y[1] = fy + scroll;
            nc = 0;
        } else {
        static bool s_farm_auto_fetched = false;
        if (!s_farm_auto_fetched && !farm_goals::g_state.refreshing.load(std::memory_order_relaxed)) {
            s_farm_auto_fetched = true;
            farm_goals::refreshStatsAsync();
        }

        bool isRunning = farm_goals::g_state.running.load(std::memory_order_relaxed);
        bool isRefreshing = farm_goals::g_state.refreshing.load(std::memory_order_relaxed);
        int sentCnt = farm_goals::g_state.sentRequests.load(std::memory_order_relaxed);
        int totCnt = farm_goals::g_state.totalRequests.load(std::memory_order_relaxed);
        int tgVal = -1, mgVal = -1;
        std::string stTxt;
        {
            std::lock_guard<std::mutex> lk(farm_goals::g_state.mtx);
            tgVal = farm_goals::g_state.liveTotalGoals;
            mgVal = farm_goals::g_state.liveMonthGoals;
            stTxt = farm_goals::g_state.statusText;
        }

        float fy = fty - scroll;
        float gap = 10.f * k;
        float col_w = (cw - gap) * 0.5f;
        float rnd = 15.f * k;

        auto drawCompactBtn = [&](float bx, float by, float bw, float bh, const char* lbl, bool enabled, bool primary = false) -> bool {
            bool hov = enabled && inside(io_mx, io_my, bx, by, bx + bw, by + bh);
            podval_ui::drawButton(dl, font, bx, by, bw, bh, 8.f * k, lbl, 12.f * k, primary && enabled, hov, enabled ? anim : (anim * 0.45f), accCol, knobCol);
            if (mtap && hov) { mtap = false; return true; }
            return false;
        };

        {
            float card_h = 66.f * k;
            podval_ui::drawInnerCard(dl, cx, fy, col_w, card_h, rnd, true, false, 0.f, anim, accCol);
            podval_ui::drawTextEx(dl, font, 10.5f * k, ImVec2(cx + 15.f * k, fy + 10.f * k), greyA, "ЗА ВСЁ ВРЕМЯ", true);
            std::string tgStr = (tgVal >= 0) ? std::to_string(tgVal) : "—";
            podval_ui::drawTextEx(dl, font, 20.f * k, ImVec2(cx + 15.f * k, fy + 30.f * k),
                                  IM_COL32(120, 235, 155, (int)(255.f * anim)), tgStr.c_str(), true);

            float rx = cx + col_w + gap;
            podval_ui::drawInnerCard(dl, rx, fy, col_w, card_h, rnd, false, false, 0.f, anim, accCol);
            podval_ui::drawTextEx(dl, font, 10.5f * k, ImVec2(rx + 15.f * k, fy + 10.f * k), greyA, "ЗА МЕСЯЦ", true);
            std::string mgStr = (mgVal >= 0) ? std::to_string(mgVal) : "—";
            podval_ui::drawTextEx(dl, font, 20.f * k, ImVec2(rx + 15.f * k, fy + 30.f * k), whiteA, mgStr.c_str(), true);

            fy += card_h + gap;
        }

        {
            float card_h = 72.f * k;
            podval_ui::drawInnerCard(dl, cx, fy, cw, card_h, rnd, isRunning, false, 0.f, anim, accCol);
            podval_ui::drawTextEx(dl, font, 10.5f * k, ImVec2(cx + 15.f * k, fy + 10.f * k), greyA,
                                  farm_goals::g_state.farmBoth ? "СТАТУС ФАРМА (2 ЗАПР/СЕК • ЗА МЕСЯЦ И ВСЁ ВРЕМЯ)"
                                                               : "СТАТУС ФАРМА (2 ЗАПР/СЕК • ЗА ВСЁ ВРЕМЯ)", true);
            podval_ui::drawTextEx(dl, font, 14.5f * k, ImVec2(cx + 15.f * k, fy + 28.f * k), whiteA, stTxt.c_str(), true);

            float barX = cx + 15.f * k;
            float barW = cw - 30.f * k;
            float barY = fy + 54.f * k;
            float barH = 6.f * k;
            dl->AddRectFilled(ImVec2(barX, barY), ImVec2(barX + barW, barY + barH),
                              IM_COL32(255, 255, 255, (int)(26.f * anim)), 3.f * k);
            if (totCnt > 0) {
                float pFrac = fmaxf(0.f, fminf(1.f, (float)sentCnt / (float)totCnt));
                if (pFrac > 0.f) {
                    dl->AddRectFilled(ImVec2(barX, barY), ImVec2(barX + barW * pFrac, barY + barH), accCol, 3.f * k);
                }
            }
            fy += card_h + gap;
        }

        {
            float card_h = 86.f * k;
            podval_ui::drawInnerCard(dl, cx, fy, cw, card_h, rnd, false, false, 0.f, anim, accCol);
            int cur_goals = (int)lroundf(farm_goals::g_state.sliderGoals);
            if (cur_goals < 1) cur_goals = 1;
            if (cur_goals > 1000) cur_goals = 1000;
            podval_ui::drawTextEx(dl, font, 10.5f * k, ImVec2(cx + 15.f * k, fy + 11.f * k), greyA, "КОЛИЧЕСТВО ГОЛОВ (1 - 1000)", true);

            float abw = 104.f * k, abh = 28.f * k;
            float vboxW = 54.f * k, vboxH = 24.f * k;
            float sl_x = cx + 16.f * k;
            float sl_w = cw - 32.f * k - abw - vboxW - 26.f * k;
            float sl_y = fy + 54.f * k;

            static bool s_farm_sl_drag = false;
            if (!isRunning && press && inside(io_mx, io_my, sl_x - 14.f * k, sl_y - 20.f * k, sl_x + sl_w + 14.f * k, sl_y + 20.f * k)) s_farm_sl_drag = true;
            if (!down || isRunning) s_farm_sl_drag = false;
            if (down && s_farm_sl_drag && !isRunning) {
                touch_drag = false;
                float t = fmaxf(0.f, fminf(1.f, (io_mx - sl_x) / sl_w));
                farm_goals::g_state.sliderGoals = (float)(1 + (int)lroundf(t * 999.f));
                cur_goals = (int)lroundf(farm_goals::g_state.sliderGoals);
            }
            float frac = fmaxf(0.f, fminf(1.f, (farm_goals::g_state.sliderGoals - 1.f) / 999.f));
            float tx = sl_x + sl_w * frac;
            dl->AddLine(ImVec2(sl_x, sl_y), ImVec2(sl_x + sl_w, sl_y), IM_COL32(255, 255, 255, (int)(44.f * anim)), 2.5f * k);
            dl->AddLine(ImVec2(sl_x, sl_y), ImVec2(tx, sl_y), accCol, 2.5f * k);
            dl->AddCircleFilled(ImVec2(tx, sl_y), (s_farm_sl_drag ? 6.5f : 5.2f) * k, accCol, 20);

            float vx = sl_x + sl_w + 12.f * k;
            float vy = sl_y - vboxH * 0.5f;
            dl->AddRectFilled(ImVec2(vx, vy), ImVec2(vx + vboxW, vy + vboxH), IM_COL32(255, 255, 255, (int)(16.f * anim)), 6.f * k);
            dl->AddRect(ImVec2(vx, vy), ImVec2(vx + vboxW, vy + vboxH), IM_COL32(255, 255, 255, (int)(36.f * anim)), 6.f * k, 0, 1.0f);
            char gBuf[16];
            snprintf(gBuf, sizeof(gBuf), "%d", cur_goals);
            podval_ui::drawTextCentered(dl, font, 12.5f * k, ImVec2(vx + vboxW * 0.5f, sl_y), whiteA, gBuf, true);

            if (drawCompactBtn(cx + cw - abw - 14.f * k, sl_y - abh * 0.5f, abw, abh, isRunning ? "Стоп" : "Запустить", true, !isRunning)) {
                if (isRunning) {
                    farm_goals::g_state.stopRequested.store(true, std::memory_order_release);
                } else {
                    farm_goals::startFarm(cur_goals, farm_goals::g_state.farmBoth);
                }
            }
            fy += card_h + gap;
        }

        {
            float card_h = 70.f * k;
            podval_ui::drawInnerCard(dl, cx, fy, cw, card_h, rnd, false, false, 0.f, anim, accCol);
            podval_ui::drawTextEx(dl, font, 10.5f * k, ImVec2(cx + 15.f * k, fy + 10.f * k), greyA, "РЕЖИМ НАКРУТКИ", true);
            float mGap = 8.f * k;
            float mbW = (cw - 30.f * k - mGap) * 0.5f;
            float mbH = 28.f * k;
            float mbY = fy + 32.f * k;
            if (drawCompactBtn(cx + 15.f * k, mbY, mbW, mbH, "За всё время", !isRunning, !farm_goals::g_state.farmBoth)) {
                farm_goals::g_state.farmBoth = false;
            }
            if (drawCompactBtn(cx + 15.f * k + mbW + mGap, mbY, mbW, mbH, "За месяц и всё время", !isRunning, farm_goals::g_state.farmBoth)) {
                farm_goals::g_state.farmBoth = true;
            }
            fy += card_h + gap;
        }

        {
            float card_h = 74.f * k;
            podval_ui::drawInnerCard(dl, cx, fy, col_w, card_h, rnd, false, false, 0.f, anim, accCol);
            podval_ui::drawTextEx(dl, font, 10.5f * k, ImVec2(cx + 15.f * k, fy + 10.f * k), greyA, "БЫСТРЫЙ ВЫБОР", true);
            const int presets[4] = { 10, 50, 250, 1000 };
            const char* pLabels[4] = { "10", "50", "250", "1000" };
            float pGap = 6.f * k;
            float pbW = (col_w - 30.f * k - 3.f * pGap) * 0.25f;
            float pbH = 28.f * k;
            float pbY = fy + 34.f * k;
            for (int p = 0; p < 4; ++p) {
                float pbX = cx + 15.f * k + p * (pbW + pGap);
                bool activePreset = ((int)lroundf(farm_goals::g_state.sliderGoals) == presets[p]);
                if (drawCompactBtn(pbX, pbY, pbW, pbH, pLabels[p], !isRunning, activePreset)) {
                    farm_goals::g_state.sliderGoals = (float)presets[p];
                }
            }

            float rx = cx + col_w + gap;
            podval_ui::drawInnerCard(dl, rx, fy, col_w, card_h, rnd, false, false, 0.f, anim, accCol);
            podval_ui::drawTextEx(dl, font, 10.5f * k, ImVec2(rx + 15.f * k, fy + 10.f * k), greyA, "СТАТИСТИКА ПРОФИЛЯ", true);
            if (drawCompactBtn(rx + 15.f * k, fy + 34.f * k, col_w - 30.f * k, 28.f * k,
                               isRefreshing ? "Обновление..." : "Обновить статистику", !isRefreshing, true)) {
                farm_goals::refreshStatsAsync(true);
            }
            fy += card_h + gap;
        }

        col_y[0] = col_y[1] = fy + scroll;
        nc = 0;
        }
    }

    if (is_search_mode && nc == 0) {
        float ey = fty + 14.f * k;
        float eh = 104.f * k;
        podval_ui::drawInnerCard(dl, cx, ey, cw, eh, 15.f * k, false, false, 0.f, anim, accCol);
        std::string msg = "Ничего не найдено: \"" + g_menu_search_query + "\"";
        podval_ui::drawTextCentered(dl, font, 14.f * k, ImVec2(cx + cw * 0.5f, ey + 34.f * k), greyA, msg.c_str(), false);
        float rbw = 148.f * k, rbh = 30.f * k;
        float rbx = cx + (cw - rbw) * 0.5f;
        float rby = ey + 58.f * k;
        bool hov_rb = inside(io_mx, io_my, rbx, rby, rbx + rbw, rby + rbh);
        podval_ui::drawButton(dl, font, rbx, rby, rbw, rbh, 8.f * k, "Сбросить поиск", 12.5f * k, true, hov_rb, anim, accCol, knobCol);
        if (mtap && hov_rb) {
            g_menu_search_query.clear();
            mtap = false;
        }
    }

    const bool is_mods_car_filter = (!is_search_mode && tab == 11);
    const double mods_now_sec = ImGui::GetTime();
    int cat_counts[CAR_CAT_COUNT] = {};
    int active_car_count = 0;
    int grace_car_count  = 0;
    int shown_car_mods   = 0;
    if (is_mods_car_filter) {
        updateCarModGraceTimers(cs, nc, mods_now_sec);
        for (int ci = 0; ci < nc; ++ci) {
            if (cs[ci].mod_preview_id <= 0) continue;
            bool on = (cs[ci].val && *cs[ci].val);
            float gr = getCarModGraceRemaining(cs[ci].mod_preview_id, mods_now_sec);
            if (on) active_car_count++;
            if (!on && gr > 0.f) grace_car_count++;
            for (int kcat = 0; kcat < CAR_CAT_COUNT; ++kcat) {
                if (carModMatchesCategory(cs[ci].mod_preview_id, on, gr, kcat)) cat_counts[kcat]++;
            }
        }
    }

    auto triggerCarModRoulette = [&](int catFilter) {
        int pool[64];
        int poolN = 0;
        for (int ci = 0; ci < nc; ++ci) {
            if (cs[ci].mod_preview_id <= 0 || !cs[ci].val) continue;
            if (!isProPlusAuthorized() && cs[ci].mod_preview_id != CUSTOM_CAR_X7 && cs[ci].mod_preview_id != CUSTOM_CAR_CHEBUREK) continue;
            int effCat = (catFilter == CAR_CAT_ACTIVE) ? CAR_CAT_ALL : catFilter;
            if (carModMatchesCategory(cs[ci].mod_preview_id, true, 0.f, effCat)) {
                pool[poolN++] = ci;
            }
        }
        if (poolN <= 0) return;
        static uint32_t s_rng = 0x5EED1337u;
        s_rng ^= (uint32_t)(mods_now_sec * 1000.0) + 0x9E3779B9u;
        s_rng ^= s_rng << 13; s_rng ^= s_rng >> 17; s_rng ^= s_rng << 5;
        int pickIdx = pool[s_rng % (uint32_t)poolN];

        if (poolN > 1 && cs[pickIdx].val && *cs[pickIdx].val) {
            pickIdx = pool[(s_rng + 1u) % (uint32_t)poolN];
        }

        for (int ci = 0; ci < nc; ++ci) {
            if (cs[ci].mod_preview_id <= 0 || !cs[ci].val) continue;
            if (ci != pickIdx && *cs[ci].val) {
                *cs[ci].val = false;
                int slot = carModGraceSlot(cs[ci].mod_preview_id);
                g_carModGraceUntil[slot] = mods_now_sec + 5.0;
                g_carModPrevActive[slot] = false;
            }
        }
        *cs[pickIdx].val = true;
        int pSlot = carModGraceSlot(cs[pickIdx].mod_preview_id);
        g_carModGraceUntil[pSlot] = 0.0;
        g_carModPrevActive[pSlot] = true;
        g_carModRouletteMsg = std::string("Выпало: ") + (cs[pickIdx].name ? cs[pickIdx].name : "Авто");
        g_carModRouletteUntil = mods_now_sec + 4.0;
    };

    int grid_idx = 0;
    bool seen_cars_sep = false;
    bool drew_active_empty = false;
    auto drawEmptyActiveCarsCard = [&]() {
        if (drew_active_empty) return;
        drew_active_empty = true;
        float ey = fmaxf(col_y[0], col_y[1]) + 2.f * k;
        float draw_ey = ey - scroll;
        float eh = 104.f * k;
        podval_ui::drawInnerCard(dl, cx, draw_ey, cw, eh, 15.f * k, false, false, 0.f, anim, accCol);
        podval_ui::drawTextCentered(dl, font, 14.f * k, ImVec2(cx + cw * 0.5f, draw_ey + 25.f * k),
                                    podval_ui::scaleAlpha(podval_ui::kWhite, anim), "Нет активных модов на авто", true);
        podval_ui::drawTextCentered(dl, font, 11.5f * k, ImVec2(cx + cw * 0.5f, draw_ey + 45.f * k),
                                    greyA, "Включённые авто появятся здесь (выключенные держатся 5 сек)", false);
        float bw1 = 136.f * k, bw2 = 148.f * k, bh = 28.f * k, bgap = 8.f * k;
        float bx0 = cx + (cw - (bw1 + bw2 + bgap)) * 0.5f;
        float by0 = draw_ey + 64.f * k;
        bool hov1 = inside(io_mx, io_my, bx0, by0, bx0 + bw1, by0 + bh);
        bool hov2 = inside(io_mx, io_my, bx0 + bw1 + bgap, by0, bx0 + bw1 + bgap + bw2, by0 + bh);
        podval_ui::drawButton(dl, font, bx0, by0, bw1, bh, 8.f * k, "Все авто", 12.f * k, true, hov1, anim, accCol, knobCol);
        podval_ui::drawButton(dl, font, bx0 + bw1 + bgap, by0, bw2, bh, 8.f * k, "Случайная тачка", 12.f * k, false, hov2, anim, accCol, knobCol);
        if (mtap && hov1) { g_carModCatIdx = CAR_CAT_ALL; mtap = false; }
        if (mtap && hov2) { triggerCarModRoulette(CAR_CAT_ALL); mtap = false; }
        col_y[0] = col_y[1] = ey + eh + cgap;
    };
    for (int i = 0; i < nc; ++i) {
        cell& cl = cs[i];
        if (cl.is_separator) {

            if (is_mods_car_filter && seen_cars_sep && g_carModCatIdx == CAR_CAT_ACTIVE && shown_car_mods == 0 && cl.name && strstr(cl.name, "КАРТЫ") != nullptr) {
                drawEmptyActiveCarsCard();
            }
            if (cl.name && strcmp(cl.name, "МАШИНЫ") == 0) seen_cars_sep = true;

            float sy = fmaxf(col_y[0], col_y[1]) + 2.f * k;
            float sep_h = 24.f * k;
            float draw_y = sy - scroll;
            float line_y = draw_y + sep_h * 0.5f;
            ImVec2 tsz = font->CalcTextSizeA(11.f * k, FLT_MAX, 0.f, cl.name);
            float pill_w = tsz.x + 22.f * k;
            float pill_x = cx + (cw - pill_w) * 0.5f;
            dl->AddLine(ImVec2(cx + 4.f * k, line_y), ImVec2(pill_x - 8.f * k, line_y), IM_COL32(255, 255, 255, (int)(22.f * anim)), 1.0f);
            dl->AddLine(ImVec2(pill_x + pill_w + 8.f * k, line_y), ImVec2(cx + cw - 4.f * k, line_y), IM_COL32(255, 255, 255, (int)(22.f * anim)), 1.0f);
            dl->AddRectFilled(ImVec2(pill_x, draw_y + 2.f * k), ImVec2(pill_x + pill_w, draw_y + sep_h - 2.f * k),
                              IM_COL32(255, 255, 255, (int)(14.f * anim)), 8.f * k);
            dl->AddRect(ImVec2(pill_x, draw_y + 2.f * k), ImVec2(pill_x + pill_w, draw_y + sep_h - 2.f * k),
                        IM_COL32(255, 255, 255, (int)(32.f * anim)), 8.f * k, 0, 1.0f);
            podval_ui::drawTextCentered(dl, font, 11.f * k, ImVec2(pill_x + pill_w * 0.5f, line_y), greyA, cl.name, true);
            col_y[0] = col_y[1] = sy + sep_h + cgap;
            grid_idx = 0;

            if (is_mods_car_filter && cl.name && strcmp(cl.name, "МАШИНЫ") == 0) {
                float py = col_y[0];
                float draw_py = py - scroll;
                float pad = 10.f * k;
                float chip_h = 25.f * k;
                float chip_gap = 6.f * k;
                float row_gap = 6.f * k;
                float hdr_h = 26.f * k;
                bool showRouletteToast = (!g_carModRouletteMsg.empty() && mods_now_sec < g_carModRouletteUntil);
                float toast_h = showRouletteToast ? (22.f * k) : 0.f;

                struct ChipRect { float lx, ly, lw; char lbl[48]; };
                ChipRect chips[CAR_CAT_COUNT];
                float rx = 0.f, ry = 0.f;
                float max_rw = cw - pad * 2.f;
                for (int kcat = 0; kcat < CAR_CAT_COUNT; ++kcat) {
                    snprintf(chips[kcat].lbl, sizeof(chips[kcat].lbl), "%s (%d)", kCarModCatNames[kcat], cat_counts[kcat]);
                    ImVec2 cs_sz = font->CalcTextSizeA(11.5f * k, FLT_MAX, 0.f, chips[kcat].lbl);
                    float w_c = cs_sz.x + 18.f * k + ((kcat == CAR_CAT_ACTIVE && (active_car_count > 0 || grace_car_count > 0)) ? 8.f * k : 0.f);
                    if (rx > 0.f && rx + w_c > max_rw) {
                        rx = 0.f;
                        ry += chip_h + row_gap;
                    }
                    chips[kcat].lx = rx;
                    chips[kcat].ly = ry;
                    chips[kcat].lw = w_c;
                    rx += w_c + chip_gap;
                }
                float chips_total_h = ry + chip_h;
                float panel_h = pad + hdr_h + 6.f * k + chips_total_h + toast_h + pad;

                podval_ui::drawInnerCard(dl, cx, draw_py, cw, panel_h, 15.f * k, false, false, 0.f, anim, accCol);

                podval_ui::drawTextEx(dl, font, 10.5f * k, ImVec2(cx + pad + 2.f * k, draw_py + pad + 5.f * k), greyA, "КАТЕГОРИИ АВТО", true);

                float btn_h = 22.f * k;
                float btn_y = draw_py + pad + 1.f * k;
                float right_x = cx + cw - pad;

                const char* rndLbl = "Рандом";
                float rnd_w = font->CalcTextSizeA(11.f * k, FLT_MAX, 0.f, rndLbl).x + 20.f * k;
                float rnd_x = right_x - rnd_w;
                bool hov_rnd = inside(io_mx, io_my, rnd_x, btn_y, rnd_x + rnd_w, btn_y + btn_h);
                dl->AddRectFilled(ImVec2(rnd_x, btn_y), ImVec2(rnd_x + rnd_w, btn_y + btn_h),
                                  hov_rnd ? podval_ui::scaleAlpha(accCol, anim) : IM_COL32(255, 255, 255, (int)(16.f * anim)), 8.f * k);
                dl->AddRect(ImVec2(rnd_x, btn_y), ImVec2(rnd_x + rnd_w, btn_y + btn_h),
                            IM_COL32(255, 255, 255, (int)((hov_rnd ? 90.f : 34.f) * anim)), 8.f * k, 0, 1.f);
                podval_ui::drawTextCentered(dl, font, 11.f * k, ImVec2(rnd_x + rnd_w * 0.5f, btn_y + btn_h * 0.5f),
                                            hov_rnd ? podval_ui::scaleAlpha(knobCol, anim) : podval_ui::scaleAlpha(podval_ui::kWhite, anim), rndLbl, true);
                if (mtap && hov_rnd) {
                    triggerCarModRoulette(g_carModCatIdx);
                    mtap = false;
                }
                right_x = rnd_x - 6.f * k;

                if (active_car_count >= 2) {
                    char offLbl[32];
                    snprintf(offLbl, sizeof(offLbl), "Выкл все (%d)", active_car_count);
                    float off_w = font->CalcTextSizeA(11.f * k, FLT_MAX, 0.f, offLbl).x + 16.f * k;
                    float off_x = right_x - off_w;
                    bool hov_off = inside(io_mx, io_my, off_x, btn_y, off_x + off_w, btn_y + btn_h);
                    dl->AddRectFilled(ImVec2(off_x, btn_y), ImVec2(off_x + off_w, btn_y + btn_h),
                                      hov_off ? IM_COL32(220, 75, 65, (int)(225.f * anim)) : IM_COL32(220, 75, 65, (int)(38.f * anim)), 8.f * k);
                    dl->AddRect(ImVec2(off_x, btn_y), ImVec2(off_x + off_w, btn_y + btn_h),
                                IM_COL32(235, 95, 85, (int)(110.f * anim)), 8.f * k, 0, 1.f);
                    podval_ui::drawTextCentered(dl, font, 11.f * k, ImVec2(off_x + off_w * 0.5f, btn_y + btn_h * 0.5f),
                                                IM_COL32(255, 225, 220, (int)(245.f * anim)), offLbl, true);
                    if (mtap && hov_off) {
                        for (int ci = 0; ci < nc; ++ci) {
                            if (cs[ci].mod_preview_id > 0 && cs[ci].val && *cs[ci].val) {
                                *cs[ci].val = false;
                                int slot = carModGraceSlot(cs[ci].mod_preview_id);
                                g_carModGraceUntil[slot] = mods_now_sec + 5.0;
                                g_carModPrevActive[slot] = false;
                            }
                        }
                        g_carModCatIdx = CAR_CAT_ACTIVE;
                        mtap = false;
                    }
                }

                float chips_y0 = draw_py + pad + hdr_h + 6.f * k;
                for (int kcat = 0; kcat < CAR_CAT_COUNT; ++kcat) {
                    float chx = cx + pad + chips[kcat].lx;
                    float chy = chips_y0 + chips[kcat].ly;
                    float chw = chips[kcat].lw;
                    bool sel = (g_carModCatIdx == kcat);
                    bool hov = inside(io_mx, io_my, chx, chy, chx + chw, chy + chip_h);
                    bool hasActiveDot = (kcat == CAR_CAT_ACTIVE && (active_car_count > 0 || grace_car_count > 0));

                    ImU32 bgCol = sel
                        ? podval_ui::scaleAlpha(accCol, anim)
                        : (hov ? IM_COL32(255, 255, 255, (int)(26.f * anim)) : IM_COL32(255, 255, 255, (int)(12.f * anim)));
                    ImU32 brdCol = sel
                        ? podval_ui::scaleAlpha(accCol, anim)
                        : IM_COL32(255, 255, 255, (int)((hov ? 68.f : 28.f) * anim));
                    dl->AddRectFilled(ImVec2(chx, chy), ImVec2(chx + chw, chy + chip_h), bgCol, 9.f * k);
                    dl->AddRect(ImVec2(chx, chy), ImVec2(chx + chw, chy + chip_h), brdCol, 9.f * k, 0, 1.f);

                    float tx_off = 0.f;
                    if (hasActiveDot) {
                        ImU32 dotCol = (grace_car_count > 0 && active_car_count == 0)
                            ? IM_COL32(245, 155, 35, (int)(245.f * anim))
                            : (sel ? podval_ui::scaleAlpha(knobCol, anim) : IM_COL32(82, 224, 126, (int)(245.f * anim)));
                        dl->AddCircleFilled(ImVec2(chx + 9.5f * k, chy + chip_h * 0.5f), 3.2f * k, dotCol, 10);
                        tx_off = 4.f * k;
                    }
                    podval_ui::drawTextCentered(dl, font, 11.5f * k, ImVec2(chx + chw * 0.5f + tx_off, chy + chip_h * 0.5f),
                                                sel ? podval_ui::scaleAlpha(knobCol, anim) : podval_ui::scaleAlpha(podval_ui::kWhite, anim),
                                                chips[kcat].lbl, sel);
                    if (mtap && hov) {
                        g_carModCatIdx = kcat;
                        mtap = false;
                    }
                }

                if (showRouletteToast) {
                    float ty = chips_y0 + chips_total_h + 6.f * k;
                    podval_ui::drawTextEx(dl, font, 11.5f * k, ImVec2(cx + pad + 2.f * k, ty),
                                          podval_ui::scaleAlpha(accCol, anim), g_carModRouletteMsg.c_str(), true);
                }

                col_y[0] = col_y[1] = py + panel_h + cgap;
            }
            continue;
        }

        float mod_grace_rem = 0.f;
        if (is_mods_car_filter) {
            if (cl.mod_preview_id > 0) {
                bool on_now = (cl.val && *cl.val);
                mod_grace_rem = getCarModGraceRemaining(cl.mod_preview_id, mods_now_sec);
                if (!carModMatchesCategory(cl.mod_preview_id, on_now, mod_grace_rem, g_carModCatIdx)) {
                    continue;
                }
                shown_car_mods++;
            } else if (g_carModCatIdx == CAR_CAT_ACTIVE && cl.action == actBuyProPlusTg && cl.icon == fa::crown) {
                continue;
            }
        }

        int col = (col_y[0] <= col_y[1]) ? 0 : 1;
        grid_idx++;
        float x = cx + col * (cell_w + cgap);
        float y = col_y[col] - scroll;

        float cas_prog = (cascade_t - i * 0.020f) * 8.f;
        if (cas_prog < 0.f) cas_prog = 0.f;
        if (cas_prog > 1.f) cas_prog = 1.f;
        float cas_ease = 1.f - (1.f - cas_prog) * (1.f - cas_prog);
        y += (1.f - cas_ease) * 18.f * k;
        float ca = anim * cas_ease;
        if (is_mods_car_filter && g_carModCatIdx == CAR_CAT_ACTIVE && cl.mod_preview_id > 0 && mod_grace_rem > 0.f && mod_grace_rem < 1.f && !(cl.val && *cl.val)) {
            ca *= (0.45f + 0.55f * mod_grace_rem);
        }

        bool isTgCard = (cl.action == actOpenPodvalTg);
        if (isTgCard) {
            float tgH = 60.f * k;
            bool hov = inside(io_mx, io_my, x, y, x + cell_w, y + tgH);
            podval_ui::drawInnerCard(dl, x, y, cell_w, tgH, 15.f * k, hov, is_search_mode, 0.f, ca, accCol);
            podval_ui::drawTelegramBadge(dl, x + 30.f * k, y + tgH * 0.5f, 16.5f * k, ca);
            podval_ui::drawTextEx(dl, font, 14.5f * k, ImVec2(x + 56.f * k, y + 13.f * k), podval_ui::scaleAlpha(podval_ui::kWhite, ca), cl.name, true);
            podval_ui::drawTextEx(dl, font, 12.0f * k, ImVec2(x + 56.f * k, y + 33.f * k), podval_ui::scaleAlpha(podval_ui::kGrey, ca), cl.desc ? cl.desc : "", false);

            float ax = x + cell_w - 22.f * k, ay = y + tgH * 0.5f;
            ImU32 arCol = podval_ui::scaleAlpha(hov ? podval_ui::kWhite : podval_ui::kGrey, ca);
            dl->AddLine(ImVec2(ax - 4.f * k, ay + 4.f * k), ImVec2(ax + 4.f * k, ay - 4.f * k), arCol, 1.4f * k);
            dl->AddLine(ImVec2(ax - 2.f * k, ay - 4.f * k), ImVec2(ax + 4.f * k, ay - 4.f * k), arCol, 1.4f * k);
            dl->AddLine(ImVec2(ax + 4.f * k, ay - 4.f * k), ImVec2(ax + 4.f * k, ay + 2.f * k), arCol, 1.4f * k);
            if (mtap && hov) {
                cl.action();
                mtap = false;
            }
            col_y[col] += tgH + cgap;
            continue;
        }

        float tog_tgt = cl.val ? (*cl.val ? 1.f : 0.f) : 1.f;
        float exp_tgt = cl.always_open ? 1.f : tog_tgt;
        if (cl.always_open) exp_a[i] = 1.f;
        else exp_a[i] += (exp_tgt - exp_a[i]) * fminf(1.f, 14.f * dt);

        bool has_mod_photo    = (cl.mod_preview_id > 0);
        bool has_prefab_photo = (!has_mod_photo && cl.prefab_photo_st != nullptr && cl.prefab_photo_st->i != nullptr);
        float photo_h = (has_mod_photo || has_prefab_photo) ? floorf(cell_w * 0.58f) : 0.f;
        float card_h  = cell_h + photo_h;
        float head_y  = y + photo_h;

        float set_area = (cl.nset > 0) ? (cl.nset * set_h + set_pad * 2.f) : 0.f;
        float block_h  = card_h + set_area * exp_a[i];

        if (y + block_h < fty - 16.f * k || y > view_bot + 16.f * k) {
            col_y[col] += block_h + cgap;
            continue;
        }

        bool is_active = (cl.val == &opt_circle_expanded) ? opt_circle_active : (cl.val && *cl.val);
        float srch_pulse = is_search_mode ? (0.5f + 0.5f * sinf((float)ImGui::GetTime() * 5.5f + i * 0.65f)) : 0.f;

        podval_ui::drawInnerCard(dl, x, y, cell_w, block_h, 15.f * k, is_active, is_search_mode, srch_pulse, ca, accCol);

        bool mod_refresh_hit = false;
        if (has_mod_photo) {
            CustomCarModelId mKind = static_cast<CustomCarModelId>(cl.mod_preview_id);
            int mPaint = getModCarPaintModeForPreview(cl.mod_preview_id);
            bool mLoading = false, mFailed = false, mDownloading = false;
            float mProg = 0.f;
            ImTextureID mTex = car_skin_previews::getOrRequestModTexture(mKind, mPaint, &mLoading, &mFailed, &mDownloading, &mProg);

            dl->AddRectFilled(ImVec2(x + 1.f, y + 1.f), ImVec2(x + cell_w - 1.f, y + photo_h),
                              IM_COL32(13, 13, 16, (int)(245.f * ca)), 14.f * k, ImDrawFlags_RoundCornersTop);
            if (mTex) {
                dl->AddImageRounded(mTex, ImVec2(x + 1.f, y + 1.f), ImVec2(x + cell_w - 1.f, y + photo_h),
                                    ImVec2(0, 0), ImVec2(1, 1), IM_COL32(255, 255, 255, (int)(255.f * ca)), 14.f * k, ImDrawFlags_RoundCornersTop);
            } else {
                const char* stTxt = mFailed ? "Ошибка загрузки" : "Загрузка фото...";
                podval_ui::drawTextCentered(dl, font, 12.f * k, ImVec2(x + cell_w * 0.5f, y + photo_h * 0.5f),
                                            mFailed ? IM_COL32(235, 110, 110, (int)(220.f * ca)) : podval_ui::scaleAlpha(podval_ui::kGrey, ca), stTxt, false);
                if (mDownloading) {
                    float clP = fmaxf(0.04f, fminf(1.f, mProg));
                    dl->AddRectFilled(ImVec2(x + 10.f * k, y + photo_h - 6.f * k), ImVec2(x + cell_w - 10.f * k, y + photo_h - 3.f * k),
                                      IM_COL32(255, 255, 255, (int)(28.f * ca)), 2.f * k);
                    dl->AddRectFilled(ImVec2(x + 10.f * k, y + photo_h - 6.f * k), ImVec2(x + 10.f * k + (cell_w - 20.f * k) * clP, y + photo_h - 3.f * k),
                                      podval_ui::scaleAlpha(accCol, ca), 2.f * k);
                }
            }
            dl->AddLine(ImVec2(x + 1.f, y + photo_h), ImVec2(x + cell_w - 1.f, y + photo_h), IM_COL32(255, 255, 255, (int)(22.f * ca)), 1.0f);

            float rf_sz = 22.f * k, rf_x = x + 8.f * k, rf_y = y + 8.f * k;
            bool rf_hov = inside(io_mx, io_my, rf_x - 3.f * k, rf_y - 3.f * k, rf_x + rf_sz + 3.f * k, rf_y + rf_sz + 3.f * k);
            dl->AddCircleFilled(ImVec2(rf_x + rf_sz * 0.5f, rf_y + rf_sz * 0.5f), rf_sz * 0.5f,
                                rf_hov ? podval_ui::scaleAlpha(accCol, ca) : IM_COL32(12, 12, 15, (int)(185.f * ca)), 16);
            dl->AddCircle(ImVec2(rf_x + rf_sz * 0.5f, rf_y + rf_sz * 0.5f), rf_sz * 0.5f, IM_COL32(255, 255, 255, (int)(56.f * ca)), 16, 1.f);
            if (iconFont) {
                ImVec2 iz = iconFont->CalcTextSizeA(10.f * k, FLT_MAX, 0.f, fa::sync);
                dl->AddText(iconFont, 10.f * k, ImVec2(rf_x + (rf_sz - iz.x) * 0.5f, rf_y + (rf_sz - iz.y) * 0.5f),
                            rf_hov ? podval_ui::scaleAlpha(knobCol, ca) : podval_ui::scaleAlpha(podval_ui::kWhite, ca), fa::sync);
            }
            if (mtap && rf_hov) { mod_refresh_hit = true; car_skin_previews::invalidateMod(mKind, mPaint); }

            bool showGraceUndo = (is_mods_car_filter && !is_active && mod_grace_rem > 0.f && !mDownloading);
            char pillBuf[36];
            if (mDownloading) snprintf(pillBuf, sizeof(pillBuf), "%d%%", (int)(mProg * 100.f));
            else if (showGraceUndo) snprintf(pillBuf, sizeof(pillBuf), "ВЕРНУТЬ • %.1fс", mod_grace_rem);
            else snprintf(pillBuf, sizeof(pillBuf), "%s", is_active ? "ВКЛ" : "НАЖМИ");
            ImVec2 psz = font->CalcTextSizeA(10.5f * k, FLT_MAX, 0.f, pillBuf);
            float pw_m = psz.x + 14.f * k, ph_m = 19.f * k;
            float px_m = x + cell_w - pw_m - 8.f * k, py_m = y + 8.f * k;
            ImU32 pillBg = showGraceUndo
                ? IM_COL32(238, 128, 30, (int)(235.f * ca))
                : (is_active ? podval_ui::scaleAlpha(accCol, ca) : IM_COL32(12, 12, 15, (int)(195.f * ca)));
            dl->AddRectFilled(ImVec2(px_m, py_m), ImVec2(px_m + pw_m, py_m + ph_m), pillBg, 9.5f * k);
            if (!is_active && !showGraceUndo) {
                dl->AddRect(ImVec2(px_m, py_m), ImVec2(px_m + pw_m, py_m + ph_m), IM_COL32(255, 255, 255, (int)(54.f * ca)), 9.5f * k, 0, 1.0f);
            }
            podval_ui::drawTextCentered(dl, font, 10.5f * k, ImVec2(px_m + pw_m * 0.5f, py_m + ph_m * 0.5f),
                                        (is_active && !showGraceUndo) ? podval_ui::scaleAlpha(knobCol, ca) : IM_COL32(255, 255, 255, (int)(255.f * ca)), pillBuf, true);

            if (showGraceUndo) {
                float frac = fmaxf(0.f, fminf(1.f, mod_grace_rem / 5.0f));
                dl->AddRectFilled(ImVec2(x + 1.f, y + photo_h - 3.5f * k), ImVec2(x + cell_w - 1.f, y + photo_h),
                                  IM_COL32(20, 14, 10, (int)(180.f * ca)), 0.f);
                dl->AddRectFilled(ImVec2(x + 1.f, y + photo_h - 3.5f * k), ImVec2(x + 1.f + (cell_w - 2.f) * frac, y + photo_h),
                                  IM_COL32(245, 142, 34, (int)(245.f * ca)), 0.f);
            }
        } else if (has_prefab_photo) {
            std::string pf; int sk = 0; bool stc = true;
            int curIdx = *cl.prefab_photo_st->i;
            bool canPhoto = resolvePhotoTargetForSetting(cl.prefab_photo_st, curIdx, pf, sk, stc);
            bool pLoading = false, pFailed = false;
            ImTextureID pTex = canPhoto ? car_skin_previews::getOrRequestTexture(pf, sk, stc, &pLoading, &pFailed) : nullptr;

            dl->AddRectFilled(ImVec2(x + 1.f, y + 1.f), ImVec2(x + cell_w - 1.f, y + photo_h),
                              IM_COL32(13, 13, 16, (int)(245.f * ca)), 14.f * k, ImDrawFlags_RoundCornersTop);
            if (pTex) {
                dl->AddImageRounded(pTex, ImVec2(x + 1.f, y + 1.f), ImVec2(x + cell_w - 1.f, y + photo_h),
                                    ImVec2(0, 0), ImVec2(1, 1), IM_COL32(255, 255, 255, (int)(255.f * ca)), 14.f * k, ImDrawFlags_RoundCornersTop);
            } else {
                const char* stTxt = pFailed ? "Ошибка загрузки" : "Загрузка фото...";
                podval_ui::drawTextCentered(dl, font, 12.f * k, ImVec2(x + cell_w * 0.5f, y + photo_h * 0.5f),
                                            podval_ui::scaleAlpha(podval_ui::kGrey, ca), stTxt, false);
            }
            dl->AddLine(ImVec2(x + 1.f, y + photo_h), ImVec2(x + cell_w - 1.f, y + photo_h), IM_COL32(255, 255, 255, (int)(22.f * ca)), 1.0f);

            const char* pillTxt = "ВЫБРАТЬ";
            ImVec2 psz = font->CalcTextSizeA(10.5f * k, FLT_MAX, 0.f, pillTxt);
            float pw_m = psz.x + 14.f * k, ph_m = 19.f * k;
            float px_m = x + cell_w - pw_m - 8.f * k, py_m = y + 8.f * k;
            dl->AddRectFilled(ImVec2(px_m, py_m), ImVec2(px_m + pw_m, py_m + ph_m), IM_COL32(12, 12, 15, (int)(195.f * ca)), 9.5f * k);
            dl->AddRect(ImVec2(px_m, py_m), ImVec2(px_m + pw_m, py_m + ph_m), IM_COL32(255, 255, 255, (int)(54.f * ca)), 9.5f * k, 0, 1.0f);
            podval_ui::drawTextCentered(dl, font, 10.5f * k, ImVec2(px_m + pw_m * 0.5f, py_m + ph_m * 0.5f),
                                        podval_ui::scaleAlpha(podval_ui::kWhite, ca), pillTxt, true);

            if (mtap && inside(io_mx, io_my, x, y, x + cell_w, y + photo_h)) {
                mod_refresh_hit = true;
                picker_open(cl.prefab_photo_st);
            }
        }

        float rightCtrlW = (cl.action != nullptr || cl.expand_btn) ? (84.f * k) : (cl.val ? (44.f * k) : 0.f);
        float padL = 14.f * k;
        float textX = x + padL;
        if (iconFont && cl.icon && cl.nset == 0 && !cl.always_open) {
            ImVec2 iz = iconFont->CalcTextSizeA(13.f * k, FLT_MAX, 0.f, cl.icon);
            dl->AddText(iconFont, 13.f * k, ImVec2(x + padL, head_y + 13.f * k),
                        is_active ? podval_ui::scaleAlpha(accCol, ca) : podval_ui::scaleAlpha(podval_ui::kGrey, ca), cl.icon);
            textX += iz.x + 8.f * k;
        }

        float badge_w = 0.f;
        float titleMaxX = x + cell_w - 14.f * k - rightCtrlW;
        if (cl.mod_badge > 0) {
            bool is_pp_b  = (cl.mod_badge == 3);
            bool is_pro_b = (cl.mod_badge == 2);
            const char* b_txt = is_pp_b ? "PRO+" : (is_pro_b ? "PRO" : "ELM");
            ImVec2 bsz = font->CalcTextSizeA(9.5f * k, FLT_MAX, 0.f, b_txt);
            badge_w = bsz.x + 10.f * k;
            float bh_b = 16.f * k;
            float bx_b = titleMaxX - badge_w - 4.f * k;
            float by_b = head_y + 12.f * k;
            dl->AddRectFilled(ImVec2(bx_b, by_b), ImVec2(bx_b + badge_w, by_b + bh_b),
                              is_pp_b ? IM_COL32(255, 255, 255, (int)(225.f * ca)) : IM_COL32(255, 255, 255, (int)(22.f * ca)), 5.f * k);
            dl->AddRect(ImVec2(bx_b, by_b), ImVec2(bx_b + badge_w, by_b + bh_b),
                        IM_COL32(255, 255, 255, (int)(78.f * ca)), 5.f * k, 0, 0.9f);
            podval_ui::drawTextCentered(dl, font, 9.5f * k, ImVec2(bx_b + badge_w * 0.5f, by_b + bh_b * 0.5f),
                                        is_pp_b ? podval_ui::scaleAlpha(podval_ui::kKnobDark, ca) : podval_ui::scaleAlpha(podval_ui::kWhite, ca), b_txt, true);
            titleMaxX = bx_b - 6.f * k;
        }

        dl->PushClipRect(ImVec2(textX, head_y + 4.f * k), ImVec2(titleMaxX, head_y + cell_h - 4.f * k), true);
        float titleFs = (cl.always_open && cl.nset > 0) ? (12.5f * k) : (14.5f * k);
        ImU32 titleCol = (cl.always_open && cl.nset > 0) ? podval_ui::scaleAlpha(podval_ui::kGrey, ca) : podval_ui::scaleAlpha(podval_ui::kWhite, ca);
        drawFormattedNguiText(dl, font, titleFs, ImVec2(textX, head_y + 12.f * k), titleCol, cl.name, k);
        dl->PopClipRect();

        if (cl.desc && *cl.desc) {
            float descMaxX = x + cell_w - 14.f * k - (cl.val ? 46.f * k : 0.f);
            dl->PushClipRect(ImVec2(x + padL, head_y + 30.f * k), ImVec2(descMaxX, head_y + cell_h - 4.f * k), true);
            ImU32 dCol = (cl.desc_col != 0) ? podval_ui::scaleAlpha(cl.desc_col, ca) : podval_ui::scaleAlpha(podval_ui::kGrey, ca * 0.9f);
            dl->AddText(font, 11.8f * k, ImVec2(x + padL, head_y + 34.f * k), dCol, cl.desc);
            dl->PopClipRect();
        }

        if (cl.val) {
            tog_anim[i] += (tog_tgt - tog_anim[i]) * fminf(1.f, 16.f * dt);
            if (cl.expand_btn) {
                float bw = 78.f * k, bh = 24.f * k;
                float bx = x + cell_w - 12.f * k - bw;
                float by = head_y + (cell_h - bh) * 0.5f;
                bool exp_open = *cl.val;
                bool hov = inside(io_mx, io_my, x, y, x + cell_w, y + card_h);
                podval_ui::drawButton(dl, font, bx, by, bw, bh, 7.f * k, exp_open ? "Свернуть" : "Открыть", 11.5f * k, exp_open, hov, ca, accCol, knobCol);
            } else {
                float tw = 37.f * k, th = 20.f * k;
                float tx = x + cell_w - 14.f * k - tw;
                float ty2 = head_y + (cell_h - th) * 0.5f;
                podval_ui::drawPodvalToggle(dl, tx, ty2, tw, th, tog_anim[i], ca, accCol, knobCol);
            }
            if (mtap && !mod_refresh_hit && inside(io_mx, io_my, x, y, x + cell_w, y + card_h)) {
                bool old_val = *cl.val;
                *cl.val = !old_val;
                ui_sound::toggle(*cl.val);
                if (!old_val && cl.val == &opt_spoof_playfab_id) {
                    opt_spoofed_playfab_id = generateRandomPlayFabId();
                    saveConfig();
                }
                if (!old_val && cl.val == &opt_rro_winter_garages) {
                    opt_rro_old_garages = false;
                } else if (!old_val && cl.val == &opt_rro_old_garages) {
                    opt_rro_winter_garages = false;
                }
                if (cl.val == &opt_custom_music || cl.val == &opt_manual_gearbox || cl.val == &opt_watermark_ping || cl.val == &opt_esp_enabled || cl.val == &opt_ultra_graphics || cl.val == &opt_rro_winter_garages || cl.val == &opt_rro_old_garages) {
                    saveConfig();
                }
                if (!old_val && cl.val == &opt_circle_expanded && !opt_circle_center_set) {
                    opt_circle_center = carpos;
                    opt_circle_center_set = true;
                }
                mtap = false;
            }
        } else if (cl.action != nullptr) {
            float bw = 78.f * k, bh = 26.f * k;
            float bx = x + cell_w - 12.f * k - bw;
            float by = head_y + (cell_h - bh) * 0.5f;
            bool on_cd = (cl.cooldown_sec > 0);
            bool hov = !on_cd && inside(io_mx, io_my, x, y, x + cell_w, y + card_h);
            std::string act_lbl = on_cd ? formatCooldownMMSS(cl.cooldown_sec) : "Запуск";
            podval_ui::drawButton(dl, font, bx, by, bw, bh, 8.f * k, act_lbl.c_str(), 12.f * k, !on_cd && hov, hov, on_cd ? (ca * 0.45f) : ca, accCol, knobCol);
            if (!on_cd && mtap && inside(io_mx, io_my, x, y, x + cell_w, y + card_h)) {
                ui_sound::click();
                cl.action();
                mtap = false;
            }
        }

        if (cl.nset > 0 && exp_a[i] > 0.01f) {
            float set_top = y + card_h;
            float set_bot = y + block_h;
            float slide = (1.f - exp_a[i]) * set_area;
            dl->PushClipRect(ImVec2(x + 2.f, set_top), ImVec2(x + cell_w - 2.f, set_bot), true);

            dl->AddLine(ImVec2(x + 14.f * k, set_top + 1.f), ImVec2(x + cell_w - 14.f * k, set_top + 1.f),
                        IM_COL32(255, 255, 255, (int)(20.f * ca)), 1.0f);

            for (int m = 0; m < cl.nset; ++m) {
                setting& st = cl.sets[m];
                float sy = set_top + set_pad + m * set_h + slide;
                float row_h = set_h;
                float leftX = x + 14.f * k;
                float rightX = x + cell_w - 14.f * k;

                if (m > 0) {
                    dl->AddLine(ImVec2(leftX, sy), ImVec2(rightX, sy), IM_COL32(255, 255, 255, (int)(15.f * ca)), 1.0f);
                }

                if (st.kind == SET_BUTTON) {
                    float bx0 = leftX, by0 = sy + 3.f * k, bx1 = rightX, by1 = sy + row_h - 3.f * k;
                    bool hov = inside(io_mx, io_my, bx0, by0, bx1, by1);
                    podval_ui::drawButton(dl, font, bx0, by0, bx1 - bx0, by1 - by0, 8.f * k, st.name, 12.5f * k, false, hov, ca, accCol, knobCol);
                    if (mtap && hov) {
                        ui_sound::click();
                        if (st.b) *st.b = true;
                        mtap = false;
                    }
                } else if (st.kind == SET_BOOL) {
                    float tw = 37.f * k, th = 20.f * k;
                    float tx = rightX - tw;
                    float ty2 = sy + (row_h - th) * 0.5f;
                    bool val = (st.b && *st.b);
                    if (m < 16) {
                        set_bool_anim[i][m] += ((val ? 1.f : 0.f) - set_bool_anim[i][m]) * fminf(1.f, 16.f * dt);
                    }
                    float aT = (m < 16) ? set_bool_anim[i][m] : (val ? 1.f : 0.f);
                    bool hov = inside(io_mx, io_my, x + 6.f * k, sy, x + cell_w - 6.f * k, sy + row_h);

                    dl->PushClipRect(ImVec2(leftX, sy), ImVec2(tx - 8.f * k, sy + row_h), true);
                    ImVec2 nm = font->CalcTextSizeA(13.2f * k, FLT_MAX, 0.f, st.name);
                    podval_ui::drawTextEx(dl, font, 13.2f * k, ImVec2(leftX, sy + (row_h - nm.y) * 0.5f),
                                          hov ? podval_ui::scaleAlpha(podval_ui::kWhite, ca) : podval_ui::scaleAlpha(podval_ui::kText, ca), st.name, false);
                    dl->PopClipRect();

                    podval_ui::drawPodvalToggle(dl, tx, ty2, tw, th, aT, ca, accCol, knobCol);
                    if (mtap && hov && st.b) {
                        *st.b = !*st.b;
                        if (st.b == &opt_ui_sounds) {
                            ui_sound::setConfig(opt_ui_sounds, opt_ui_sound_vol * 0.01f);
                            saveConfig();
                            if (opt_ui_sounds) ui_sound::toggle(true);
                        } else {
                            ui_sound::toggle(*st.b);
                        }
                        if (st.b == &opt_rro_wgr_deco || st.b == &opt_rro_wgr_snow_ice || st.b == &opt_rro_wgr_textures || st.b == &opt_rro_wgr_twinkle ||
                            st.b == &opt_rro_ogr_deco || st.b == &opt_rro_ogr_textures || st.b == &opt_rro_ogr_colliders) {
                            saveConfig();
                        }
                        mtap = false;
                    }
                } else if (st.kind == SET_SLIDER) {

                    char valBuf[32];
                    float dispV = (fabsf(*st.f) < 1e-4f) ? 0.0f : *st.f;
                    if (st.step >= 1.0f) snprintf(valBuf, sizeof(valBuf), "%d", (int)roundf(dispV));
                    else if (st.step > 0.0f && st.step < 0.1f) snprintf(valBuf, sizeof(valBuf), "%.2f", dispV);
                    else snprintf(valBuf, sizeof(valBuf), "%.1f", dispV);

                    float vboxW = 42.f * k;
                    float vboxH = 22.f * k;
                    float vboxX = rightX - vboxW;
                    float vboxY = sy + (row_h - vboxH) * 0.5f;

                    float trackW = 86.f * k;
                    float trackX = vboxX - 10.f * k - trackW;
                    float trackCy = sy + row_h * 0.5f;

                    dl->PushClipRect(ImVec2(leftX, sy), ImVec2(trackX - 8.f * k, sy + row_h), true);
                    ImVec2 nm = font->CalcTextSizeA(13.2f * k, FLT_MAX, 0.f, st.name);
                    podval_ui::drawTextEx(dl, font, 13.2f * k, ImVec2(leftX, sy + (row_h - nm.y) * 0.5f),
                                          podval_ui::scaleAlpha(podval_ui::kText, ca), st.name, false);
                    dl->PopClipRect();

                    float t = (*st.f - st.lo) / (st.hi - st.lo);
                    if (t < 0.f) t = 0.f;
                    if (t > 1.f) t = 1.f;
                    float thumbX = trackX + trackW * t;
                    bool isDrag = (s_drag == &st && down);

                    dl->AddLine(ImVec2(trackX, trackCy), ImVec2(trackX + trackW, trackCy), IM_COL32(255, 255, 255, (int)(48.f * ca)), 2.5f * k);
                    dl->AddLine(ImVec2(trackX, trackCy), ImVec2(thumbX, trackCy), podval_ui::scaleAlpha(accCol, ca), 2.5f * k);
                    if (isDrag) {
                        dl->AddCircleFilled(ImVec2(thumbX, trackCy), 8.5f * k, IM_COL32(acc_r, acc_g, acc_b, (int)(55.f * ca)), 16);
                    }
                    dl->AddCircleFilled(ImVec2(thumbX, trackCy), (isDrag ? 6.2f : 5.0f) * k, podval_ui::scaleAlpha(accCol, ca), 20);

                    dl->AddRectFilled(ImVec2(vboxX, vboxY), ImVec2(vboxX + vboxW, vboxY + vboxH),
                                      IM_COL32(255, 255, 255, (int)((isDrag ? 28.f : 14.f) * ca)), 6.f * k);
                    dl->AddRect(ImVec2(vboxX, vboxY), ImVec2(vboxX + vboxW, vboxY + vboxH),
                                isDrag ? podval_ui::scaleAlpha(accCol, ca) : IM_COL32(255, 255, 255, (int)(32.f * ca)), 6.f * k, 0, 1.0f);
                    podval_ui::drawTextCentered(dl, font, 11.8f * k, ImVec2(vboxX + vboxW * 0.5f, trackCy),
                                                podval_ui::scaleAlpha(podval_ui::kWhite, ca), valBuf, true);

                    bool overSl = inside(io_mx, io_my, trackX - 10.f * k, sy, trackX + trackW + 8.f * k, sy + row_h);
                    if (press && overSl && !touch_drag && !any_popup) { s_drag = &st; ui_sound::resetSliderTrack(); }
                    if (s_drag == &st && down && !touch_drag) {
                        float prevV = *st.f;
                        float v = st.lo + ((io_mx - trackX) / trackW) * (st.hi - st.lo);
                        if (v < st.lo) v = st.lo;
                        if (v > st.hi) v = st.hi;
                        if (st.step > 0.001f) v = roundf(v / st.step) * st.step;
                        *st.f = v;
                        if (fabsf(v - prevV) > 1e-4f) {
                            if (st.f == &opt_ui_sound_vol) {
                                ui_sound::setConfig(opt_ui_sounds, opt_ui_sound_vol * 0.01f);
                            }
                            float nt = (st.hi > st.lo) ? ((v - st.lo) / (st.hi - st.lo)) : 0.5f;
                            ui_sound::sliderTick(nt);
                        }
                        has_slider_bubble = true;
                        bubble_cx = thumbX;
                        bubble_top_y = sy - 34.f * k;
                        bubble_label = std::string(st.name ? st.name : "") + ": " + valBuf;
                    }

                    if (mtap && inside(io_mx, io_my, vboxX, sy, vboxX + vboxW, sy + row_h)) {
                        float prevV = *st.f;
                        float inc = (st.step > 0.001f) ? st.step : ((st.hi - st.lo) * 0.05f);
                        float nv = *st.f + ((io_mx >= vboxX + vboxW * 0.5f) ? inc : -inc);
                        if (nv < st.lo) nv = st.lo;
                        if (nv > st.hi) nv = st.hi;
                        if (st.step > 0.001f) nv = roundf(nv / st.step) * st.step;
                        *st.f = nv;
                        if (st.f == &opt_ui_sound_vol) {
                            ui_sound::setConfig(opt_ui_sounds, opt_ui_sound_vol * 0.01f);
                            saveConfig();
                        }
                        if (fabsf(nv - prevV) > 1e-4f) {
                            float nt = (st.hi > st.lo) ? ((nv - st.lo) / (st.hi - st.lo)) : 0.5f;
                            ui_sound::sliderTick(nt, true);
                        }
                        mtap = false;
                    }
                } else if (st.kind == SET_TYPE) {

                    bool is_gallery = isPhotoGallerySetting(&st);
                    std::string galPf; int galSk = 0; bool galStc = true;
                    bool has_gal_photo = (is_gallery && st.i) && resolvePhotoTargetForSetting(&st, *st.i, galPf, galSk, galStc);
                    float boxW = 124.f * k;
                    float boxH = 24.f * k;
                    float boxX = rightX - boxW;
                    float boxY = sy + (row_h - boxH) * 0.5f;

                    float thumbW = has_gal_photo ? (36.f * k) : 0.f;
                    float thumbGap = has_gal_photo ? (6.f * k) : 0.f;
                    float lblMaxX = boxX - thumbW - thumbGap - 8.f * k;

                    dl->PushClipRect(ImVec2(leftX, sy), ImVec2(lblMaxX, sy + row_h), true);
                    ImVec2 nm = font->CalcTextSizeA(13.2f * k, FLT_MAX, 0.f, st.name);
                    podval_ui::drawTextEx(dl, font, 13.2f * k, ImVec2(leftX, sy + (row_h - nm.y) * 0.5f),
                                          podval_ui::scaleAlpha(podval_ui::kText, ca), st.name, false);
                    dl->PopClipRect();

                    if (has_gal_photo) {
                        ImTextureID miniTex = car_skin_previews::getOrRequestTexture(galPf, galSk, galStc);
                        float tx0 = boxX - thumbW - thumbGap, ty0 = boxY;
                        dl->AddRectFilled(ImVec2(tx0, ty0), ImVec2(tx0 + thumbW, ty0 + boxH), IM_COL32(18, 18, 22, (int)(220.f * ca)), 5.f * k);
                        if (miniTex) dl->AddImageRounded(miniTex, ImVec2(tx0, ty0), ImVec2(tx0 + thumbW, ty0 + boxH), ImVec2(0, 0), ImVec2(1, 1), IM_COL32(255, 255, 255, (int)(255.f * ca)), 5.f * k);
                        dl->AddRect(ImVec2(tx0, ty0), ImVec2(tx0 + thumbW, ty0 + boxH), IM_COL32(255, 255, 255, (int)(44.f * ca)), 5.f * k, 0, 1.0f);
                    }

                    const char* cur = (&st == &s_sets_custom_music[2])
                        ? (!opt_custom_music_name.empty() ? opt_custom_music_name.c_str() : "Выбрать...")
                        : ((st.opt_names && st.i && *st.i >= 0 && *st.i < st.opts) ? st.opt_names[*st.i] : "Выбрать...");
                    bool hov = inside(io_mx, io_my, x + 6.f * k, sy, x + cell_w - 6.f * k, sy + row_h);
                    podval_ui::drawDropdownBox(dl, font, boxX, boxY, boxW, boxH, cur, 12.0f * k, hov, ca, k);

                    if (mtap && hov) {
                        ui_sound::click();
                        if (&st == &s_sets_custom_music[2]) {
                            refreshMp3PickerUi(true, false);
                            if (!g_mp3_picker_has_real_files) music_mod::openSystemMp3Picker();
                            else picker_open(&st);
                        } else if (&st == &s_sets_skin_list[0]) {
                            refreshSkinNamesList(true);
                            s_sets_skin_list[0].opts = g_skin_names_count;
                            s_sets_skin_list[0].opt_names = g_skin_names_ptrs;
                            picker_open(&st);
                        } else {
                            picker_open(&st);
                        }
                        mtap = false;
                    }
                } else if (st.kind == SET_COLOR) {

                    float swSz = 21.f * k;
                    float sx0 = rightX - swSz;
                    float sy0 = sy + (row_h - swSz) * 0.5f;
                    dl->PushClipRect(ImVec2(leftX, sy), ImVec2(sx0 - 8.f * k, sy + row_h), true);
                    ImVec2 nm = font->CalcTextSizeA(13.2f * k, FLT_MAX, 0.f, st.name);
                    podval_ui::drawTextEx(dl, font, 13.2f * k, ImVec2(leftX, sy + (row_h - nm.y) * 0.5f),
                                          podval_ui::scaleAlpha(podval_ui::kText, ca), st.name, false);
                    dl->PopClipRect();

                    ImU32 cc = podval_ui::colFromVec4(*st.c, ca);
                    dl->AddRectFilled(ImVec2(sx0, sy0), ImVec2(sx0 + swSz, sy0 + swSz), cc, 6.f * k);
                    dl->AddRect(ImVec2(sx0, sy0), ImVec2(sx0 + swSz, sy0 + swSz), IM_COL32(255, 255, 255, (int)(58.f * ca)), 6.f * k, 0, 1.0f);
                    if (mtap && inside(io_mx, io_my, sx0 - 6.f * k, sy, rightX + 4.f * k, sy + row_h)) {
                        cpop_open(st.c);
                        mtap = false;
                    }
                } else if (st.kind == SET_COLOR2) {
                    float swSz = 21.f * k, swGap = 6.f * k;
                    float sx2 = rightX - swSz;
                    float sx1 = sx2 - swSz - swGap;
                    float sy0 = sy + (row_h - swSz) * 0.5f;
                    dl->PushClipRect(ImVec2(leftX, sy), ImVec2(sx1 - 8.f * k, sy + row_h), true);
                    ImVec2 nm = font->CalcTextSizeA(13.2f * k, FLT_MAX, 0.f, st.name);
                    podval_ui::drawTextEx(dl, font, 13.2f * k, ImVec2(leftX, sy + (row_h - nm.y) * 0.5f),
                                          podval_ui::scaleAlpha(podval_ui::kText, ca), st.name, false);
                    dl->PopClipRect();

                    dl->AddRectFilled(ImVec2(sx1, sy0), ImVec2(sx1 + swSz, sy0 + swSz), podval_ui::colFromVec4(*st.c, ca), 6.f * k);
                    dl->AddRect(ImVec2(sx1, sy0), ImVec2(sx1 + swSz, sy0 + swSz), IM_COL32(255, 255, 255, (int)(58.f * ca)), 6.f * k, 0, 1.0f);
                    dl->AddRectFilled(ImVec2(sx2, sy0), ImVec2(sx2 + swSz, sy0 + swSz), podval_ui::colFromVec4(*st.c2, ca), 6.f * k);
                    dl->AddRect(ImVec2(sx2, sy0), ImVec2(sx2 + swSz, sy0 + swSz), IM_COL32(255, 255, 255, (int)(58.f * ca)), 6.f * k, 0, 1.0f);
                    if (mtap && inside(io_mx, io_my, sx1 - 4.f * k, sy, sx1 + swSz + 2.f * k, sy + row_h)) { cpop_open(st.c); mtap = false; }
                    if (mtap && inside(io_mx, io_my, sx2 - 2.f * k, sy, sx2 + swSz + 4.f * k, sy + row_h)) { cpop_open(st.c2); mtap = false; }
                }
            }
            dl->PopClipRect();
        }

        col_y[col] += block_h + cgap;
    }
    if (is_mods_car_filter && seen_cars_sep && g_carModCatIdx == CAR_CAT_ACTIVE && shown_car_mods == 0) {
        drawEmptyActiveCarsCard();
    }

    float content_bottom = fmaxf(col_y[0], col_y[1]);
    if (content_bottom > fty) content_bottom -= cgap;
    float max_scroll = content_bottom - view_bot;
    if (max_scroll < 0.f) max_scroll = 0.f;
    if (scroll > max_scroll) { scroll = max_scroll; scroll_vel = 0.f; }
    if (scroll < 0.f) { scroll = 0.f; scroll_vel = 0.f; }

    s_sb_max = max_scroll;
    if (max_scroll > 2.f * k) {
        float trTop = fty + 3.f * k, trBot = view_bot - 3.f * k, trH = trBot - trTop;
        float viewH = view_bot - fty;
        float thH = fmaxf(38.f * k, trH * (viewH / (viewH + max_scroll)));
        if (thH > trH * 0.85f) thH = trH * 0.85f;
        float thY = trTop + (trH - thH) * (scroll / max_scroll);
        s_sb_trTop = trTop; s_sb_trBot = trBot; s_sb_thY = thY; s_sb_thH = thH;

        bool sbGrab = (drag_zone == 3 && down);
        bool isModsTab = (tab == 5);
        float barW = sbGrab ? (8.0f * k) : (isModsTab ? (5.2f * k) : (4.0f * k));
        float sbX  = P(kCanvasW - 5.5f, 0.f).x - barW;
        float rad  = barW * 0.5f;
        dl->AddRectFilled(ImVec2(sbX, trTop), ImVec2(sbX + barW, trBot),
                          IM_COL32(255, 255, 255, (int)((sbGrab ? 36.f : 18.f) * anim)), rad);
        ImU32 thumbCol = sbGrab
            ? podval_ui::scaleAlpha(accCol, anim)
            : IM_COL32(255, 255, 255, (int)((isModsTab ? 148.f : 118.f) * anim));
        dl->AddRectFilled(ImVec2(sbX, thY), ImVec2(sbX + barW, thY + thH), thumbCol, rad);

        if (sbGrab || isModsTab) {
            float gcx = sbX + barW * 0.5f;
            float gcy = thY + thH * 0.5f;
            ImU32 gcol = sbGrab ? IM_COL32(18, 18, 22, (int)(200.f * anim)) : IM_COL32(20, 22, 28, (int)(135.f * anim));
            for (int gi = -1; gi <= 1; ++gi) {
                dl->AddCircleFilled(ImVec2(gcx, gcy + gi * 4.5f * k), 1.0f * k, gcol);
            }
        }
    } else {
        s_sb_trTop = s_sb_trBot = s_sb_thY = s_sb_thH = 0.f;
    }

    dl->PopClipRect();

    if (has_slider_bubble && font) {
        ImVec2 bsz = font->CalcTextSizeA(13.5f * k, FLT_MAX, 0.f, bubble_label.c_str());
        float bw = bsz.x + 20.f * k, bh = 28.f * k;
        float bx = bubble_cx - bw * 0.5f;
        float by = bubble_top_y;
        if (bx < P(196.f, 0.f).x) bx = P(196.f, 0.f).x;
        if (bx + bw > P(kCanvasW - 10.f, 0.f).x) bx = P(kCanvasW - 10.f, 0.f).x - bw;
        podval_ui::drawSurface(dl, bx, by, bw, bh, bh * 0.5f, 1.0f, k,  true,  true);
        podval_ui::drawTextCentered(dl, font, 13.5f * k, ImVec2(bx + bw * 0.5f, by + bh * 0.5f), whiteA, bubble_label.c_str(), true);
    }

    cpop_draw(dl, sc, io.MousePos.x, io.MousePos.y, ox, oy, mw, mh, press, tap, down);
    picker_render(dl, ox, oy, mw, mh, sc, press, tap, down, io.MousePos.x, io.MousePos.y);
    pump_render(dl, sc, press, tap, down, io.MousePos.x, io.MousePos.y);
    confirm_render(dl, ox, oy, mw, mh, sc, tap, io.MousePos.x, io.MousePos.y);
    if (yandex_music::g_open.load()) {
        yandex_music::renderWindow(dl, sw, sh, sc, press, tap, down, io.MousePos.x, io.MousePos.y, theme);
    } else if (yandex_music::g_is_playing.load()) {
        yandex_music::tick();
    }
    if (vk_music::g_open.load()) {
        vk_music::renderWindow(dl, sw, sh, sc, press, tap, down, io.MousePos.x, io.MousePos.y, theme);
    } else if (vk_music::g_is_playing.load()) {
        vk_music::tick();
    }
    version_dialog_render(dl, sw, sh, sc, tap, io.MousePos.x, io.MousePos.y);
    key_dialog_render(dl, sw, sh, sc, tap, io.MousePos.x, io.MousePos.y);

    if (!down) {
        static bool s_cfgWatchInit = false;
        static bool s_wEspOn, s_wLines, s_wRgb, s_wLoc;
        static float s_wScale, s_wDist, s_wR, s_wG, s_wB;
        if (!s_cfgWatchInit) {
            s_cfgWatchInit = true;
            s_wEspOn = opt_esp_enabled; s_wLines = opt_esp_lines;
            s_wRgb = opt_esp_rainbow; s_wLoc = opt_esp_show_local;
            s_wScale = opt_esp_scale; s_wDist = opt_esp_max_dist;
            s_wR = opt_esp_color.x; s_wG = opt_esp_color.y; s_wB = opt_esp_color.z;
        } else if (s_wEspOn != opt_esp_enabled || s_wLines != opt_esp_lines ||
                   s_wRgb != opt_esp_rainbow || s_wLoc != opt_esp_show_local ||
                   fabsf(s_wScale - opt_esp_scale) > 0.01f || fabsf(s_wDist - opt_esp_max_dist) > 0.5f ||
                   fabsf(s_wR - opt_esp_color.x) > 0.004f || fabsf(s_wG - opt_esp_color.y) > 0.004f || fabsf(s_wB - opt_esp_color.z) > 0.004f) {
            s_wEspOn = opt_esp_enabled; s_wLines = opt_esp_lines;
            s_wRgb = opt_esp_rainbow; s_wLoc = opt_esp_show_local;
            s_wScale = opt_esp_scale; s_wDist = opt_esp_max_dist;
            s_wR = opt_esp_color.x; s_wG = opt_esp_color.y; s_wB = opt_esp_color.z;
            saveConfig();
        }
    }
}
