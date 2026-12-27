#pragma once

#include "imgui.h"
#include "../obfuscate.h"
#include "../core/sync_string.hpp"
#include <string>
#include <vector>
#include <mutex>
#include <atomic>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

struct Vector3 {
    float x, y, z;
};

enum CustomCarModelId {
    CUSTOM_CAR_NONE = 0,
    CUSTOM_CAR_MERC = 1,
    CUSTOM_CAR_JEEP = 2,
    CUSTOM_CAR_C37  = 3,
    CUSTOM_CAR_CLS   = 4,
    CUSTOM_CAR_S65   = 5,
    CUSTOM_CAR_CAMRY = 6,
    CUSTOM_CAR_E34   = 7,
    CUSTOM_CAR_GT3   = 8,
    CUSTOM_CAR_M5    = 9,
    CUSTOM_CAR_GTR   = 10,
    CUSTOM_CAR_CHEBUREK = 11,
    CUSTOM_CAR_AZIMUT = 12,
    CUSTOM_CAR_MCBOAT = 13,
    CUSTOM_CAR_T34    = 14,
    CUSTOM_CAR_COCACOLA = 15,
    CUSTOM_CAR_M3     = 16,
    CUSTOM_CAR_ROSSA  = 17,
    CUSTOM_CAR_M8     = 18,
    CUSTOM_CAR_SUPRA  = 19,
    CUSTOM_CAR_R33    = 20,
    CUSTOM_CAR_CHARGER = 21,
    CUSTOM_CAR_S1000RR = 22,
    CUSTOM_CAR_PEELP50 = 23,
    CUSTOM_CAR_VAZ2115 = 24,
    CUSTOM_CAR_VAZ2115_SPORT = 25,
    CUSTOM_CAR_C219    = 26,
    CUSTOM_CAR_PARTA   = 27,
    CUSTOM_CAR_KALINA  = 28,
    CUSTOM_CAR_X7      = 29,
    CUSTOM_CAR_GLS600  = 30,
    CUSTOM_CAR_GRANTA_FL = 31,
    CUSTOM_CAR_R35_LE  = 32,
    CUSTOM_CAR_M2      = 33
};

struct CustomCarSpec {
    CustomCarModelId kind = CUSTOM_CAR_NONE;
    bool  wheels      = true;
    int   paintMode   = 0;
    float rideY       = 0.0f;
    float scale       = 1.0f;
    float wheelScale  = 1.0f;
    float wheelOffset = 0.0f;
    bool  demoGhost   = false;
};

struct PlayerInfo {
    int viewId;
    int ownerId;
    Vector3 pos;
    Vector3 rot;
    std::string nick;
    std::string playFabId;
    bool isMaster;
    bool isMine;
    bool isLocal;
    long long lastSeenMs = 0;
    std::string carName = "";
    int skinId = 0;
    bool hasElementMod = false;
    bool hasElementPro = false;
    bool hasElementProPlus = false;
    Vector3 labelPos = { 0.0f, 0.0f, 0.0f };
    bool labelVisible = false;
};

inline bool opt_tp_markers = true;
inline bool opt_coin_anti_tp = true;
inline bool opt_coin_repel_others = false;
inline bool opt_unlock_pump_combine = true;
inline int opt_unlock_pump_level = 50;
inline int opt_unlock_pump_engine = 50;
inline int opt_unlock_pump_brake = 50;
inline int opt_unlock_pump_handle = 50;

inline int clampPumpLvl(int v) { return (v < 1) ? 1 : (v > 100 ? 100 : v); }
inline int getPumpEngineLevel() { return clampPumpLvl(opt_unlock_pump_combine ? opt_unlock_pump_level : opt_unlock_pump_engine); }
inline int getPumpBrakeLevel()  { return clampPumpLvl(opt_unlock_pump_combine ? opt_unlock_pump_level : opt_unlock_pump_brake); }
inline int getPumpHandleLevel() { return clampPumpLvl(opt_unlock_pump_combine ? opt_unlock_pump_level : opt_unlock_pump_handle); }
inline int s_lang = 0;
inline bool showTokens = false;
inline float flingPower = 5.0f;

inline bool automatic_transmission = true;

inline bool opt_neon_custom = false;
inline bool opt_neon_rainbow = true;
inline float opt_neon_speed = 1.0f;
inline ImVec4 opt_neon_color = ImVec4(0.0f, 1.0f, 1.0f, 1.0f);
inline bool opt_bypass_room_password = true;
inline bool opt_free_market_skins = true;

inline bool no_night = false;
inline float sun_brightness = 1.0f;
inline bool autoCloneEnabled = false;
inline int clone_mode = 0;
inline int clone_speed_idx = 0;
inline float carCloneRateMs = 1000.0f;
inline long long lastCloneTime = 0;

inline bool opt_noclip_ignore_layers = false;

inline bool opt_speedhack = false;
inline float speedhackValue = 2.0f;

inline bool opt_hud_binds = true;
inline float opt_hud_binds_x = -1.0f;
inline float opt_hud_binds_y = -1.0f;
inline bool opt_hud_binds_collapsed = false;
inline bool opt_bind_rocket = true;
inline bool opt_bind_speedhack = true;
inline bool opt_bind_noclip = true;
inline bool opt_bind_fling = true;
inline bool opt_bind_block = true;
inline bool opt_bind_tp1 = true;
inline bool opt_bind_fpv = true;
inline bool opt_bind_god_flight = true;
inline bool btn_reset_binds_pos = false;

inline bool  opt_ball_hud_visible = true;
inline bool  opt_ball_ctrl_active = false;
inline float opt_ball_speed       = 26.0f;
inline float opt_ball_pip_scale   = 1.00f;
inline bool  opt_ball_hold_owner  = true;
inline float opt_ball_btn_x       = -1.0f;
inline float opt_ball_btn_y       = -1.0f;
inline float opt_ball_joy_x       = -1.0f;
inline float opt_ball_joy_y       = -1.0f;
inline float opt_ball_pip_x       = -1.0f;
inline float opt_ball_pip_y       = -1.0f;
inline bool  btn_reset_ball_hud   = false;

inline bool opt_car_scale = false;
inline float carScaleValue = 1.0f;

inline bool opt_stance_enabled = false;
inline float opt_stance_camber_front = 0.0f;
inline float opt_stance_camber_rear = 0.0f;
inline float opt_stance_offset_front = 0.0f;
inline float opt_stance_offset_rear = 0.0f;
inline float opt_stance_clearance = 0.5f;

inline bool opt_diff_lock = false;
inline bool opt_instant_shift = false;

inline bool opt_drive_swap = false;
inline int opt_drive_swap_type = 2;
inline std::atomic<int> g_live_stock_drive_type{-1};

inline bool opt_manual_gearbox = false;
inline int opt_manual_ui_style = 0;
inline int opt_manual_clutch_mode = 0;
inline int opt_clutch_input_mode = 0;
inline float opt_clutch_bite_point = 0.45f;
inline float opt_clutch_sharpness = 1.25f;
inline float opt_clutch_release_speed = 8.5f;
inline float opt_clutch_shift_threshold = 0.55f;
inline float opt_manual_ui_scale = 1.00f;
inline float opt_manual_ui_opacity = 0.90f;
inline int opt_manual_layout_preset = 0;
inline float opt_gearbox_x = -1.0f;
inline float opt_gearbox_y = -1.0f;
inline float opt_clutch_x = -1.0f;
inline float opt_clutch_y = -1.0f;
inline bool opt_manual_edit_pos = false;
inline bool btn_manual_edit_pos_open = false;
inline bool btn_manual_reset_pos = false;
inline bool opt_rocket_speed_300 = false;
inline bool opt_infinite_turbo = false;
inline bool opt_ghost_car = false;
inline bool opt_spider_magnet = false;
inline bool opt_god_flight = false;
inline float opt_god_flight_speed = 42.0f;
inline float opt_god_flight_vert_speed = 24.0f;
inline float opt_god_flight_turn_speed = 115.0f;
inline float opt_spider_force = 42.0f;
inline float opt_spider_turn_speed = 16.0f;
inline bool opt_spider_camera = true;
inline bool opt_spider_auto_climb = true;
inline std::atomic<bool> g_spider_on_surface{false};

inline bool opt_wheel_friction = false;
inline float wheelSideGripValue = 1.0f;
inline float wheelFwdGripValue = 1.0f;

inline bool opt_custom_fov = false;
inline float customFovValue = 60.0f;

inline bool  opt_fpv_view = false;
inline float opt_fpv_fov = 68.0f;
inline float opt_fpv_offset_y = 0.0f;
inline float opt_fpv_offset_z = 0.0f;
inline float opt_fpv_offset_x = 0.0f;
inline bool  opt_fpv_drift_look = true;
inline bool  g_local_car_has_interior = false;

inline bool opt_unlock_all_cars = false;
inline float customCarId = 0.0f;

inline bool opt_force_master = false;
inline long long lastForceMasterMs = 0;

inline bool opt_anti_ban = false;
inline bool opt_anti_kick = false;
inline bool opt_freeze_all = false;

inline bool opt_force_coin = false;
inline float coin_spawn_rate_ms = 500.0f;
inline int selected_coin_player = 0;
inline long long lastCoinSpawnMs = 0;
const int MAX_COIN_PLAYERS = 17;
inline int coin_player_viewids[MAX_COIN_PLAYERS] = { 0 };
inline int coin_player_count = 0;

inline bool opt_ram_card_enabled = false;
inline bool opt_ram_spectate = true;
inline bool opt_ram_active = false;
inline int selected_ram_player = 0;
inline int ram_player_viewids[16] = { -1 };
inline int ram_player_count = 0;
inline bool btn_toggle_ram = false;

inline bool  opt_phantom_ram_card_enabled = false;
inline bool  opt_phantom_ram_spectate = true;
inline bool  opt_phantom_ram_active = false;
inline int   opt_phantom_ram_car_idx = 0;
inline float opt_phantom_ram_speed = 500.0f;
inline bool  btn_toggle_phantom_ram = false;
inline float opt_pram_pip_x = -1.0f;
inline float opt_pram_pip_y = -1.0f;

inline float opt_tire_puncture_sec = 30.0f;
inline std::atomic<bool> g_in_crown_mode{false};
inline std::string g_tire_puncture_status = "Готово";

inline bool opt_eternal_crown = false;
inline bool opt_anti_bomb = false;
inline bool opt_fake_max_players_6 = false;

inline bool opt_drift_multiplier = false;
inline int opt_drift_multiplier_val = 5;
inline bool opt_drift_never_drop_combo = false;
inline int opt_drift_combo_val = 10;
inline bool opt_drift_angle_assist = false;
inline float opt_drift_assist_angle = 50.0f;
inline bool opt_drift_physics = false;
inline float opt_drift_rear_slip = 0.32f;
inline float opt_drift_steer_angle = 56.0f;

#include "KittyMemory/KittyMemory.h"
#include <cstdio>

inline bool opt_custom_prefab_override = false;
inline int custom_prefab_idx = 0;
inline int selected_skin_idx = 0;
inline int g_theme_idx = 8;
inline bool isLiquidGlassTheme() { return g_theme_idx == 8; }
inline bool opt_hide_spawned_cars_locally = false;
inline bool opt_black_sky = false;
inline bool opt_snow_colosseum = false;
inline bool opt_snow_ice_drift = true;
inline bool opt_snow_winter_fog = true;
inline bool opt_snow_fall = false;
inline float opt_snow_density = 1.0f;
inline float opt_snow_speed = 1.0f;
inline bool opt_snow_winter_tint = true;

inline bool opt_chat_spammer = false;
inline std::string opt_chat_spam_text = "Лучший чит в тг @ElementMOD, успейте скачать бесплатно";
inline bool opt_chat_spam_rainbow = true;
inline bool opt_chat_spam_anti_dup = true;

inline bool opt_drone_enabled = false;
inline float opt_drone_speed = 32.0f;
inline float opt_drone_scale = 0.42f;
inline bool opt_drone_fpv = false;
inline float g_drone_joy_x = 0.0f;
inline float g_drone_joy_y = 0.0f;
inline float g_drone_vert = 0.0f;
inline float g_drone_turn = 0.0f;
inline float g_drone_look_dx = 0.0f;
inline float g_drone_alt_disp = 0.0f;

inline bool opt_telekinesis = false;
inline float opt_tk_throw_power = 1.0f;
inline bool opt_tk_noclip = false;
inline bool opt_tk_auto_release = false;
inline bool opt_tk_pip_cam = true;
inline float opt_tk_pip_x = -1.0f;
inline float opt_tk_pip_y = -1.0f;
inline float opt_tk_pip_scale = 1.0f;
inline float g_drone_spd_disp = 0.0f;
inline float g_drone_hdg_disp = 0.0f;
inline bool btn_drone_respawn = false;

inline bool opt_ad_gazelle = false;
inline bool opt_ad_gazelle_attract = true;
inline bool opt_ad_gazelle_my_cam = true;
inline bool opt_ad_gazelle_chat = true;
inline bool btn_ad_gazelle_pull_now = false;

enum NativeKbTarget : int {
    KB_TARGET_NONE = 0,
    KB_TARGET_CHAT_SPAM = 1,
    KB_TARGET_NICKNAME = 2,
    KB_TARGET_PLAYFAB_ID = 3,
    KB_TARGET_CLAN_TAG = 4,
    KB_TARGET_CLAN_TITLE = 5,
    KB_TARGET_FAKE_RUB = 6,
    KB_TARGET_FAKE_GM = 7,
    KB_TARGET_FAKE_FR = 8,
    KB_TARGET_PRO_KEY = 9,
    KB_TARGET_SESSION_TOKEN = 10,
    KB_TARGET_MENU_SEARCH = 11
};
inline std::mutex g_nativeKbMutex;
inline std::atomic<bool> g_native_kb_active{false};
inline bool g_kb_pending_open = false;
inline bool g_kb_pending_set_text = false;
inline bool g_kb_pending_close = false;
inline bool g_kb_pending_commit = false;
inline int  g_kb_target = KB_TARGET_NONE;
inline int  g_kb_type = 0;
inline std::string g_kb_title = "";
inline std::string g_kb_live_text = "";
inline std::string g_kb_set_text_val = "";
inline bool g_kb_saved_menu_vis = false;
inline bool g_kb_saved_key_dlg = false;
inline bool g_kb_saved_tok_dlg = false;
inline std::string g_menu_search_query = "";
struct SnowCamSnapshot {
    bool valid = false;
    Vector3 pos = { 0.f, 0.f, 0.f };
    Vector3 forward = { 0.f, 0.f, 1.f };
    Vector3 up = { 0.f, 1.f, 0.f };
    Vector3 right = { 1.f, 0.f, 0.f };
    float fovDeg = 60.f;
};
inline SnowCamSnapshot g_snowCamSnapshot;
inline std::mutex g_snowCamMutex;

inline bool opt_circle_expanded = false;
inline bool opt_circle_active = false;
inline bool opt_circle_center_set = false;
inline float opt_circle_diameter = 24.0f;
inline Vector3 opt_circle_center = { 0.f, 0.f, 0.f };
inline bool opt_circle_need_stop_restore = false;

struct CircleSlotDraw {
    Vector3 pos = { 0.f, 0.f, 0.f };
    float hitboxLen = 5.0f;
    int ringIdx = 0;
};
inline std::vector<CircleSlotDraw> g_circleDrawSlots;
inline int g_circleRingCount = 1;
inline float g_circleOuterRadius = 12.0f;
inline std::mutex g_circleDrawMutex;
inline bool opt_custom_view_distance = false;
inline float opt_view_distance = 1500.0f;
inline bool opt_motion_trail = false;
inline float opt_trail_duration = 1.5f;
inline int opt_trail_color_mode = 0;
inline bool opt_purple_aura = false;
inline float opt_purple_aura_power = 1.0f;
inline bool opt_gold_led_body = false;
inline int opt_body_shader_style = 0;
inline float opt_gold_led_tiling = 5.0f;
inline float opt_gold_led_power = 0.95f;
inline float opt_body_shader_rim = 0.55f;
inline bool opt_body_shader_glow = false;
inline bool opt_merc_visual = false;
inline bool opt_merc_only_baklajan = true;
inline bool opt_merc_wheels = true;
inline int opt_merc_paint_mode = 0;
inline float opt_merc_ride_y = 0.0f;
inline float opt_merc_scale = 1.0f;
inline float opt_merc_wheel_scale = 1.0f;
inline float opt_merc_wheel_offset = 0.0f;
inline bool opt_jeep_visual = false;
inline bool opt_jeep_only_oka = true;
inline bool opt_jeep_wheels = true;
inline int opt_jeep_paint_mode = 0;
inline float opt_jeep_ride_y = 0.0f;
inline float opt_jeep_scale = 1.0f;
inline float opt_jeep_wheel_scale = 1.0f;
inline float opt_jeep_wheel_offset = 0.0f;
inline bool opt_c37_visual = false;
inline bool opt_c37_only_bizon = true;
inline bool opt_c37_wheels = true;
inline float opt_c37_ride_y = 0.0f;
inline float opt_c37_scale = 1.0f;
inline float opt_c37_wheel_scale = 1.0f;
inline float opt_c37_wheel_offset = 0.0f;
inline bool opt_cls_visual = false;
inline bool opt_cls_only_priora = true;
inline bool opt_cls_wheels = true;
inline int opt_cls_paint_mode = 0;
inline float opt_cls_ride_y = 0.0f;
inline float opt_cls_scale = 1.0f;
inline float opt_cls_wheel_scale = 1.0f;
inline float opt_cls_wheel_offset = 0.0f;
inline bool opt_s65_visual = false;
inline bool opt_s65_only_vesta = true;
inline bool opt_s65_wheels = true;
inline int opt_s65_paint_mode = 0;
inline float opt_s65_ride_y = 0.0f;
inline float opt_s65_scale = 1.0f;
inline float opt_s65_wheel_scale = 1.0f;
inline float opt_s65_wheel_offset = 0.0f;
inline bool opt_camry_visual = false;
inline bool opt_camry_only_granta = true;
inline bool opt_camry_wheels = true;
inline int opt_camry_paint_mode = 0;
inline float opt_camry_ride_y = 0.0f;
inline float opt_camry_scale = 1.0f;
inline float opt_camry_wheel_scale = 1.0f;
inline float opt_camry_wheel_offset = 0.0f;
inline bool opt_e34_visual = false;
inline bool opt_e34_only_21099 = true;
inline bool opt_e34_wheels = true;
inline int opt_e34_paint_mode = 0;
inline float opt_e34_ride_y = 0.0f;
inline float opt_e34_scale = 1.0f;
inline float opt_e34_wheel_scale = 1.0f;
inline float opt_e34_wheel_offset = 0.0f;
inline bool opt_gt3_visual = false;
inline bool opt_gt3_only_marussia = true;
inline bool opt_gt3_wheels = true;
inline int opt_gt3_paint_mode = 0;
inline float opt_gt3_ride_y = 0.0f;
inline float opt_gt3_scale = 1.0f;
inline float opt_gt3_wheel_scale = 1.0f;
inline float opt_gt3_wheel_offset = 0.0f;
inline bool opt_m5_visual = false;
inline bool opt_m5_only_gaz3102 = true;
inline bool opt_m5_wheels = true;
inline int opt_m5_paint_mode = 0;
inline float opt_m5_ride_y = 0.0f;
inline float opt_m5_scale = 1.0f;
inline float opt_m5_wheel_scale = 1.0f;
inline float opt_m5_wheel_offset = 0.0f;
inline bool opt_m3_visual = false;
inline bool opt_m3_only_2110 = true;
inline bool opt_m3_physics = true;
inline bool opt_m3_wheels = true;
inline int opt_m3_paint_mode = 0;
inline float opt_m3_ride_y = 0.0f;
inline float opt_m3_scale = 1.0f;
inline float opt_m3_wheel_scale = 1.0f;
inline float opt_m3_wheel_offset = 0.0f;
inline bool opt_rossa_visual = false;
inline bool opt_rossa_only_marussia = true;
inline bool opt_rossa_wheels = true;
inline int opt_rossa_paint_mode = 2;
inline float opt_rossa_ride_y = 0.0f;
inline float opt_rossa_scale = 1.0f;
inline float opt_rossa_wheel_scale = 1.0f;
inline float opt_rossa_wheel_offset = 0.0f;
inline bool opt_m8_visual = false;
inline bool opt_m8_only_priora = true;
inline bool opt_m8_wheels = true;
inline int opt_m8_paint_mode = 0;
inline float opt_m8_ride_y = 0.0f;
inline float opt_m8_scale = 1.0f;
inline float opt_m8_wheel_scale = 1.0f;
inline float opt_m8_wheel_offset = 0.0f;
inline bool opt_supra_visual = false;
inline bool opt_supra_only_himera = true;
inline bool opt_supra_wheels = true;
inline float opt_supra_ride_y = 0.0f;
inline float opt_supra_scale = 1.0f;
inline float opt_supra_wheel_scale = 1.0f;
inline float opt_supra_wheel_offset = 0.0f;
inline bool opt_r33_visual = false;
inline bool opt_r33_only_gaz24 = true;
inline bool opt_r33_wheels = true;
inline int opt_r33_paint_mode = 0;
inline float opt_r33_ride_y = 0.0f;
inline float opt_r33_scale = 1.0f;
inline float opt_r33_wheel_scale = 1.0f;
inline float opt_r33_wheel_offset = 0.0f;
inline bool opt_charger_visual = false;
inline bool opt_charger_only_gaz3102 = true;
inline bool opt_charger_wheels = true;
inline int opt_charger_paint_mode = 0;
inline float opt_charger_ride_y = 0.0f;
inline float opt_charger_scale = 1.0f;
inline float opt_charger_wheel_scale = 1.0f;
inline float opt_charger_wheel_offset = 0.0f;
inline bool opt_s1000rr_visual = false;
inline bool opt_s1000rr_only_2106 = true;
inline bool opt_s1000rr_physics = true;
inline bool opt_s1000rr_moto_cam = true;
inline bool opt_s1000rr_sound = true;
inline float opt_s1000rr_sound_vol = 0.75f;
inline float opt_s1000rr_ride_y = 0.0f;
inline float opt_s1000rr_scale = 1.15f;
inline bool opt_peelp50_visual = false;
inline bool opt_peelp50_only_oka = true;
inline int opt_peelp50_paint_mode = 0;
inline float opt_peelp50_ride_y = 0.0f;
inline float opt_peelp50_scale = 1.0f;
inline bool opt_vaz2115_visual = false;
inline bool opt_vaz2115_only_2114 = true;
inline int opt_vaz2115_skin_mode = 0;
inline int opt_vaz2115_paint_mode = 0;
inline bool opt_vaz2115_wheels = true;
inline float opt_vaz2115_ride_y = 0.0f;
inline float opt_vaz2115_scale = 1.0f;
inline float opt_vaz2115_wheel_scale = 1.0f;
inline float opt_vaz2115_wheel_offset = 0.0f;
inline bool opt_c219_visual = false;
inline bool opt_c219_only_priora = true;
inline int opt_c219_paint_mode = 0;
inline bool opt_c219_wheels = true;
inline float opt_c219_ride_y = 0.0f;
inline float opt_c219_scale = 1.0f;
inline float opt_c219_wheel_scale = 1.0f;
inline float opt_c219_wheel_offset = 0.0f;
inline bool opt_parta_visual = false;
inline bool opt_parta_only_2106 = true;
inline bool opt_parta_wheels = true;
inline float opt_parta_ride_y = 0.0f;
inline float opt_parta_scale = 1.0f;
inline float opt_parta_wheel_scale = 1.0f;
inline float opt_parta_wheel_offset = 0.0f;
inline bool opt_kalina_visual = false;
inline bool opt_kalina_only_oka = true;
inline int opt_kalina_paint_mode = 0;
inline bool opt_kalina_wheels = true;
inline float opt_kalina_ride_y = 0.0f;
inline float opt_kalina_scale = 1.0f;
inline float opt_kalina_wheel_scale = 1.0f;
inline float opt_kalina_wheel_offset = 0.0f;
inline bool opt_x7_visual = false;
inline bool opt_x7_only_oka = true;
inline int opt_x7_paint_mode = 0;
inline bool opt_x7_wheels = true;
inline float opt_x7_ride_y = -0.21f;
inline float opt_x7_scale = 1.0f;
inline float opt_x7_wheel_scale = 1.0f;
inline float opt_x7_wheel_offset = 0.0f;
inline bool opt_gls600_visual = false;
inline bool opt_gls600_only_aurus = true;
inline int opt_gls600_paint_mode = 0;
inline bool opt_gls600_bounce = false;
inline float opt_gls600_bounce_amp = 0.26f;
inline float opt_gls600_bounce_speed = 1.90f;
inline bool opt_gls600_wheels = true;
inline float opt_gls600_ride_y = -0.22f;
inline float opt_gls600_scale = 1.0f;
inline float opt_gls600_wheel_scale = 1.0f;
inline float opt_gls600_wheel_offset = 0.0f;
inline bool opt_granta_fl_visual = false;
inline bool opt_granta_fl_only_granta = true;
inline int opt_granta_fl_paint_mode = 0;
inline bool opt_granta_fl_wheels = true;
inline float opt_granta_fl_ride_y = 0.0f;
inline float opt_granta_fl_scale = 1.0f;
inline float opt_granta_fl_wheel_scale = 1.0f;
inline float opt_granta_fl_wheel_offset = 0.0f;
inline bool opt_r35_le_visual = false;
inline bool opt_r35_le_only_himera = true;
inline int opt_r35_le_paint_mode = 0;
inline bool opt_r35_le_wheels = true;
inline float opt_r35_le_ride_y = 0.0f;
inline float opt_r35_le_scale = 1.0f;
inline float opt_r35_le_wheel_scale = 1.0f;
inline float opt_r35_le_wheel_offset = 0.0f;
inline bool opt_m2_visual = false;
inline bool opt_m2_only_2114 = true;
inline int opt_m2_paint_mode = 0;
inline bool opt_m2_wheels = true;
inline float opt_m2_ride_y = 0.0f;
inline float opt_m2_scale = 1.0f;
inline float opt_m2_wheel_scale = 1.0f;
inline float opt_m2_wheel_offset = 0.0f;
inline bool opt_gtr_visual = false;
inline bool opt_gtr_only_himera = true;
inline bool opt_gtr_wheels = true;
inline int opt_gtr_paint_mode = 0;
inline float opt_gtr_ride_y = 0.0f;
inline float opt_gtr_scale = 1.0f;
inline float opt_gtr_wheel_scale = 1.0f;
inline float opt_gtr_wheel_offset = 0.0f;
inline bool opt_cheb_visual = false;
inline bool opt_cheb_only_2106_skin = true;
inline bool opt_cheb_wheels = true;
inline float opt_cheb_ride_y = 0.0f;
inline float opt_cheb_scale = 1.0f;
inline float opt_cheb_wheel_scale = 1.0f;
inline float opt_cheb_wheel_offset = 0.0f;
inline bool opt_azimut_visual = false;
inline bool opt_azimut_only_vesta = true;
inline bool opt_azimut_wheels = true;
inline int opt_azimut_paint_mode = 0;
inline bool opt_azimut_black_roof = true;
inline float opt_azimut_ride_y = -0.12f;
inline float opt_azimut_scale = 1.0f;
inline float opt_azimut_wheel_scale = 1.0f;
inline float opt_azimut_wheel_offset = 0.0f;
inline bool opt_mcboat_visual = false;
inline bool opt_mcboat_only_niva = true;
inline bool opt_mcboat_wheels = true;
inline int opt_mcboat_paint_mode = 0;
inline float opt_mcboat_ride_y = -0.04f;
inline float opt_mcboat_scale = 1.0f;
inline float opt_mcboat_wheel_scale = 1.0f;
inline float opt_mcboat_wheel_offset = 0.0f;
inline bool opt_t34_visual = false;
inline float opt_t34_ride_y = 0.0f;
inline float opt_t34_scale = 1.0f;
inline bool opt_coca_visual = false;
inline bool opt_coca_only_gazelle = true;
inline bool opt_coca_wheels = true;
inline bool opt_coca_twinkle = true;
inline float opt_coca_ride_y = 0.02f;
inline float opt_coca_scale = 1.0f;
inline float opt_coca_wheel_scale = 1.0f;
inline float opt_coca_wheel_offset = 0.0f;

inline bool opt_custom_music = false;
inline int opt_custom_music_slot = 0;
inline float opt_custom_music_volume = 1.0f;
inline std::string opt_custom_music_path = "";
inline std::string opt_custom_music_name = "";
inline bool g_custom_music_reload_req = false;
inline bool opt_tron_floor_vfx = false;
inline float opt_tron_floor_speed = 1.0f;
inline bool  opt_disco_skin = false;
inline bool g_aura_car_valid = false;
inline Vector3 g_aura_car_pos = { 0.f, 0.f, 0.f };
inline float g_aura_car_yaw = 0.0f;
inline bool opt_spoof_nickname = false;
inline std::string opt_custom_nickname = "ТГ ElementMOD";
inline std::string g_orig_nickname = "";
inline bool opt_nick_bold = false;
inline bool opt_nick_underline = false;
inline bool opt_nick_italic = false;
inline bool opt_nick_strike = false;
inline int opt_nick_color_mode = 1;

inline const char* nick_color_prefixes[11] = {
    "",
    "[FFDAB9]",
    "[FF0000]",
    "[00FF00]",
    "[00E5FF]",
    "[FFD700]",
    "[FF1493]",
    "[9400D3]",
    "[FF8C00]",
    "[FFFFFF]",
    "[1A1A1A]"
};

inline const char* nick_color_names[11] = {
    "Без цвета",
    "Персиковый",
    "Красный",
    "Зеленый",
    "Неон Cyan",
    "Золотой",
    "Розовый",
    "Фиолетовый",
    "Оранжевый",
    "Белый",
    "Темный"
};

inline std::string getFormattedNickname(const std::string& base) {
    if (base.empty()) return base;
    std::string prefix = "";
    if (opt_nick_color_mode >= 1 && opt_nick_color_mode < 11) {
        prefix += nick_color_prefixes[opt_nick_color_mode];
    }
    if (opt_nick_bold) prefix += "[b]";
    if (opt_nick_underline) prefix += "[u]";
    if (opt_nick_italic) prefix += "[i]";
    if (opt_nick_strike) prefix += "[s]";

    if (prefix.empty()) return base;
    if (base.find(prefix) == 0) return base;
    return prefix + base;
}

namespace menu {
    inline const char* all_cars_names_static[38] = {
        "[0] VAZ_2106",
        "[1] LADA_Priora",
        "[2] GAZ_21",
        "[3] Moskvich",
        "[4] VAZ_2114",
        "[5] Niva",
        "[6] LADA_Vesta",
        "[7] VAZ_2107",
        "[8] GAZ_24",
        "[9] VAZ_2104",
        "[10] VAZ_21099",
        "[11] VAZ_2101",
        "[12] VAZ_1111",
        "[13] VAZ_2110",
        "[14] VAZ_2112",
        "[15] Marussia",
        "[16] GAZ_3102",
        "[17] VAZ_2108",
        "[18] VAZ_2109",
        "[19] TAZ",
        "[20] ZAZ_968",
        "[21] UAZ_452",
        "[22] LADA_Granta",
        "[23] Gazelle",
        "[24] Himera",
        "[25] IZH_2715",
        "[26] UAZ_Hunter",
        "[27] Aurus_Senat",
        "[28] Aurus_Komendant",
        "[29] Spikes",
        "[30] Coin",
        "[31] Ball",
        "[32] Crown",
        "[33] Trailer",
        "[34] Belaz",
        "[35] Block",
        "[36] CarBox",
        "[37] Фургон"
    };
}
using menu::all_cars_names_static;

inline std::string get_current_pkg_name() {
    static std::string cached_pkg = "";
    if (!cached_pkg.empty()) return cached_pkg;
    FILE* f = fopen("/proc/self/cmdline", "r");
    if (f) {
        char buf[256] = {0};
        if (fgets(buf, sizeof(buf), f)) {
            cached_pkg = buf;
        }
        fclose(f);
    }
    if (cached_pkg.empty()) cached_pkg = "com.twoheadedshark.rronline";
    return cached_pkg;
}

namespace auth_guard {
    inline int getVersionMode();
    inline void setFreeMode();
    inline int getDaysLeft();
    inline bool isLifetimePlan();
    inline bool hasProKey();
    inline std::string getProKeyCopy();
    inline std::string getProKeyMasked();
    inline void setProKeyInput(const char* rawKey, size_t len);
    inline void secureZeroStr(std::string& s) noexcept;
}

struct GarageProPlusBadgeState {
    std::atomic<bool> visible{false};
    std::atomic<bool> hasScreen{false};
    std::atomic<float> sx{0.0f};
    std::atomic<float> sy{0.0f};
    std::atomic<long long> lastMs{0};
};
inline GarageProPlusBadgeState g_garage_proplus_badge;
inline std::atomic<long long> g_room_proplus_banner_ms{0};
inline std::atomic<long long> g_proplus_kicked_until_ms{0};
inline std::mutex g_proplus_kicked_mtx;
inline std::string g_proplus_kicked_by_nick = "";

struct RoomLiveInfo {
    bool inRoom = false;
    bool connected = false;
    int pingMs = -1;
    bool isMasterClient = false;
    std::string name = "";
    bool isVisible = false;
    bool isOpen = false;
    std::string password = "";
    int playerCount = 0;
    int maxPlayers = 0;
};
inline std::mutex g_roomInfoMutex;
inline RoomLiveInfo g_roomInfo;

inline bool  opt_room_custom_max_on_create = false;
inline float opt_room_custom_max_players   = 20.0f;
inline bool  btn_room_apply_max_players    = false;

inline std::atomic<int> g_room_cmd_set_visible{-1};
inline std::atomic<int> g_room_cmd_set_open{-1};
inline std::atomic<int> g_room_cmd_set_max_players{0};
inline std::atomic<bool> g_room_tab_open{false};

inline bool opt_watermark_ping = false;
inline float opt_watermark_alpha = 100.0f;
inline std::atomic<bool> g_wm_ping_connected{false};
inline std::atomic<int> g_wm_ping_ms{-1};

inline ImU32 getPingColor(bool connected, int pingMs) {
    if (!connected || pingMs < 0) return IM_COL32(160, 165, 175, 255);
    if (pingMs <= 80)  return IM_COL32(85, 235, 130, 255);
    if (pingMs <= 160) return IM_COL32(255, 210, 65, 255);
    return IM_COL32(255, 95, 95, 255);
}
inline SyncString g_pro_status_msg{ OBF_STR("Ожидание ввода ключа...") };
inline bool g_show_version_dialog = false;
inline bool g_show_key_dialog = false;
inline bool g_show_token_dialog = false;
inline std::string opt_custom_login_token = "";
inline std::string opt_custom_login_playfab_id = "";
inline bool opt_has_custom_login_token = false;
inline SyncString g_token_login_status{ "Ожидание ввода токена..." };

struct TokenSlot {
    std::string name = "";
    std::string token = "";
    std::string playfabId = "";
};

inline TokenSlot g_token_slots[3] = {
    { "Слот 1", "", "" },
    { "Слот 2", "", "" },
    { "Слот 3", "", "" }
};
inline int g_active_token_slot = -1;

inline bool opt_spoof_playfab_id = false;
inline std::string opt_spoofed_playfab_id = "";

inline bool opt_ds4_enabled = false;
inline bool opt_ds4_hud = false;
inline float opt_ds4_deadzone = 0.12f;
inline int opt_ds4_bt_profile = 0;

struct DS4State {
    bool connected = false;
    std::string deviceName = "Не подключен";
    float lx = 0.0f, ly = 0.0f;
    float rx = 0.0f, ry = 0.0f;
    float l2 = 0.0f, r2 = 0.0f;
    float hatX = 0.0f, hatY = 0.0f;
    bool btnCross = false;
    bool btnSquare = false;
    bool btnCircle = false;
    bool btnTriangle = false;
    bool btnL1 = false;
    bool btnR1 = false;
    bool btnL2 = false;
    bool btnR2 = false;
    bool btnShare = false;
    bool btnOptions = false;
    bool btnL3 = false;
    bool btnR3 = false;
    bool btnPS = false;
    bool btnTouchpad = false;
    bool dpadUp = false;
    bool dpadDown = false;
    bool dpadLeft = false;
    bool dpadRight = false;
};
inline DS4State g_ds4;

inline bool   opt_esp_enabled = false;
inline bool   opt_esp_lines = false;
inline bool   opt_esp_rainbow = false;
inline bool   opt_esp_show_local = false;
inline float  opt_esp_scale = 1.0f;
inline float  opt_esp_max_dist = 650.0f;
inline ImVec4 opt_esp_color = ImVec4(0.10f, 0.90f, 1.00f, 1.0f);

inline bool   opt_ultra_graphics = false;

inline bool   opt_rro_winter_garages = false;
inline bool   opt_rro_wgr_deco = true;
inline bool   opt_rro_wgr_snow_ice = true;
inline bool   opt_rro_wgr_textures = true;
inline bool   opt_rro_wgr_twinkle = true;
inline std::string g_rro_wgr_status = "Ожидание Гаражей";

inline bool   opt_rro_old_garages = false;
inline bool   opt_rro_ogr_deco = true;
inline bool   opt_rro_ogr_textures = true;
inline bool   opt_rro_ogr_colliders = true;
inline std::string g_rro_ogr_status = "Ожидание Гаражей";

inline float  opt_podval_panel = 88.0f;
inline float  opt_podval_backdrop = 0.0f;
inline int    opt_podval_accent_mode = 0;
inline bool   opt_ui_sounds = true;
inline float  opt_ui_sound_vol = 40.0f;
inline bool   g_podval_reset_pos_req = false;

inline std::string nickToHex(const std::string& input) {
    static const char hex_chars[] = "0123456789ABCDEF";
    std::string output;
    output.reserve(input.length() * 2);
    for (unsigned char c : input) {
        output.push_back(hex_chars[c >> 4]);
        output.push_back(hex_chars[c & 15]);
    }
    return output;
}

inline std::string hexToNick(const std::string& input) {
    std::string output;
    if (input.length() % 2 != 0) return output;
    output.reserve(input.length() / 2);
    auto hexVal = [](char c) -> int {
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'a' && c <= 'f') return c - 'a' + 10;
        if (c >= 'A' && c <= 'F') return c - 'A' + 10;
        return -1;
    };
    for (size_t i = 0; i < input.length(); i += 2) {
        int h = hexVal(input[i]);
        int l = hexVal(input[i + 1]);
        if (h < 0 || l < 0) return "";
        output.push_back((char)((h << 4) | l));
    }
    return output;
}

inline void saveConfig() {
    std::string filesDir = std::string(RRO_GetDocumentsDir());
    mkdir(filesDir.c_str(), 0755);

    std::vector<std::string> paths = {
        filesDir + OBF_STR("/mod_config.ini")
    };
    for (const auto& path : paths) {
        FILE* f = fopen(path.c_str(), "w");
        if (f) {
            fprintf(f, OBF_STR("theme=%d\n"), g_theme_idx);
            {
                std::string tmpProKey = auth_guard::getProKeyCopy();
                fprintf(f, OBF_STR("pro_key=%s\n"), tmpProKey.c_str());
                auth_guard::secureZeroStr(tmpProKey);
            }
            fprintf(f, OBF_STR("spoof_pf_enabled=%d\n"), opt_spoof_playfab_id ? 1 : 0);
            if (!opt_spoofed_playfab_id.empty()) {
                fprintf(f, OBF_STR("spoof_pf_id=%s\n"), opt_spoofed_playfab_id.c_str());
            }
            fprintf(f, OBF_STR("anti_ban=%d\n"), opt_anti_ban ? 1 : 0);
            fprintf(f, OBF_STR("anti_kick=%d\n"), opt_anti_kick ? 1 : 0);
            fprintf(f, "anti_coin_v2=%d\n", opt_coin_anti_tp ? 1 : 0);
            fprintf(f, "coin_repel_others=%d\n", opt_coin_repel_others ? 1 : 0);
            fprintf(f, "unlock_pump_combine=%d\n", opt_unlock_pump_combine ? 1 : 0);
            fprintf(f, "unlock_pump_level=%d\n", opt_unlock_pump_level);
            fprintf(f, "unlock_pump_engine=%d\n", opt_unlock_pump_engine);
            fprintf(f, "unlock_pump_brake=%d\n", opt_unlock_pump_brake);
            fprintf(f, "unlock_pump_handle=%d\n", opt_unlock_pump_handle);
            fprintf(f, "neon_custom=%d\n", opt_neon_custom ? 1 : 0);
            fprintf(f, "neon_rainbow=%d\n", opt_neon_rainbow ? 1 : 0);
            fprintf(f, "neon_speed=%.2f\n", opt_neon_speed);
            fprintf(f, "neon_col=%.3f,%.3f,%.3f\n", opt_neon_color.x, opt_neon_color.y, opt_neon_color.z);
            fprintf(f, "bypass_room_pass=%d\n", opt_bypass_room_password ? 1 : 0);
            fprintf(f, "free_market_skins=%d\n", opt_free_market_skins ? 1 : 0);
            fprintf(f, "ds4_enabled=%d\n", opt_ds4_enabled ? 1 : 0);
            fprintf(f, "ds4_hud=%d\n", opt_ds4_hud ? 1 : 0);
            fprintf(f, "ds4_deadzone=%.2f\n", opt_ds4_deadzone);
            fprintf(f, "ds4_bt_profile=%d\n", opt_ds4_bt_profile);
            fprintf(f, "hud_binds=%d\n", opt_hud_binds ? 1 : 0);
            fprintf(f, "wm_ping=%d\n", opt_watermark_ping ? 1 : 0);
            fprintf(f, "wm_alpha=%.0f\n", opt_watermark_alpha);
            fprintf(f, "hud_binds_x=%.1f\n", opt_hud_binds_x);
            fprintf(f, "hud_binds_y=%.1f\n", opt_hud_binds_y);
            fprintf(f, "hud_binds_col=%d\n", opt_hud_binds_collapsed ? 1 : 0);
            fprintf(f, "b_rocket=%d\n", opt_bind_rocket ? 1 : 0);
            fprintf(f, "b_speedhack=%d\n", opt_bind_speedhack ? 1 : 0);
            fprintf(f, "b_noclip=%d\n", opt_bind_noclip ? 1 : 0);
            fprintf(f, "b_fling=%d\n", opt_bind_fling ? 1 : 0);
            fprintf(f, "b_block=%d\n", opt_bind_block ? 1 : 0);
            fprintf(f, "b_tp1=%d\n", opt_bind_tp1 ? 1 : 0);
            fprintf(f, "b_fpv=%d\n", opt_bind_fpv ? 1 : 0);
            fprintf(f, "b_fly=%d\n", opt_bind_god_flight ? 1 : 0);
            fprintf(f, "fpv_view=%d\n", opt_fpv_view ? 1 : 0);
            fprintf(f, "fpv_fov=%.1f\n", opt_fpv_fov);
            fprintf(f, "fpv_y=%.3f\n", opt_fpv_offset_y);
            fprintf(f, "fpv_z=%.3f\n", opt_fpv_offset_z);
            fprintf(f, "fpv_x=%.3f\n", opt_fpv_offset_x);
            fprintf(f, "fpv_dlook=%d\n", opt_fpv_drift_look ? 1 : 0);
            fprintf(f, "spoof_nick=%d\n", opt_spoof_nickname ? 1 : 0);
            if (!opt_custom_nickname.empty()) {
                fprintf(f, "custom_nick_hex=%s\n", nickToHex(opt_custom_nickname).c_str());
            }
            fprintf(f, "nick_bold=%d\n", opt_nick_bold ? 1 : 0);
            fprintf(f, "nick_underline=%d\n", opt_nick_underline ? 1 : 0);
            fprintf(f, "nick_italic=%d\n", opt_nick_italic ? 1 : 0);
            fprintf(f, "nick_strike=%d\n", opt_nick_strike ? 1 : 0);
            fprintf(f, "nick_color_mode=%d\n", opt_nick_color_mode);
            fprintf(f, "merc_vis=%d\n", opt_merc_visual ? 1 : 0);
            fprintf(f, "merc_ob=%d\n", opt_merc_only_baklajan ? 1 : 0);
            fprintf(f, "merc_wh=%d\n", opt_merc_wheels ? 1 : 0);
            fprintf(f, "merc_pm=%d\n", opt_merc_paint_mode);
            fprintf(f, "merc_ry=%.3f\n", opt_merc_ride_y);
            fprintf(f, "merc_sc=%.3f\n", opt_merc_scale);
            fprintf(f, "merc_ws=%.3f\n", opt_merc_wheel_scale);
            fprintf(f, "merc_wo=%.3f\n", opt_merc_wheel_offset);
            fprintf(f, "jeep_vis=%d\n", opt_jeep_visual ? 1 : 0);
            fprintf(f, "jeep_oka=%d\n", opt_jeep_only_oka ? 1 : 0);
            fprintf(f, "jeep_wh=%d\n", opt_jeep_wheels ? 1 : 0);
            fprintf(f, "jeep_pm=%d\n", opt_jeep_paint_mode);
            fprintf(f, "jeep_ry=%.3f\n", opt_jeep_ride_y);
            fprintf(f, "jeep_sc=%.3f\n", opt_jeep_scale);
            fprintf(f, "jeep_ws=%.3f\n", opt_jeep_wheel_scale);
            fprintf(f, "jeep_wo=%.3f\n", opt_jeep_wheel_offset);
            fprintf(f, "c37_vis=%d\n", opt_c37_visual ? 1 : 0);
            fprintf(f, "c37_ob=%d\n", opt_c37_only_bizon ? 1 : 0);
            fprintf(f, "c37_wh=%d\n", opt_c37_wheels ? 1 : 0);
            fprintf(f, "c37_ry=%.3f\n", opt_c37_ride_y);
            fprintf(f, "c37_sc=%.3f\n", opt_c37_scale);
            fprintf(f, "c37_ws=%.3f\n", opt_c37_wheel_scale);
            fprintf(f, "c37_wo=%.3f\n", opt_c37_wheel_offset);
            fprintf(f, "cls_vis=%d\n", opt_cls_visual ? 1 : 0);
            fprintf(f, "cls_op=%d\n", opt_cls_only_priora ? 1 : 0);
            fprintf(f, "cls_wh=%d\n", opt_cls_wheels ? 1 : 0);
            fprintf(f, "cls_pm=%d\n", opt_cls_paint_mode);
            fprintf(f, "cls_ry=%.3f\n", opt_cls_ride_y);
            fprintf(f, "cls_sc=%.3f\n", opt_cls_scale);
            fprintf(f, "cls_ws=%.3f\n", opt_cls_wheel_scale);
            fprintf(f, "cls_wo=%.3f\n", opt_cls_wheel_offset);
            fprintf(f, "s65_vis=%d\n", opt_s65_visual ? 1 : 0);
            fprintf(f, "s65_ov=%d\n", opt_s65_only_vesta ? 1 : 0);
            fprintf(f, "s65_wh=%d\n", opt_s65_wheels ? 1 : 0);
            fprintf(f, "s65_pm=%d\n", opt_s65_paint_mode);
            fprintf(f, "s65_ry=%.3f\n", opt_s65_ride_y);
            fprintf(f, "s65_sc=%.3f\n", opt_s65_scale);
            fprintf(f, "s65_ws=%.3f\n", opt_s65_wheel_scale);
            fprintf(f, "s65_wo=%.3f\n", opt_s65_wheel_offset);
            fprintf(f, "camry_vis=%d\n", opt_camry_visual ? 1 : 0);
            fprintf(f, "camry_og=%d\n", opt_camry_only_granta ? 1 : 0);
            fprintf(f, "camry_wh=%d\n", opt_camry_wheels ? 1 : 0);
            fprintf(f, "camry_pm=%d\n", opt_camry_paint_mode);
            fprintf(f, "camry_ry=%.3f\n", opt_camry_ride_y);
            fprintf(f, "camry_sc=%.3f\n", opt_camry_scale);
            fprintf(f, "camry_ws=%.3f\n", opt_camry_wheel_scale);
            fprintf(f, "camry_wo=%.3f\n", opt_camry_wheel_offset);
            fprintf(f, "e34_vis=%d\n", opt_e34_visual ? 1 : 0);
            fprintf(f, "e34_o99=%d\n", opt_e34_only_21099 ? 1 : 0);
            fprintf(f, "e34_wh=%d\n", opt_e34_wheels ? 1 : 0);
            fprintf(f, "e34_pm=%d\n", opt_e34_paint_mode);
            fprintf(f, "e34_ry=%.3f\n", opt_e34_ride_y);
            fprintf(f, "e34_sc=%.3f\n", opt_e34_scale);
            fprintf(f, "e34_ws=%.3f\n", opt_e34_wheel_scale);
            fprintf(f, "e34_wo=%.3f\n", opt_e34_wheel_offset);
            fprintf(f, "gt3_vis=%d\n", opt_gt3_visual ? 1 : 0);
            fprintf(f, "gt3_oma=%d\n", opt_gt3_only_marussia ? 1 : 0);
            fprintf(f, "gt3_wh=%d\n", opt_gt3_wheels ? 1 : 0);
            fprintf(f, "gt3_pm=%d\n", opt_gt3_paint_mode);
            fprintf(f, "gt3_ry=%.3f\n", opt_gt3_ride_y);
            fprintf(f, "gt3_sc=%.3f\n", opt_gt3_scale);
            fprintf(f, "gt3_ws=%.3f\n", opt_gt3_wheel_scale);
            fprintf(f, "gt3_wo=%.3f\n", opt_gt3_wheel_offset);
            fprintf(f, "m5_vis=%d\n", opt_m5_visual ? 1 : 0);
            fprintf(f, "m5_o3102=%d\n", opt_m5_only_gaz3102 ? 1 : 0);
            fprintf(f, "m5_wh=%d\n", opt_m5_wheels ? 1 : 0);
            fprintf(f, "m5_pm=%d\n", opt_m5_paint_mode);
            fprintf(f, "m5_ry=%.3f\n", opt_m5_ride_y);
            fprintf(f, "m5_sc=%.3f\n", opt_m5_scale);
            fprintf(f, "m5_ws=%.3f\n", opt_m5_wheel_scale);
            fprintf(f, "m5_wo=%.3f\n", opt_m5_wheel_offset);
            fprintf(f, "m3_vis=%d\n", opt_m3_visual ? 1 : 0);
            fprintf(f, "m3_o2110=%d\n", opt_m3_only_2110 ? 1 : 0);
            fprintf(f, "m3_phys=%d\n", opt_m3_physics ? 1 : 0);
            fprintf(f, "m3_wh=%d\n", opt_m3_wheels ? 1 : 0);
            fprintf(f, "m3_pm=%d\n", opt_m3_paint_mode);
            fprintf(f, "m3_ry=%.3f\n", opt_m3_ride_y);
            fprintf(f, "m3_sc=%.3f\n", opt_m3_scale);
            fprintf(f, "m3_ws=%.3f\n", opt_m3_wheel_scale);
            fprintf(f, "m3_wo=%.3f\n", opt_m3_wheel_offset);
            fprintf(f, "rossa_vis=%d\n", opt_rossa_visual ? 1 : 0);
            fprintf(f, "rossa_oma=%d\n", opt_rossa_only_marussia ? 1 : 0);
            fprintf(f, "rossa_wh=%d\n", opt_rossa_wheels ? 1 : 0);
            fprintf(f, "rossa_pm=%d\n", opt_rossa_paint_mode);
            fprintf(f, "rossa_ry=%.3f\n", opt_rossa_ride_y);
            fprintf(f, "rossa_sc=%.3f\n", opt_rossa_scale);
            fprintf(f, "rossa_ws=%.3f\n", opt_rossa_wheel_scale);
            fprintf(f, "rossa_wo=%.3f\n", opt_rossa_wheel_offset);
            fprintf(f, "m8_vis=%d\n", opt_m8_visual ? 1 : 0);
            fprintf(f, "m8_opr=%d\n", opt_m8_only_priora ? 1 : 0);
            fprintf(f, "m8_wh=%d\n", opt_m8_wheels ? 1 : 0);
            fprintf(f, "m8_pm=%d\n", opt_m8_paint_mode);
            fprintf(f, "m8_ry=%.3f\n", opt_m8_ride_y);
            fprintf(f, "m8_sc=%.3f\n", opt_m8_scale);
            fprintf(f, "m8_ws=%.3f\n", opt_m8_wheel_scale);
            fprintf(f, "m8_wo=%.3f\n", opt_m8_wheel_offset);
            fprintf(f, "sup_vis=%d\n", opt_supra_visual ? 1 : 0);
            fprintf(f, "sup_ohim=%d\n", opt_supra_only_himera ? 1 : 0);
            fprintf(f, "sup_wh=%d\n", opt_supra_wheels ? 1 : 0);
            fprintf(f, "sup_ry=%.3f\n", opt_supra_ride_y);
            fprintf(f, "sup_sc=%.3f\n", opt_supra_scale);
            fprintf(f, "sup_ws=%.3f\n", opt_supra_wheel_scale);
            fprintf(f, "sup_wo=%.3f\n", opt_supra_wheel_offset);
            fprintf(f, "r33_vis=%d\n", opt_r33_visual ? 1 : 0);
            fprintf(f, "r33_og24=%d\n", opt_r33_only_gaz24 ? 1 : 0);
            fprintf(f, "r33_wh=%d\n", opt_r33_wheels ? 1 : 0);
            fprintf(f, "r33_pm=%d\n", opt_r33_paint_mode);
            fprintf(f, "r33_ry=%.3f\n", opt_r33_ride_y);
            fprintf(f, "r33_sc=%.3f\n", opt_r33_scale);
            fprintf(f, "r33_ws=%.3f\n", opt_r33_wheel_scale);
            fprintf(f, "r33_wo=%.3f\n", opt_r33_wheel_offset);
            fprintf(f, "chg_vis=%d\n", opt_charger_visual ? 1 : 0);
            fprintf(f, "chg_og31=%d\n", opt_charger_only_gaz3102 ? 1 : 0);
            fprintf(f, "chg_wh=%d\n", opt_charger_wheels ? 1 : 0);
            fprintf(f, "chg_pm=%d\n", opt_charger_paint_mode);
            fprintf(f, "chg_ry=%.3f\n", opt_charger_ride_y);
            fprintf(f, "chg_sc=%.3f\n", opt_charger_scale);
            fprintf(f, "chg_ws=%.3f\n", opt_charger_wheel_scale);
            fprintf(f, "chg_wo=%.3f\n", opt_charger_wheel_offset);
            fprintf(f, "s1k_vis=%d\n", opt_s1000rr_visual ? 1 : 0);
            fprintf(f, "s1k_o06=%d\n", opt_s1000rr_only_2106 ? 1 : 0);
            fprintf(f, "s1k_phy=%d\n", opt_s1000rr_physics ? 1 : 0);
            fprintf(f, "s1k_cam=%d\n", opt_s1000rr_moto_cam ? 1 : 0);
            fprintf(f, "s1k_snd=%d\n", opt_s1000rr_sound ? 1 : 0);
            fprintf(f, "s1k_vol=%.3f\n", opt_s1000rr_sound_vol);
            fprintf(f, "s1k_ry=%.3f\n", opt_s1000rr_ride_y);
            fprintf(f, "s1k_sc=%.3f\n", opt_s1000rr_scale);
            fprintf(f, "p50_vis=%d\n", opt_peelp50_visual ? 1 : 0);
            fprintf(f, "p50_ook=%d\n", opt_peelp50_only_oka ? 1 : 0);
            fprintf(f, "p50_pm=%d\n", opt_peelp50_paint_mode);
            fprintf(f, "p50_ry=%.3f\n", opt_peelp50_ride_y);
            fprintf(f, "p50_sc=%.3f\n", opt_peelp50_scale);
            fprintf(f, "v15_vis=%d\n", opt_vaz2115_visual ? 1 : 0);
            fprintf(f, "v15_o14=%d\n", opt_vaz2115_only_2114 ? 1 : 0);
            fprintf(f, "v15_sk=%d\n", opt_vaz2115_skin_mode);
            fprintf(f, "v15_pm=%d\n", opt_vaz2115_paint_mode);
            fprintf(f, "v15_wh=%d\n", opt_vaz2115_wheels ? 1 : 0);
            fprintf(f, "v15_ry=%.3f\n", opt_vaz2115_ride_y);
            fprintf(f, "v15_sc=%.3f\n", opt_vaz2115_scale);
            fprintf(f, "v15_ws=%.3f\n", opt_vaz2115_wheel_scale);
            fprintf(f, "v15_wo=%.3f\n", opt_vaz2115_wheel_offset);
            fprintf(f, "c219_vis=%d\n", opt_c219_visual ? 1 : 0);
            fprintf(f, "c219_opr=%d\n", opt_c219_only_priora ? 1 : 0);
            fprintf(f, "c219_pm=%d\n", opt_c219_paint_mode);
            fprintf(f, "c219_wh=%d\n", opt_c219_wheels ? 1 : 0);
            fprintf(f, "c219_ry=%.3f\n", opt_c219_ride_y);
            fprintf(f, "c219_sc=%.3f\n", opt_c219_scale);
            fprintf(f, "c219_ws=%.3f\n", opt_c219_wheel_scale);
            fprintf(f, "c219_wo=%.3f\n", opt_c219_wheel_offset);
            fprintf(f, "prt_vis=%d\n", opt_parta_visual ? 1 : 0);
            fprintf(f, "prt_o06=%d\n", opt_parta_only_2106 ? 1 : 0);
            fprintf(f, "prt_wh=%d\n", opt_parta_wheels ? 1 : 0);
            fprintf(f, "prt_ry=%.3f\n", opt_parta_ride_y);
            fprintf(f, "prt_sc=%.3f\n", opt_parta_scale);
            fprintf(f, "prt_ws=%.3f\n", opt_parta_wheel_scale);
            fprintf(f, "prt_wo=%.3f\n", opt_parta_wheel_offset);
            fprintf(f, "kln_vis=%d\n", opt_kalina_visual ? 1 : 0);
            fprintf(f, "kln_ook=%d\n", opt_kalina_only_oka ? 1 : 0);
            fprintf(f, "kln_pm=%d\n", opt_kalina_paint_mode);
            fprintf(f, "kln_wh=%d\n", opt_kalina_wheels ? 1 : 0);
            fprintf(f, "kln_ry=%.3f\n", opt_kalina_ride_y);
            fprintf(f, "kln_sc=%.3f\n", opt_kalina_scale);
            fprintf(f, "kln_ws=%.3f\n", opt_kalina_wheel_scale);
            fprintf(f, "kln_wo=%.3f\n", opt_kalina_wheel_offset);
            fprintf(f, "x7_vis=%d\n", opt_x7_visual ? 1 : 0);
            fprintf(f, "x7_ook=%d\n", opt_x7_only_oka ? 1 : 0);
            fprintf(f, "x7_pm=%d\n", opt_x7_paint_mode);
            fprintf(f, "x7_wh=%d\n", opt_x7_wheels ? 1 : 0);
            fprintf(f, "x7_ry=%.3f\n", opt_x7_ride_y);
            fprintf(f, "x7_sc=%.3f\n", opt_x7_scale);
            fprintf(f, "x7_ws=%.3f\n", opt_x7_wheel_scale);
            fprintf(f, "x7_wo=%.3f\n", opt_x7_wheel_offset);
            fprintf(f, "gls_vis=%d\n", opt_gls600_visual ? 1 : 0);
            fprintf(f, "gls_oaur=%d\n", opt_gls600_only_aurus ? 1 : 0);
            fprintf(f, "gls_pm=%d\n", opt_gls600_paint_mode);
            fprintf(f, "gls_bnc=%d\n", opt_gls600_bounce ? 1 : 0);
            fprintf(f, "gls_bamp=%.3f\n", opt_gls600_bounce_amp);
            fprintf(f, "gls_bspd=%.3f\n", opt_gls600_bounce_speed);
            fprintf(f, "gls_wh=%d\n", opt_gls600_wheels ? 1 : 0);
            fprintf(f, "gls_ry=%.3f\n", opt_gls600_ride_y);
            fprintf(f, "gls_sc=%.3f\n", opt_gls600_scale);
            fprintf(f, "gls_ws=%.3f\n", opt_gls600_wheel_scale);
            fprintf(f, "gls_wo=%.3f\n", opt_gls600_wheel_offset);
            fprintf(f, "gfl_vis=%d\n", opt_granta_fl_visual ? 1 : 0);
            fprintf(f, "gfl_ogr=%d\n", opt_granta_fl_only_granta ? 1 : 0);
            fprintf(f, "gfl_pm=%d\n", opt_granta_fl_paint_mode);
            fprintf(f, "gfl_wh=%d\n", opt_granta_fl_wheels ? 1 : 0);
            fprintf(f, "gfl_ry=%.3f\n", opt_granta_fl_ride_y);
            fprintf(f, "gfl_sc=%.3f\n", opt_granta_fl_scale);
            fprintf(f, "gfl_ws=%.3f\n", opt_granta_fl_wheel_scale);
            fprintf(f, "gfl_wo=%.3f\n", opt_granta_fl_wheel_offset);
            fprintf(f, "r35le_vis=%d\n", opt_r35_le_visual ? 1 : 0);
            fprintf(f, "r35le_ohim=%d\n", opt_r35_le_only_himera ? 1 : 0);
            fprintf(f, "r35le_pm=%d\n", opt_r35_le_paint_mode);
            fprintf(f, "r35le_wh=%d\n", opt_r35_le_wheels ? 1 : 0);
            fprintf(f, "r35le_ry=%.3f\n", opt_r35_le_ride_y);
            fprintf(f, "r35le_sc=%.3f\n", opt_r35_le_scale);
            fprintf(f, "r35le_ws=%.3f\n", opt_r35_le_wheel_scale);
            fprintf(f, "r35le_wo=%.3f\n", opt_r35_le_wheel_offset);
            fprintf(f, "m2_vis=%d\n", opt_m2_visual ? 1 : 0);
            fprintf(f, "m2_o14=%d\n", opt_m2_only_2114 ? 1 : 0);
            fprintf(f, "m2_pm=%d\n", opt_m2_paint_mode);
            fprintf(f, "m2_wh=%d\n", opt_m2_wheels ? 1 : 0);
            fprintf(f, "m2_ry=%.3f\n", opt_m2_ride_y);
            fprintf(f, "m2_sc=%.3f\n", opt_m2_scale);
            fprintf(f, "m2_ws=%.3f\n", opt_m2_wheel_scale);
            fprintf(f, "m2_wo=%.3f\n", opt_m2_wheel_offset);
            fprintf(f, "gtr_vis=%d\n", opt_gtr_visual ? 1 : 0);
            fprintf(f, "gtr_ohim=%d\n", opt_gtr_only_himera ? 1 : 0);
            fprintf(f, "gtr_wh=%d\n", opt_gtr_wheels ? 1 : 0);
            fprintf(f, "gtr_pm=%d\n", opt_gtr_paint_mode);
            fprintf(f, "gtr_ry=%.3f\n", opt_gtr_ride_y);
            fprintf(f, "gtr_sc=%.3f\n", opt_gtr_scale);
            fprintf(f, "gtr_ws=%.3f\n", opt_gtr_wheel_scale);
            fprintf(f, "gtr_wo=%.3f\n", opt_gtr_wheel_offset);
            fprintf(f, "cheb_vis=%d\n", opt_cheb_visual ? 1 : 0);
            fprintf(f, "cheb_o2106=%d\n", opt_cheb_only_2106_skin ? 1 : 0);
            fprintf(f, "cheb_wh=%d\n", opt_cheb_wheels ? 1 : 0);
            fprintf(f, "cheb_ry=%.3f\n", opt_cheb_ride_y);
            fprintf(f, "cheb_sc=%.3f\n", opt_cheb_scale);
            fprintf(f, "cheb_ws=%.3f\n", opt_cheb_wheel_scale);
            fprintf(f, "cheb_wo=%.3f\n", opt_cheb_wheel_offset);
            fprintf(f, "azm_vis=%d\n", opt_azimut_visual ? 1 : 0);
            fprintf(f, "azm_ovesta=%d\n", opt_azimut_only_vesta ? 1 : 0);
            fprintf(f, "azm_wh=%d\n", opt_azimut_wheels ? 1 : 0);
            fprintf(f, "azm_pm=%d\n", opt_azimut_paint_mode);
            fprintf(f, "azm_broof=%d\n", opt_azimut_black_roof ? 1 : 0);
            fprintf(f, "azm_ry=%.3f\n", opt_azimut_ride_y);
            fprintf(f, "azm_sc=%.3f\n", opt_azimut_scale);
            fprintf(f, "azm_ws=%.3f\n", opt_azimut_wheel_scale);
            fprintf(f, "azm_wo=%.3f\n", opt_azimut_wheel_offset);
            fprintf(f, "mcb_vis=%d\n", opt_mcboat_visual ? 1 : 0);
            fprintf(f, "mcb_only_niva=%d\n", opt_mcboat_only_niva ? 1 : 0);
            fprintf(f, "mcb_wh=%d\n", opt_mcboat_wheels ? 1 : 0);
            fprintf(f, "mcb_pm=%d\n", opt_mcboat_paint_mode);
            fprintf(f, "mcb_ry=%.3f\n", opt_mcboat_ride_y);
            fprintf(f, "mcb_sc=%.3f\n", opt_mcboat_scale);
            fprintf(f, "mcb_ws=%.3f\n", opt_mcboat_wheel_scale);
            fprintf(f, "mcb_wo=%.3f\n", opt_mcboat_wheel_offset);
            fprintf(f, "t34_vis=%d\n", opt_t34_visual ? 1 : 0);
            fprintf(f, "t34_ry=%.3f\n", opt_t34_ride_y);
            fprintf(f, "t34_sc=%.3f\n", opt_t34_scale);
            fprintf(f, "coca_vis=%d\n", opt_coca_visual ? 1 : 0);
            fprintf(f, "coca_only_gaz=%d\n", opt_coca_only_gazelle ? 1 : 0);
            fprintf(f, "coca_wh=%d\n", opt_coca_wheels ? 1 : 0);
            fprintf(f, "coca_twk=%d\n", opt_coca_twinkle ? 1 : 0);
            fprintf(f, "coca_ry=%.3f\n", opt_coca_ride_y);
            fprintf(f, "coca_sc=%.3f\n", opt_coca_scale);
            fprintf(f, "coca_ws=%.3f\n", opt_coca_wheel_scale);
            fprintf(f, "coca_wo=%.3f\n", opt_coca_wheel_offset);
            fprintf(f, "custom_music_on=%d\n", opt_custom_music ? 1 : 0);
            fprintf(f, "custom_music_slot=%d\n", opt_custom_music_slot);
            fprintf(f, "custom_music_vol=%.3f\n", opt_custom_music_volume);
            if (!opt_custom_music_path.empty()) {
                fprintf(f, "custom_music_path=%s\n", opt_custom_music_path.c_str());
            }
            if (!opt_custom_music_name.empty()) {
                fprintf(f, "custom_music_name=%s\n", opt_custom_music_name.c_str());
            }
            fprintf(f, "drive_swap=%d\n", opt_drive_swap ? 1 : 0);
            fprintf(f, "drive_swap_type=%d\n", opt_drive_swap_type);
            fprintf(f, "mt_on=%d\n", opt_manual_gearbox ? 1 : 0);
            fprintf(f, "mt_style=%d\n", opt_manual_ui_style);
            fprintf(f, "mt_cmode=%d\n", opt_manual_clutch_mode);
            fprintf(f, "mt_imode=%d\n", opt_clutch_input_mode);
            fprintf(f, "mt_bite=%.3f\n", opt_clutch_bite_point);
            fprintf(f, "mt_sharp=%.3f\n", opt_clutch_sharpness);
            fprintf(f, "mt_rel=%.2f\n", opt_clutch_release_speed);
            fprintf(f, "mt_thr=%.3f\n", opt_clutch_shift_threshold);
            fprintf(f, "mt_scale=%.3f\n", opt_manual_ui_scale);
            fprintf(f, "mt_opac=%.3f\n", opt_manual_ui_opacity);
            fprintf(f, "mt_preset=%d\n", opt_manual_layout_preset);
            fprintf(f, "mt_gx=%.1f\n", opt_gearbox_x);
            fprintf(f, "mt_gy=%.1f\n", opt_gearbox_y);
            fprintf(f, "mt_cx=%.1f\n", opt_clutch_x);
            fprintf(f, "mt_cy=%.1f\n", opt_clutch_y);
            fprintf(f, "ball_hud=%d\n", opt_ball_hud_visible ? 1 : 0);
            fprintf(f, "ball_spd=%.1f\n", opt_ball_speed);
            fprintf(f, "ball_pip_sc=%.2f\n", opt_ball_pip_scale);
            fprintf(f, "ball_owner=%d\n", opt_ball_hold_owner ? 1 : 0);
            fprintf(f, "ball_bx=%.1f\n", opt_ball_btn_x);
            fprintf(f, "ball_by=%.1f\n", opt_ball_btn_y);
            fprintf(f, "ball_jx=%.1f\n", opt_ball_joy_x);
            fprintf(f, "ball_jy=%.1f\n", opt_ball_joy_y);
            fprintf(f, "ball_px=%.1f\n", opt_ball_pip_x);
            fprintf(f, "ball_py=%.1f\n", opt_ball_pip_y);
            fprintf(f, "esp_on=%d\n", opt_esp_enabled ? 1 : 0);
            fprintf(f, "esp_lines=%d\n", opt_esp_lines ? 1 : 0);
            fprintf(f, "esp_rgb=%d\n", opt_esp_rainbow ? 1 : 0);
            fprintf(f, "esp_loc=%d\n", opt_esp_show_local ? 1 : 0);
            fprintf(f, "esp_sc=%.2f\n", opt_esp_scale);
            fprintf(f, "esp_dist=%.1f\n", opt_esp_max_dist);
            fprintf(f, "esp_col=%.3f,%.3f,%.3f\n", opt_esp_color.x, opt_esp_color.y, opt_esp_color.z);
            fprintf(f, "ultra_gfx=%d\n", opt_ultra_graphics ? 1 : 0);
            fprintf(f, "wgr_on=%d\n", opt_rro_winter_garages ? 1 : 0);
            fprintf(f, "wgr_deco=%d\n", opt_rro_wgr_deco ? 1 : 0);
            fprintf(f, "wgr_tex=%d\n", opt_rro_wgr_textures ? 1 : 0);
            fprintf(f, "wgr_twk=%d\n", opt_rro_wgr_twinkle ? 1 : 0);
            fprintf(f, "wgr_snow_ice=%d\n", opt_rro_wgr_snow_ice ? 1 : 0);
            fprintf(f, "ogr_on=%d\n", opt_rro_old_garages ? 1 : 0);
            fprintf(f, "ogr_deco=%d\n", opt_rro_ogr_deco ? 1 : 0);
            fprintf(f, "ogr_tex=%d\n", opt_rro_ogr_textures ? 1 : 0);
            fprintf(f, "ogr_col=%d\n", opt_rro_ogr_colliders ? 1 : 0);
            fprintf(f, "podval_panel=%.1f\n", opt_podval_panel);
            fprintf(f, "podval_bg=%.1f\n", opt_podval_backdrop);
            fprintf(f, "podval_acc=%d\n", opt_podval_accent_mode);
            fprintf(f, "ui_snd=%d\n", opt_ui_sounds ? 1 : 0);
            fprintf(f, "ui_snd_vol=%.1f\n", opt_ui_sound_vol);
            for (int i = 0; i < 3; i++) {
                if (!g_token_slots[i].token.empty()) {
                    fprintf(f, "slot%d_tok=%s\n", i + 1, g_token_slots[i].token.c_str());
                    if (!g_token_slots[i].playfabId.empty()) {
                        fprintf(f, "slot%d_id=%s\n", i + 1, g_token_slots[i].playfabId.c_str());
                    }
                    if (!g_token_slots[i].name.empty()) {
                        fprintf(f, "slot%d_name=%s\n", i + 1, g_token_slots[i].name.c_str());
                    }
                }
            }
            fflush(f);
            fclose(f);
        }
    }
}

inline void loadConfig() {
    static bool loaded = false;
    if (loaded) return;
    loaded = true;

    std::string filesDir = std::string(RRO_GetDocumentsDir());
    std::vector<std::string> paths = {
        filesDir + OBF_STR("/mod_config.ini")
    };
    for (const auto& path : paths) {
        FILE* f = fopen(path.c_str(), "r");
        if (f) {
            char line[512];
            while (fgets(line, sizeof(line), f)) {
                int t = 0;
                float fl = 0.0f;
                char keybuf[128] = {0};
                char tokbuf[256] = {0};
                if (sscanf(line, OBF_STR("theme=%d"), &t) == 1) {
                    (void)t;
                    g_theme_idx = 8;
                } else if (sscanf(line, OBF_STR("pro_key=%127s"), keybuf) == 1) {
                    auth_guard::setProKeyInput(keybuf, strlen(keybuf));
                    ay::secure_wipe(keybuf, sizeof(keybuf));
                } else if (sscanf(line, OBF_STR("device_hwid=%63s"), keybuf) == 1) {

                } else if (sscanf(line, OBF_STR("spoof_pf_enabled=%d"), &t) == 1) {
                    opt_spoof_playfab_id = (t != 0);
                } else if (sscanf(line, OBF_STR("spoof_pf_id=%127s"), keybuf) == 1) {
                    opt_spoofed_playfab_id = keybuf;
                } else if (sscanf(line, "custom_login_token=%255s", tokbuf) == 1) {

                } else if (sscanf(line, "custom_login_pf_id=%127s", keybuf) == 1) {

                } else if (sscanf(line, OBF_STR("anti_ban=%d"), &t) == 1) {
                    opt_anti_ban = (t != 0);
                } else if (sscanf(line, OBF_STR("anti_kick=%d"), &t) == 1) {
                    opt_anti_kick = (t != 0);
                } else if (sscanf(line, "anti_coin_v2=%d", &t) == 1) {
                    opt_coin_anti_tp = (t != 0);
                } else if (sscanf(line, "coin_repel_others=%d", &t) == 1) {
                    opt_coin_repel_others = (t != 0);
                } else if (sscanf(line, "unlock_pump_combine=%d", &t) == 1) {
                    opt_unlock_pump_combine = (t != 0);
                } else if (sscanf(line, "unlock_pump_level=%d", &t) == 1) {
                    opt_unlock_pump_level = clampPumpLvl(t);
                } else if (sscanf(line, "unlock_pump_engine=%d", &t) == 1) {
                    opt_unlock_pump_engine = clampPumpLvl(t);
                } else if (sscanf(line, "unlock_pump_brake=%d", &t) == 1) {
                    opt_unlock_pump_brake = clampPumpLvl(t);
                } else if (sscanf(line, "unlock_pump_handle=%d", &t) == 1) {
                    opt_unlock_pump_handle = clampPumpLvl(t);
                } else if (sscanf(line, "neon_custom=%d", &t) == 1) {
                    opt_neon_custom = (t != 0);
                } else if (sscanf(line, "neon_rainbow=%d", &t) == 1) {
                    opt_neon_rainbow = (t != 0);
                } else if (sscanf(line, "neon_speed=%f", &fl) == 1) {
                    if (fl >= 0.2f && fl <= 5.0f) opt_neon_speed = fl;
                } else if (sscanf(line, "neon_col=%f,%f,%f", &opt_neon_color.x, &opt_neon_color.y, &opt_neon_color.z) == 3) {
                    opt_neon_color.w = 1.0f;
                } else if (sscanf(line, "bypass_room_pass=%d", &t) == 1) {
                    opt_bypass_room_password = (t != 0);
                } else if (sscanf(line, "free_market_skins=%d", &t) == 1) {
                    opt_free_market_skins = (t != 0);
                } else if (sscanf(line, "eternal_crown=%d", &t) == 1) {

                    opt_eternal_crown = false;
                } else if (sscanf(line, "anti_bomb=%d", &t) == 1) {

                    opt_anti_bomb = false;
                } else if (sscanf(line, "ds4_enabled=%d", &t) == 1) {
                    opt_ds4_enabled = (t != 0);
                } else if (sscanf(line, "ds4_hud=%d", &t) == 1) {
                    opt_ds4_hud = (t != 0);
                } else if (sscanf(line, "ds4_deadzone=%f", &fl) == 1) {
                    if (fl >= 0.02f && fl <= 0.5f) opt_ds4_deadzone = fl;
                } else if (sscanf(line, "ds4_bt_profile=%d", &t) == 1) {
                    if (t >= 0 && t <= 1) opt_ds4_bt_profile = t;
                } else if (sscanf(line, "hud_binds=%d", &t) == 1) {
                    opt_hud_binds = (t != 0);
                } else if (sscanf(line, "wm_ping=%d", &t) == 1) {
                    opt_watermark_ping = (t != 0);
                } else if (sscanf(line, "wm_alpha=%f", &fl) == 1) {
                    opt_watermark_alpha = (fl < 20.0f) ? 20.0f : ((fl > 100.0f) ? 100.0f : fl);
                } else if (sscanf(line, "hud_binds_x=%f", &fl) == 1) {
                    opt_hud_binds_x = fl;
                } else if (sscanf(line, "hud_binds_y=%f", &fl) == 1) {
                    opt_hud_binds_y = fl;
                } else if (sscanf(line, "hud_binds_col=%d", &t) == 1) {
                    opt_hud_binds_collapsed = (t != 0);
                } else if (sscanf(line, "b_rocket=%d", &t) == 1) {
                    opt_bind_rocket = (t != 0);
                } else if (sscanf(line, "b_speedhack=%d", &t) == 1) {
                    opt_bind_speedhack = (t != 0);
                } else if (sscanf(line, "b_noclip=%d", &t) == 1) {
                    opt_bind_noclip = (t != 0);
                } else if (sscanf(line, "b_fling=%d", &t) == 1) {
                    opt_bind_fling = (t != 0);
                } else if (sscanf(line, "b_block=%d", &t) == 1) {
                    opt_bind_block = (t != 0);
                } else if (sscanf(line, "b_tp1=%d", &t) == 1) {
                    opt_bind_tp1 = (t != 0);
                } else if (sscanf(line, "spoof_nick=%d", &t) == 1) {
                    opt_spoof_nickname = (t != 0);
                } else if (sscanf(line, "custom_nick_hex=%255s", tokbuf) == 1) {
                    std::string dec = hexToNick(tokbuf);
                    if (!dec.empty()) opt_custom_nickname = dec;
                } else if (sscanf(line, "nick_bold=%d", &t) == 1) {
                    opt_nick_bold = (t != 0);
                } else if (sscanf(line, "nick_underline=%d", &t) == 1) {
                    opt_nick_underline = (t != 0);
                } else if (sscanf(line, "nick_italic=%d", &t) == 1) {
                    opt_nick_italic = (t != 0);
                } else if (sscanf(line, "nick_strike=%d", &t) == 1) {
                    opt_nick_strike = (t != 0);
                } else if (sscanf(line, "nick_color_mode=%d", &t) == 1) {
                    opt_nick_color_mode = t;
                } else if (sscanf(line, "merc_vis=%d", &t) == 1) {
                    opt_merc_visual = (t != 0);
                } else if (sscanf(line, "merc_ob=%d", &t) == 1) {
                    opt_merc_only_baklajan = (t != 0);
                } else if (sscanf(line, "merc_wh=%d", &t) == 1) {
                    opt_merc_wheels = (t != 0);
                } else if (sscanf(line, "merc_pm=%d", &t) == 1) {
                    opt_merc_paint_mode = (t == 1) ? 1 : 0;
                } else if (sscanf(line, "merc_ry=%f", &fl) == 1) {
                    opt_merc_ride_y = fl;
                } else if (sscanf(line, "merc_sc=%f", &fl) == 1) {
                    opt_merc_scale = fl;
                } else if (sscanf(line, "merc_ws=%f", &fl) == 1) {
                    opt_merc_wheel_scale = fl;
                } else if (sscanf(line, "merc_wo=%f", &fl) == 1) {
                    opt_merc_wheel_offset = fl;
                } else if (sscanf(line, "jeep_vis=%d", &t) == 1) {
                    opt_jeep_visual = (t != 0);
                } else if (sscanf(line, "jeep_oka=%d", &t) == 1) {
                    opt_jeep_only_oka = (t != 0);
                } else if (sscanf(line, "jeep_wh=%d", &t) == 1) {
                    opt_jeep_wheels = (t != 0);
                } else if (sscanf(line, "jeep_pm=%d", &t) == 1) {
                    opt_jeep_paint_mode = (t == 1) ? 1 : 0;
                } else if (sscanf(line, "jeep_ry=%f", &fl) == 1) {
                    opt_jeep_ride_y = fl;
                } else if (sscanf(line, "jeep_sc=%f", &fl) == 1) {
                    opt_jeep_scale = fl;
                } else if (sscanf(line, "jeep_ws=%f", &fl) == 1) {
                    opt_jeep_wheel_scale = fl;
                } else if (sscanf(line, "jeep_wo=%f", &fl) == 1) {
                    opt_jeep_wheel_offset = fl;
                } else if (sscanf(line, "c37_vis=%d", &t) == 1) {
                    opt_c37_visual = (t != 0);
                } else if (sscanf(line, "c37_ob=%d", &t) == 1) {
                    opt_c37_only_bizon = (t != 0);
                } else if (sscanf(line, "c37_wh=%d", &t) == 1) {
                    opt_c37_wheels = (t != 0);
                } else if (sscanf(line, "c37_ry=%f", &fl) == 1) {
                    opt_c37_ride_y = fl;
                } else if (sscanf(line, "c37_sc=%f", &fl) == 1) {
                    opt_c37_scale = fl;
                } else if (sscanf(line, "c37_ws=%f", &fl) == 1) {
                    opt_c37_wheel_scale = fl;
                } else if (sscanf(line, "c37_wo=%f", &fl) == 1) {
                    opt_c37_wheel_offset = fl;
                } else if (sscanf(line, "cls_vis=%d", &t) == 1) {
                    opt_cls_visual = (t != 0);
                } else if (sscanf(line, "cls_op=%d", &t) == 1) {
                    opt_cls_only_priora = (t != 0);
                } else if (sscanf(line, "cls_wh=%d", &t) == 1) {
                    opt_cls_wheels = (t != 0);
                } else if (sscanf(line, "cls_pm=%d", &t) == 1) {
                    opt_cls_paint_mode = (t == 1) ? 1 : 0;
                } else if (sscanf(line, "cls_ry=%f", &fl) == 1) {
                    opt_cls_ride_y = fl;
                } else if (sscanf(line, "cls_sc=%f", &fl) == 1) {
                    opt_cls_scale = fl;
                } else if (sscanf(line, "cls_ws=%f", &fl) == 1) {
                    opt_cls_wheel_scale = fl;
                } else if (sscanf(line, "cls_wo=%f", &fl) == 1) {
                    opt_cls_wheel_offset = fl;
                } else if (sscanf(line, "s65_vis=%d", &t) == 1) {
                    opt_s65_visual = (t != 0);
                } else if (sscanf(line, "s65_ov=%d", &t) == 1) {
                    opt_s65_only_vesta = (t != 0);
                } else if (sscanf(line, "s65_wh=%d", &t) == 1) {
                    opt_s65_wheels = (t != 0);
                } else if (sscanf(line, "s65_pm=%d", &t) == 1) {
                    opt_s65_paint_mode = (t == 1) ? 1 : 0;
                } else if (sscanf(line, "s65_ry=%f", &fl) == 1) {
                    opt_s65_ride_y = fl;
                } else if (sscanf(line, "s65_sc=%f", &fl) == 1) {
                    opt_s65_scale = fl;
                } else if (sscanf(line, "s65_ws=%f", &fl) == 1) {
                    opt_s65_wheel_scale = fl;
                } else if (sscanf(line, "s65_wo=%f", &fl) == 1) {
                    opt_s65_wheel_offset = fl;
                } else if (sscanf(line, "camry_vis=%d", &t) == 1) {
                    opt_camry_visual = (t != 0);
                } else if (sscanf(line, "camry_og=%d", &t) == 1) {
                    opt_camry_only_granta = (t != 0);
                } else if (sscanf(line, "camry_wh=%d", &t) == 1) {
                    opt_camry_wheels = (t != 0);
                } else if (sscanf(line, "camry_pm=%d", &t) == 1) {
                    opt_camry_paint_mode = (t == 1) ? 1 : 0;
                } else if (sscanf(line, "camry_ry=%f", &fl) == 1) {
                    opt_camry_ride_y = fl;
                } else if (sscanf(line, "camry_sc=%f", &fl) == 1) {
                    opt_camry_scale = fl;
                } else if (sscanf(line, "camry_ws=%f", &fl) == 1) {
                    opt_camry_wheel_scale = fl;
                } else if (sscanf(line, "camry_wo=%f", &fl) == 1) {
                    opt_camry_wheel_offset = fl;
                } else if (sscanf(line, "e34_vis=%d", &t) == 1) {
                    opt_e34_visual = (t != 0);
                } else if (sscanf(line, "e34_o99=%d", &t) == 1) {
                    opt_e34_only_21099 = (t != 0);
                } else if (sscanf(line, "e34_wh=%d", &t) == 1) {
                    opt_e34_wheels = (t != 0);
                } else if (sscanf(line, "e34_pm=%d", &t) == 1) {
                    opt_e34_paint_mode = (t == 1) ? 1 : 0;
                } else if (sscanf(line, "e34_ry=%f", &fl) == 1) {
                    opt_e34_ride_y = fl;
                } else if (sscanf(line, "e34_sc=%f", &fl) == 1) {
                    opt_e34_scale = fl;
                } else if (sscanf(line, "e34_ws=%f", &fl) == 1) {
                    opt_e34_wheel_scale = fl;
                } else if (sscanf(line, "e34_wo=%f", &fl) == 1) {
                    opt_e34_wheel_offset = fl;
                } else if (sscanf(line, "gt3_vis=%d", &t) == 1) {
                    opt_gt3_visual = (t != 0);
                } else if (sscanf(line, "gt3_oma=%d", &t) == 1) {
                    opt_gt3_only_marussia = (t != 0);
                } else if (sscanf(line, "gt3_wh=%d", &t) == 1) {
                    opt_gt3_wheels = (t != 0);
                } else if (sscanf(line, "gt3_pm=%d", &t) == 1) {
                    opt_gt3_paint_mode = (t == 1) ? 1 : 0;
                } else if (sscanf(line, "gt3_ry=%f", &fl) == 1) {
                    opt_gt3_ride_y = fl;
                } else if (sscanf(line, "gt3_sc=%f", &fl) == 1) {
                    opt_gt3_scale = fl;
                } else if (sscanf(line, "gt3_ws=%f", &fl) == 1) {
                    opt_gt3_wheel_scale = fl;
                } else if (sscanf(line, "gt3_wo=%f", &fl) == 1) {
                    opt_gt3_wheel_offset = fl;
                } else if (sscanf(line, "m5_vis=%d", &t) == 1) {
                    opt_m5_visual = (t != 0);
                } else if (sscanf(line, "m5_o3102=%d", &t) == 1) {
                    opt_m5_only_gaz3102 = (t != 0);
                } else if (sscanf(line, "m5_wh=%d", &t) == 1) {
                    opt_m5_wheels = (t != 0);
                } else if (sscanf(line, "m5_pm=%d", &t) == 1) {
                    opt_m5_paint_mode = (t == 1) ? 1 : 0;
                } else if (sscanf(line, "m5_ry=%f", &fl) == 1) {
                    opt_m5_ride_y = fl;
                } else if (sscanf(line, "m5_sc=%f", &fl) == 1) {
                    opt_m5_scale = fl;
                } else if (sscanf(line, "m5_ws=%f", &fl) == 1) {
                    opt_m5_wheel_scale = fl;
                } else if (sscanf(line, "m5_wo=%f", &fl) == 1) {
                    opt_m5_wheel_offset = fl;
                } else if (sscanf(line, "m3_vis=%d", &t) == 1) {
                    opt_m3_visual = (t != 0);
                } else if (sscanf(line, "m3_o2110=%d", &t) == 1) {
                    opt_m3_only_2110 = (t != 0);
                } else if (sscanf(line, "m3_phys=%d", &t) == 1) {
                    opt_m3_physics = (t != 0);
                } else if (sscanf(line, "m3_wh=%d", &t) == 1) {
                    opt_m3_wheels = (t != 0);
                } else if (sscanf(line, "m3_pm=%d", &t) == 1) {
                    opt_m3_paint_mode = (t >= 0 && t < 5) ? t : 0;
                } else if (sscanf(line, "m3_ry=%f", &fl) == 1) {
                    opt_m3_ride_y = fl;
                } else if (sscanf(line, "m3_sc=%f", &fl) == 1) {
                    opt_m3_scale = fl;
                } else if (sscanf(line, "m3_ws=%f", &fl) == 1) {
                    opt_m3_wheel_scale = fl;
                } else if (sscanf(line, "m3_wo=%f", &fl) == 1) {
                    opt_m3_wheel_offset = fl;
                } else if (sscanf(line, "rossa_vis=%d", &t) == 1) {
                    opt_rossa_visual = (t != 0);
                } else if (sscanf(line, "rossa_oma=%d", &t) == 1) {
                    opt_rossa_only_marussia = (t != 0);
                } else if (sscanf(line, "rossa_wh=%d", &t) == 1) {
                    opt_rossa_wheels = (t != 0);
                } else if (sscanf(line, "rossa_pm=%d", &t) == 1) {
                    opt_rossa_paint_mode = (t >= 0 && t < 3) ? t : 0;
                } else if (sscanf(line, "rossa_ry=%f", &fl) == 1) {
                    opt_rossa_ride_y = fl;
                } else if (sscanf(line, "rossa_sc=%f", &fl) == 1) {
                    opt_rossa_scale = fl;
                } else if (sscanf(line, "rossa_ws=%f", &fl) == 1) {
                    opt_rossa_wheel_scale = fl;
                } else if (sscanf(line, "rossa_wo=%f", &fl) == 1) {
                    opt_rossa_wheel_offset = fl;
                } else if (sscanf(line, "m8_vis=%d", &t) == 1) {
                    opt_m8_visual = (t != 0);
                } else if (sscanf(line, "m8_opr=%d", &t) == 1) {
                    opt_m8_only_priora = (t != 0);
                } else if (sscanf(line, "m8_wh=%d", &t) == 1) {
                    opt_m8_wheels = (t != 0);
                } else if (sscanf(line, "m8_pm=%d", &t) == 1) {
                    opt_m8_paint_mode = (t >= 0 && t < 5) ? t : 0;
                } else if (sscanf(line, "m8_ry=%f", &fl) == 1) {
                    opt_m8_ride_y = fl;
                } else if (sscanf(line, "m8_sc=%f", &fl) == 1) {
                    opt_m8_scale = fl;
                } else if (sscanf(line, "m8_ws=%f", &fl) == 1) {
                    opt_m8_wheel_scale = fl;
                } else if (sscanf(line, "m8_wo=%f", &fl) == 1) {
                    opt_m8_wheel_offset = fl;
                } else if (sscanf(line, "sup_vis=%d", &t) == 1) {
                    opt_supra_visual = (t != 0);
                } else if (sscanf(line, "sup_ohim=%d", &t) == 1) {
                    opt_supra_only_himera = (t != 0);
                } else if (sscanf(line, "sup_wh=%d", &t) == 1) {
                    opt_supra_wheels = (t != 0);
                } else if (sscanf(line, "sup_ry=%f", &fl) == 1) {
                    opt_supra_ride_y = fl;
                } else if (sscanf(line, "sup_sc=%f", &fl) == 1) {
                    opt_supra_scale = fl;
                } else if (sscanf(line, "sup_ws=%f", &fl) == 1) {
                    opt_supra_wheel_scale = fl;
                } else if (sscanf(line, "sup_wo=%f", &fl) == 1) {
                    opt_supra_wheel_offset = fl;
                } else if (sscanf(line, "r33_vis=%d", &t) == 1) {
                    opt_r33_visual = (t != 0);
                } else if (sscanf(line, "r33_og24=%d", &t) == 1) {
                    opt_r33_only_gaz24 = (t != 0);
                } else if (sscanf(line, "r33_wh=%d", &t) == 1) {
                    opt_r33_wheels = (t != 0);
                } else if (sscanf(line, "r33_pm=%d", &t) == 1) {
                    opt_r33_paint_mode = (t >= 0 && t < 2) ? t : 0;
                } else if (sscanf(line, "r33_ry=%f", &fl) == 1) {
                    opt_r33_ride_y = fl;
                } else if (sscanf(line, "r33_sc=%f", &fl) == 1) {
                    opt_r33_scale = fl;
                } else if (sscanf(line, "r33_ws=%f", &fl) == 1) {
                    opt_r33_wheel_scale = fl;
                } else if (sscanf(line, "r33_wo=%f", &fl) == 1) {
                    opt_r33_wheel_offset = fl;
                } else if (sscanf(line, "chg_vis=%d", &t) == 1) {
                    opt_charger_visual = (t != 0);
                } else if (sscanf(line, "chg_og31=%d", &t) == 1) {
                    opt_charger_only_gaz3102 = (t != 0);
                } else if (sscanf(line, "chg_wh=%d", &t) == 1) {
                    opt_charger_wheels = (t != 0);
                } else if (sscanf(line, "chg_pm=%d", &t) == 1) {
                    opt_charger_paint_mode = (t == 1) ? 1 : 0;
                } else if (sscanf(line, "chg_ry=%f", &fl) == 1) {
                    opt_charger_ride_y = fl;
                } else if (sscanf(line, "chg_sc=%f", &fl) == 1) {
                    opt_charger_scale = fl;
                } else if (sscanf(line, "chg_ws=%f", &fl) == 1) {
                    opt_charger_wheel_scale = fl;
                } else if (sscanf(line, "chg_wo=%f", &fl) == 1) {
                    opt_charger_wheel_offset = fl;
                } else if (sscanf(line, "s1k_vis=%d", &t) == 1) {
                    opt_s1000rr_visual = (t != 0);
                } else if (sscanf(line, "s1k_o06=%d", &t) == 1) {
                    opt_s1000rr_only_2106 = (t != 0);
                } else if (sscanf(line, "s1k_phy=%d", &t) == 1) {
                    opt_s1000rr_physics = (t != 0);
                } else if (sscanf(line, "s1k_cam=%d", &t) == 1) {
                    opt_s1000rr_moto_cam = (t != 0);
                } else if (sscanf(line, "s1k_snd=%d", &t) == 1) {
                    opt_s1000rr_sound = (t != 0);
                } else if (sscanf(line, "s1k_vol=%f", &fl) == 1) {
                    opt_s1000rr_sound_vol = (fl < 0.05f) ? 0.05f : ((fl > 1.0f) ? 1.0f : fl);
                } else if (sscanf(line, "s1k_ry=%f", &fl) == 1) {
                    opt_s1000rr_ride_y = fl;
                } else if (sscanf(line, "s1k_sc=%f", &fl) == 1) {
                    opt_s1000rr_scale = fl;
                } else if (sscanf(line, "p50_vis=%d", &t) == 1) {
                    opt_peelp50_visual = (t != 0);
                } else if (sscanf(line, "p50_ook=%d", &t) == 1) {
                    opt_peelp50_only_oka = (t != 0);
                } else if (sscanf(line, "p50_pm=%d", &t) == 1) {
                    opt_peelp50_paint_mode = (t >= 0 && t < 5) ? t : 0;
                } else if (sscanf(line, "p50_ry=%f", &fl) == 1) {
                    opt_peelp50_ride_y = fl;
                } else if (sscanf(line, "p50_sc=%f", &fl) == 1) {
                    opt_peelp50_scale = fl;
                } else if (sscanf(line, "v15_vis=%d", &t) == 1) {
                    opt_vaz2115_visual = (t != 0);
                } else if (sscanf(line, "v15_o14=%d", &t) == 1) {
                    opt_vaz2115_only_2114 = (t != 0);
                } else if (sscanf(line, "v15_sk=%d", &t) == 1) {
                    opt_vaz2115_skin_mode = (t == 1) ? 1 : 0;
                } else if (sscanf(line, "v15_pm=%d", &t) == 1) {
                    opt_vaz2115_paint_mode = (t >= 0 && t < 8) ? t : 0;
                } else if (sscanf(line, "v15_wh=%d", &t) == 1) {
                    opt_vaz2115_wheels = (t != 0);
                } else if (sscanf(line, "v15_ry=%f", &fl) == 1) {
                    opt_vaz2115_ride_y = fl;
                } else if (sscanf(line, "v15_sc=%f", &fl) == 1) {
                    opt_vaz2115_scale = fl;
                } else if (sscanf(line, "v15_ws=%f", &fl) == 1) {
                    opt_vaz2115_wheel_scale = fl;
                } else if (sscanf(line, "v15_wo=%f", &fl) == 1) {
                    opt_vaz2115_wheel_offset = fl;
                } else if (sscanf(line, "c219_vis=%d", &t) == 1) {
                    opt_c219_visual = (t != 0);
                } else if (sscanf(line, "c219_opr=%d", &t) == 1) {
                    opt_c219_only_priora = (t != 0);
                } else if (sscanf(line, "c219_pm=%d", &t) == 1) {
                    opt_c219_paint_mode = (t >= 0 && t < 5) ? t : 0;
                } else if (sscanf(line, "c219_wh=%d", &t) == 1) {
                    opt_c219_wheels = (t != 0);
                } else if (sscanf(line, "c219_ry=%f", &fl) == 1) {
                    opt_c219_ride_y = fl;
                } else if (sscanf(line, "c219_sc=%f", &fl) == 1) {
                    opt_c219_scale = fl;
                } else if (sscanf(line, "c219_ws=%f", &fl) == 1) {
                    opt_c219_wheel_scale = fl;
                } else if (sscanf(line, "c219_wo=%f", &fl) == 1) {
                    opt_c219_wheel_offset = fl;
                } else if (sscanf(line, "prt_vis=%d", &t) == 1) {
                    opt_parta_visual = (t != 0);
                } else if (sscanf(line, "prt_o06=%d", &t) == 1) {
                    opt_parta_only_2106 = (t != 0);
                } else if (sscanf(line, "prt_wh=%d", &t) == 1) {
                    opt_parta_wheels = (t != 0);
                } else if (sscanf(line, "prt_ry=%f", &fl) == 1) {
                    opt_parta_ride_y = fl;
                } else if (sscanf(line, "prt_sc=%f", &fl) == 1) {
                    opt_parta_scale = fl;
                } else if (sscanf(line, "prt_ws=%f", &fl) == 1) {
                    opt_parta_wheel_scale = fl;
                } else if (sscanf(line, "prt_wo=%f", &fl) == 1) {
                    opt_parta_wheel_offset = fl;
                } else if (sscanf(line, "kln_vis=%d", &t) == 1) {
                    opt_kalina_visual = (t != 0);
                } else if (sscanf(line, "kln_ook=%d", &t) == 1) {
                    opt_kalina_only_oka = (t != 0);
                } else if (sscanf(line, "kln_pm=%d", &t) == 1) {
                    opt_kalina_paint_mode = (t >= 0 && t < 6) ? t : 0;
                } else if (sscanf(line, "kln_wh=%d", &t) == 1) {
                    opt_kalina_wheels = (t != 0);
                } else if (sscanf(line, "kln_ry=%f", &fl) == 1) {
                    opt_kalina_ride_y = fl;
                } else if (sscanf(line, "kln_sc=%f", &fl) == 1) {
                    opt_kalina_scale = fl;
                } else if (sscanf(line, "kln_ws=%f", &fl) == 1) {
                    opt_kalina_wheel_scale = fl;
                } else if (sscanf(line, "kln_wo=%f", &fl) == 1) {
                    opt_kalina_wheel_offset = fl;
                } else if (sscanf(line, "x7_vis=%d", &t) == 1) {
                    opt_x7_visual = (t != 0);
                } else if (sscanf(line, "x7_ook=%d", &t) == 1) {
                    opt_x7_only_oka = (t != 0);
                } else if (sscanf(line, "x7_pm=%d", &t) == 1) {
                    opt_x7_paint_mode = (t >= 0 && t < 6) ? t : 0;
                } else if (sscanf(line, "x7_wh=%d", &t) == 1) {
                    opt_x7_wheels = (t != 0);
                } else if (sscanf(line, "x7_ry=%f", &fl) == 1) {
                    opt_x7_ride_y = fl;
                } else if (sscanf(line, "x7_sc=%f", &fl) == 1) {
                    opt_x7_scale = fl;
                } else if (sscanf(line, "x7_ws=%f", &fl) == 1) {
                    opt_x7_wheel_scale = fl;
                } else if (sscanf(line, "x7_wo=%f", &fl) == 1) {
                    opt_x7_wheel_offset = fl;
                } else if (sscanf(line, "gls_vis=%d", &t) == 1) {
                    opt_gls600_visual = (t != 0);
                } else if (sscanf(line, "gls_oaur=%d", &t) == 1) {
                    opt_gls600_only_aurus = (t != 0);
                } else if (sscanf(line, "gls_pm=%d", &t) == 1) {
                    opt_gls600_paint_mode = (t >= 0 && t < 3) ? t : 0;
                } else if (sscanf(line, "gls_bnc=%d", &t) == 1) {
                    opt_gls600_bounce = (t != 0);
                } else if (sscanf(line, "gls_bamp=%f", &fl) == 1) {
                    opt_gls600_bounce_amp = fl;
                } else if (sscanf(line, "gls_bspd=%f", &fl) == 1) {
                    opt_gls600_bounce_speed = fl;
                } else if (sscanf(line, "gls_wh=%d", &t) == 1) {
                    opt_gls600_wheels = (t != 0);
                } else if (sscanf(line, "gls_ry=%f", &fl) == 1) {
                    opt_gls600_ride_y = fl;
                } else if (sscanf(line, "gls_sc=%f", &fl) == 1) {
                    opt_gls600_scale = fl;
                } else if (sscanf(line, "gls_ws=%f", &fl) == 1) {
                    opt_gls600_wheel_scale = fl;
                } else if (sscanf(line, "gls_wo=%f", &fl) == 1) {
                    opt_gls600_wheel_offset = fl;
                } else if (sscanf(line, "gfl_vis=%d", &t) == 1) {
                    opt_granta_fl_visual = (t != 0);
                } else if (sscanf(line, "gfl_ogr=%d", &t) == 1) {
                    opt_granta_fl_only_granta = (t != 0);
                } else if (sscanf(line, "gfl_pm=%d", &t) == 1) {
                    opt_granta_fl_paint_mode = (t >= 0 && t < 6) ? t : 0;
                } else if (sscanf(line, "gfl_wh=%d", &t) == 1) {
                    opt_granta_fl_wheels = (t != 0);
                } else if (sscanf(line, "gfl_ry=%f", &fl) == 1) {
                    opt_granta_fl_ride_y = fl;
                } else if (sscanf(line, "gfl_sc=%f", &fl) == 1) {
                    opt_granta_fl_scale = fl;
                } else if (sscanf(line, "gfl_ws=%f", &fl) == 1) {
                    opt_granta_fl_wheel_scale = fl;
                } else if (sscanf(line, "gfl_wo=%f", &fl) == 1) {
                    opt_granta_fl_wheel_offset = fl;
                } else if (sscanf(line, "r35le_vis=%d", &t) == 1) {
                    opt_r35_le_visual = (t != 0);
                } else if (sscanf(line, "r35le_ohim=%d", &t) == 1) {
                    opt_r35_le_only_himera = (t != 0);
                } else if (sscanf(line, "r35le_pm=%d", &t) == 1) {
                    opt_r35_le_paint_mode = (t >= 0 && t < 6) ? t : 0;
                } else if (sscanf(line, "r35le_wh=%d", &t) == 1) {
                    opt_r35_le_wheels = (t != 0);
                } else if (sscanf(line, "r35le_ry=%f", &fl) == 1) {
                    opt_r35_le_ride_y = fl;
                } else if (sscanf(line, "r35le_sc=%f", &fl) == 1) {
                    opt_r35_le_scale = fl;
                } else if (sscanf(line, "r35le_ws=%f", &fl) == 1) {
                    opt_r35_le_wheel_scale = fl;
                } else if (sscanf(line, "r35le_wo=%f", &fl) == 1) {
                    opt_r35_le_wheel_offset = fl;
                } else if (sscanf(line, "m2_vis=%d", &t) == 1) {
                    opt_m2_visual = (t != 0);
                } else if (sscanf(line, "m2_o14=%d", &t) == 1) {
                    opt_m2_only_2114 = (t != 0);
                } else if (sscanf(line, "m2_pm=%d", &t) == 1) {
                    opt_m2_paint_mode = (t >= 0 && t < 3) ? t : 0;
                } else if (sscanf(line, "m2_wh=%d", &t) == 1) {
                    opt_m2_wheels = (t != 0);
                } else if (sscanf(line, "m2_ry=%f", &fl) == 1) {
                    opt_m2_ride_y = fl;
                } else if (sscanf(line, "m2_sc=%f", &fl) == 1) {
                    opt_m2_scale = fl;
                } else if (sscanf(line, "m2_ws=%f", &fl) == 1) {
                    opt_m2_wheel_scale = fl;
                } else if (sscanf(line, "m2_wo=%f", &fl) == 1) {
                    opt_m2_wheel_offset = fl;
                } else if (sscanf(line, "gtr_vis=%d", &t) == 1) {
                    opt_gtr_visual = (t != 0);
                } else if (sscanf(line, "gtr_ohim=%d", &t) == 1) {
                    opt_gtr_only_himera = (t != 0);
                } else if (sscanf(line, "gtr_wh=%d", &t) == 1) {
                    opt_gtr_wheels = (t != 0);
                } else if (sscanf(line, "gtr_pm=%d", &t) == 1) {
                    opt_gtr_paint_mode = (t == 1) ? 1 : 0;
                } else if (sscanf(line, "gtr_ry=%f", &fl) == 1) {
                    opt_gtr_ride_y = fl;
                } else if (sscanf(line, "gtr_sc=%f", &fl) == 1) {
                    opt_gtr_scale = fl;
                } else if (sscanf(line, "gtr_ws=%f", &fl) == 1) {
                    opt_gtr_wheel_scale = fl;
                } else if (sscanf(line, "gtr_wo=%f", &fl) == 1) {
                    opt_gtr_wheel_offset = fl;
                } else if (sscanf(line, "cheb_vis=%d", &t) == 1) {
                    opt_cheb_visual = (t != 0);
                } else if (sscanf(line, "cheb_o2106=%d", &t) == 1) {
                    opt_cheb_only_2106_skin = (t != 0);
                } else if (sscanf(line, "cheb_wh=%d", &t) == 1) {
                    opt_cheb_wheels = (t != 0);
                } else if (sscanf(line, "cheb_ry=%f", &fl) == 1) {
                    opt_cheb_ride_y = fl;
                } else if (sscanf(line, "cheb_sc=%f", &fl) == 1) {
                    opt_cheb_scale = fl;
                } else if (sscanf(line, "cheb_ws=%f", &fl) == 1) {
                    opt_cheb_wheel_scale = fl;
                } else if (sscanf(line, "cheb_wo=%f", &fl) == 1) {
                    opt_cheb_wheel_offset = fl;
                } else if (sscanf(line, "azm_vis=%d", &t) == 1) {
                    opt_azimut_visual = (t != 0);
                } else if (sscanf(line, "azm_ovesta=%d", &t) == 1 || sscanf(line, "azm_oniva=%d", &t) == 1) {
                    opt_azimut_only_vesta = (t != 0);
                } else if (sscanf(line, "azm_wh=%d", &t) == 1) {
                    opt_azimut_wheels = (t != 0);
                } else if (sscanf(line, "azm_pm=%d", &t) == 1) {
                    opt_azimut_paint_mode = (t >= 0 && t < 10) ? t : 0;
                } else if (sscanf(line, "azm_broof=%d", &t) == 1) {
                    opt_azimut_black_roof = (t != 0);
                } else if (sscanf(line, "azm_ry=%f", &fl) == 1) {
                    opt_azimut_ride_y = fl;
                } else if (sscanf(line, "azm_sc=%f", &fl) == 1) {
                    opt_azimut_scale = fl;
                } else if (sscanf(line, "azm_ws=%f", &fl) == 1) {
                    opt_azimut_wheel_scale = fl;
                } else if (sscanf(line, "azm_wo=%f", &fl) == 1) {
                    opt_azimut_wheel_offset = fl;
                } else if (sscanf(line, "mcb_vis=%d", &t) == 1) {
                    opt_mcboat_visual = (t != 0);
                } else if (sscanf(line, "mcb_only_niva=%d", &t) == 1) {
                    opt_mcboat_only_niva = (t != 0);
                } else if (sscanf(line, "mcb_wh=%d", &t) == 1) {
                    opt_mcboat_wheels = (t != 0);
                } else if (sscanf(line, "mcb_pm=%d", &t) == 1) {
                    opt_mcboat_paint_mode = (t >= 0 && t < 7) ? t : 0;
                } else if (sscanf(line, "mcb_ry=%f", &fl) == 1) {
                    opt_mcboat_ride_y = fl;
                } else if (sscanf(line, "mcb_sc=%f", &fl) == 1) {
                    opt_mcboat_scale = fl;
                } else if (sscanf(line, "mcb_ws=%f", &fl) == 1) {
                    opt_mcboat_wheel_scale = fl;
                } else if (sscanf(line, "mcb_wo=%f", &fl) == 1) {
                    opt_mcboat_wheel_offset = fl;
                } else if (sscanf(line, "t34_vis=%d", &t) == 1) {
                    opt_t34_visual = (t != 0);
                } else if (sscanf(line, "t34_ry=%f", &fl) == 1) {
                    opt_t34_ride_y = fl;
                } else if (sscanf(line, "t34_sc=%f", &fl) == 1) {
                    opt_t34_scale = fl;
                } else if (sscanf(line, "coca_vis=%d", &t) == 1) {
                    opt_coca_visual = (t != 0);
                } else if (sscanf(line, "coca_only_gaz=%d", &t) == 1) {
                    opt_coca_only_gazelle = (t != 0);
                } else if (sscanf(line, "coca_wh=%d", &t) == 1) {
                    opt_coca_wheels = (t != 0);
                } else if (sscanf(line, "coca_twk=%d", &t) == 1) {
                    opt_coca_twinkle = (t != 0);
                } else if (sscanf(line, "coca_ry=%f", &fl) == 1) {
                    opt_coca_ride_y = fl;
                } else if (sscanf(line, "coca_sc=%f", &fl) == 1) {
                    opt_coca_scale = fl;
                } else if (sscanf(line, "coca_ws=%f", &fl) == 1) {
                    opt_coca_wheel_scale = fl;
                } else if (sscanf(line, "coca_wo=%f", &fl) == 1) {
                    opt_coca_wheel_offset = fl;
                } else if (sscanf(line, "b_fpv=%d", &t) == 1) {
                    opt_bind_fpv = (t != 0);
                } else if (sscanf(line, "b_fly=%d", &t) == 1) {
                    opt_bind_god_flight = (t != 0);
                } else if (sscanf(line, "fpv_view=%d", &t) == 1) {
                    opt_fpv_view = (t != 0);
                } else if (sscanf(line, "fpv_fov=%f", &fl) == 1) {
                    if (fl >= 45.0f && fl <= 115.0f) opt_fpv_fov = fl;
                } else if (sscanf(line, "fpv_y=%f", &fl) == 1) {
                    opt_fpv_offset_y = fl;
                } else if (sscanf(line, "fpv_z=%f", &fl) == 1) {
                    opt_fpv_offset_z = fl;
                } else if (sscanf(line, "fpv_x=%f", &fl) == 1) {
                    opt_fpv_offset_x = fl;
                } else if (sscanf(line, "fpv_dlook=%d", &t) == 1) {
                    opt_fpv_drift_look = (t != 0);
                } else if (sscanf(line, OBF_STR("slot1_tok=%255s"), tokbuf) == 1) {
                    g_token_slots[0].token = tokbuf;
                } else if (sscanf(line, "slot1_id=%127s", keybuf) == 1) {
                    g_token_slots[0].playfabId = keybuf;
                } else if (sscanf(line, "slot1_name=%127[^\r\n]", keybuf) == 1) {
                    g_token_slots[0].name = keybuf;
                } else if (sscanf(line, OBF_STR("slot2_tok=%255s"), tokbuf) == 1) {
                    g_token_slots[1].token = tokbuf;
                } else if (sscanf(line, "slot2_id=%127s", keybuf) == 1) {
                    g_token_slots[1].playfabId = keybuf;
                } else if (sscanf(line, "slot2_name=%127[^\r\n]", keybuf) == 1) {
                    g_token_slots[1].name = keybuf;
                } else if (sscanf(line, OBF_STR("slot3_tok=%255s"), tokbuf) == 1) {
                    g_token_slots[2].token = tokbuf;
                } else if (sscanf(line, "slot3_id=%127s", keybuf) == 1) {
                    g_token_slots[2].playfabId = keybuf;
                } else if (sscanf(line, "slot3_name=%127[^\r\n]", keybuf) == 1) {
                    g_token_slots[2].name = keybuf;
                } else if (sscanf(line, "custom_music_on=%d", &t) == 1) {
                    opt_custom_music = (t != 0);
                } else if (sscanf(line, "custom_music_slot=%d", &t) == 1) {
                    opt_custom_music_slot = (t >= 0 && t <= 4) ? t : 0;
                } else if (sscanf(line, "custom_music_vol=%f", &fl) == 1) {
                    if (fl >= 0.0f && fl <= 1.5f) opt_custom_music_volume = fl;
                } else if (strncmp(line, "custom_music_path=", 18) == 0) {
                    std::string val(line + 18);
                    size_t endPos = val.find_first_of("\r\n");
                    if (endPos != std::string::npos) val.resize(endPos);
                    opt_custom_music_path = val;
                } else if (strncmp(line, "custom_music_name=", 18) == 0) {
                    std::string val(line + 18);
                    size_t endPos = val.find_first_of("\r\n");
                    if (endPos != std::string::npos) val.resize(endPos);
                    opt_custom_music_name = val;
                } else if (sscanf(line, "mt_on=%d", &t) == 1) {
                    opt_manual_gearbox = (t != 0);
                } else if (sscanf(line, "mt_style=%d", &t) == 1) {
                    opt_manual_ui_style = (t >= 0 && t <= 1) ? t : 0;
                } else if (sscanf(line, "mt_cmode=%d", &t) == 1) {
                    opt_manual_clutch_mode = (t >= 0 && t <= 1) ? t : 0;
                } else if (sscanf(line, "mt_imode=%d", &t) == 1) {
                    opt_clutch_input_mode = (t >= 0 && t <= 1) ? t : 0;
                } else if (sscanf(line, "mt_bite=%f", &fl) == 1) {
                    if (fl >= 0.15f && fl <= 0.85f) opt_clutch_bite_point = fl;
                } else if (sscanf(line, "mt_sharp=%f", &fl) == 1) {
                    if (fl >= 0.50f && fl <= 3.00f) opt_clutch_sharpness = fl;
                } else if (sscanf(line, "mt_rel=%f", &fl) == 1) {
                    if (fl >= 2.0f && fl <= 20.0f) opt_clutch_release_speed = fl;
                } else if (sscanf(line, "mt_thr=%f", &fl) == 1) {
                    if (fl >= 0.25f && fl <= 0.90f) opt_clutch_shift_threshold = fl;
                } else if (sscanf(line, "mt_scale=%f", &fl) == 1) {
                    if (fl >= 0.70f && fl <= 1.40f) opt_manual_ui_scale = fl;
                } else if (sscanf(line, "mt_opac=%f", &fl) == 1) {
                    if (fl >= 0.40f && fl <= 1.00f) opt_manual_ui_opacity = fl;
                } else if (sscanf(line, "mt_preset=%d", &t) == 1) {
                    opt_manual_layout_preset = (t >= 0 && t <= 1) ? t : 0;
                } else if (sscanf(line, "mt_gx=%f", &fl) == 1) {
                    opt_gearbox_x = fl;
                } else if (sscanf(line, "mt_gy=%f", &fl) == 1) {
                    opt_gearbox_y = fl;
                } else if (sscanf(line, "mt_cx=%f", &fl) == 1) {
                    opt_clutch_x = fl;
                } else if (sscanf(line, "mt_cy=%f", &fl) == 1) {
                    opt_clutch_y = fl;
                } else if (sscanf(line, "drive_swap=%d", &t) == 1) {
                    opt_drive_swap = (t != 0);
                } else if (sscanf(line, "drive_swap_type=%d", &t) == 1) {
                    opt_drive_swap_type = (t >= 0 && t <= 2) ? t : 2;
                } else if (sscanf(line, "ball_hud=%d", &t) == 1) {
                    opt_ball_hud_visible = (t != 0);
                } else if (sscanf(line, "ball_spd=%f", &fl) == 1) {
                    if (fl >= 10.0f && fl <= 65.0f) opt_ball_speed = fl;
                } else if (sscanf(line, "ball_pip_sc=%f", &fl) == 1) {
                    if (fl >= 0.70f && fl <= 1.50f) opt_ball_pip_scale = fl;
                } else if (sscanf(line, "ball_owner=%d", &t) == 1) {
                    opt_ball_hold_owner = (t != 0);
                } else if (sscanf(line, "ball_bx=%f", &fl) == 1) {
                    opt_ball_btn_x = fl;
                } else if (sscanf(line, "ball_by=%f", &fl) == 1) {
                    opt_ball_btn_y = fl;
                } else if (sscanf(line, "ball_jx=%f", &fl) == 1) {
                    opt_ball_joy_x = fl;
                } else if (sscanf(line, "ball_jy=%f", &fl) == 1) {
                    opt_ball_joy_y = fl;
                } else if (sscanf(line, "ball_px=%f", &fl) == 1) {
                    opt_ball_pip_x = fl;
                } else if (sscanf(line, "ball_py=%f", &fl) == 1) {
                    opt_ball_pip_y = fl;
                } else if (sscanf(line, "esp_on=%d", &t) == 1) {
                    opt_esp_enabled = (t != 0);
                } else if (sscanf(line, "esp_lines=%d", &t) == 1) {
                    opt_esp_lines = (t != 0);
                } else if (sscanf(line, "esp_rgb=%d", &t) == 1) {
                    opt_esp_rainbow = (t != 0);
                } else if (sscanf(line, "esp_loc=%d", &t) == 1) {
                    opt_esp_show_local = (t != 0);
                } else if (sscanf(line, "esp_sc=%f", &fl) == 1) {
                    if (fl >= 0.70f && fl <= 1.60f) opt_esp_scale = fl;
                } else if (sscanf(line, "esp_dist=%f", &fl) == 1) {
                    if (fl >= 50.0f && fl <= 2000.0f) opt_esp_max_dist = fl;
                } else if (sscanf(line, "esp_col=%f,%f,%f", &opt_esp_color.x, &opt_esp_color.y, &opt_esp_color.z) == 3) {
                    opt_esp_color.w = 1.0f;
                } else if (sscanf(line, "ultra_gfx=%d", &t) == 1) {
                    opt_ultra_graphics = (t != 0);
                } else if (sscanf(line, "wgr_on=%d", &t) == 1) {
                    opt_rro_winter_garages = (t != 0);
                } else if (sscanf(line, "wgr_deco=%d", &t) == 1) {
                    opt_rro_wgr_deco = (t != 0);
                } else if (sscanf(line, "wgr_tex=%d", &t) == 1) {
                    opt_rro_wgr_textures = (t != 0);
                } else if (sscanf(line, "wgr_twk=%d", &t) == 1) {
                    opt_rro_wgr_twinkle = (t != 0);
                } else if (sscanf(line, "wgr_snow_ice=%d", &t) == 1) {
                    opt_rro_wgr_snow_ice = (t != 0);
                } else if (sscanf(line, "ogr_on=%d", &t) == 1) {
                    opt_rro_old_garages = (t != 0);
                } else if (sscanf(line, "ogr_deco=%d", &t) == 1) {
                    opt_rro_ogr_deco = (t != 0);
                } else if (sscanf(line, "ogr_tex=%d", &t) == 1) {
                    opt_rro_ogr_textures = (t != 0);
                } else if (sscanf(line, "ogr_col=%d", &t) == 1) {
                    opt_rro_ogr_colliders = (t != 0);
                } else if (sscanf(line, "podval_panel=%f", &fl) == 1) {
                    if (fl >= 50.0f && fl <= 100.0f) opt_podval_panel = fl;
                } else if (sscanf(line, "podval_bg=%f", &fl) == 1) {
                    if (fl >= 0.0f && fl <= 100.0f) opt_podval_backdrop = fl;
                } else if (sscanf(line, "podval_acc=%d", &t) == 1) {
                    if (t == 0 || t == 1) opt_podval_accent_mode = t;
                } else if (sscanf(line, "ui_snd=%d", &t) == 1) {
                    opt_ui_sounds = (t != 0);
                } else if (sscanf(line, "ui_snd_vol=%f", &fl) == 1) {
                    if (fl >= 5.0f && fl <= 100.0f) opt_ui_sound_vol = fl;
                }
            }
            fclose(f);
            return;
        }
    }
}

struct ThemeColors {
    ImU32 accent;
    ImU32 bg;
    ImU32 cardBg;
    ImU32 wmBg;
    ImU32 wmText;
    ImU32 mainText;
    ImU32 subText;
};

inline ThemeColors get_current_theme() {
    loadConfig();
    switch (g_theme_idx) {
        case 1:
            return { IM_COL32(180, 100, 255, 255), IM_COL32(20, 16, 28, 255), IM_COL32(32, 24, 44, 255),
                     IM_COL32(32, 24, 44, 230), IM_COL32(200, 140, 255, 255),
                     IM_COL32(255, 255, 255, 255), IM_COL32(150, 150, 155, 255) };
        case 2:
            return { IM_COL32(0, 230, 255, 255), IM_COL32(14, 22, 30, 255), IM_COL32(22, 34, 46, 255),
                     IM_COL32(14, 22, 30, 230), IM_COL32(0, 230, 255, 255),
                     IM_COL32(255, 255, 255, 255), IM_COL32(150, 150, 155, 255) };
        case 3:
            return { IM_COL32(50, 220, 130, 255), IM_COL32(14, 26, 20, 255), IM_COL32(22, 40, 30, 255),
                     IM_COL32(14, 26, 20, 230), IM_COL32(50, 220, 130, 255),
                     IM_COL32(255, 255, 255, 255), IM_COL32(150, 150, 155, 255) };
        case 4:
            return { IM_COL32(255, 75, 75, 255), IM_COL32(26, 14, 16, 255), IM_COL32(40, 22, 24, 255),
                     IM_COL32(26, 14, 16, 230), IM_COL32(255, 100, 100, 255),
                     IM_COL32(255, 255, 255, 255), IM_COL32(150, 150, 155, 255) };
        case 5:
            return { IM_COL32(60, 120, 255, 255), IM_COL32(240, 242, 248, 255), IM_COL32(255, 255, 255, 255),
                     IM_COL32(255, 255, 255, 235), IM_COL32(60, 120, 255, 255),
                     IM_COL32(30, 30, 40, 255), IM_COL32(100, 100, 115, 255) };
        case 6:
            return { IM_COL32(0, 200, 180, 255), IM_COL32(12, 30, 36, 255), IM_COL32(20, 44, 50, 255),
                     IM_COL32(12, 30, 36, 230), IM_COL32(0, 200, 180, 255),
                     IM_COL32(255, 255, 255, 255), IM_COL32(150, 150, 155, 255) };
        case 7:
            return { IM_COL32(200, 200, 200, 255), IM_COL32(22, 22, 22, 255), IM_COL32(34, 34, 34, 255),
                     IM_COL32(22, 22, 22, 230), IM_COL32(200, 200, 200, 255),
                     IM_COL32(255, 255, 255, 255), IM_COL32(150, 150, 155, 255) };
        case 8:
            return { IM_COL32(255, 255, 255, 255), IM_COL32(13, 13, 15, 224), IM_COL32(22, 22, 25, 198),
                     IM_COL32(13, 13, 15, 196), IM_COL32(255, 255, 255, 255),
                     IM_COL32(245, 245, 247, 255), IM_COL32(171, 170, 173, 238) };
        default:
            return { IM_COL32(255, 222, 176, 255), IM_COL32(18, 18, 22, 255), IM_COL32(29, 29, 35, 255),
                     IM_COL32(0, 0, 0, 230), IM_COL32(255, 255, 255, 255),
                     IM_COL32(255, 255, 255, 255), IM_COL32(150, 150, 155, 255) };
    }
}

static inline void writeObscuredInt(uintptr_t addr, int value) {
    if (addr < 0x10000 || addr > 0x7FFFFFFFFFFF) return;
    int key = 0;
    KittyMemory::memRead(&key, reinterpret_cast<void*>(addr), sizeof(int));
    if (key == 0) {
        key = 13579;
        memcpy(reinterpret_cast<void*>(addr), &key, sizeof(int));
    }
    int hidden = value ^ key;
    memcpy(reinterpret_cast<void*>(addr + 4), &hidden, sizeof(int));
    memcpy(reinterpret_cast<void*>(addr + 8), &value, sizeof(int));
    bool inited = true;
    memcpy(reinterpret_cast<void*>(addr + 12), &inited, sizeof(bool));
}

inline bool  opt_tco_winterlake = false;
inline bool  opt_tco_wl_colliders = true;
inline float opt_tco_wl_offset_x = 0.0f;
inline float opt_tco_wl_offset_y = 0.0f;
inline float opt_tco_wl_offset_z = 0.0f;
inline float opt_tco_wl_rot_y    = 0.0f;
inline bool  g_tco_wl_tp_center_req = false;
inline std::string g_tco_wl_status = "Ожидание карты";

inline bool  opt_tco_stadium = false;
inline bool  opt_tco_st_colliders = true;
inline float opt_tco_st_offset_x = 0.0f;
inline float opt_tco_st_offset_y = 0.0f;
inline float opt_tco_st_offset_z = 0.0f;
inline float opt_tco_st_rot_y    = 0.0f;
inline bool  g_tco_st_tp_center_req = false;
inline std::string g_tco_st_status = "Ожидание карты";

inline bool  opt_tco_spb = false;
inline bool  opt_tco_spb_auto_junk = true;
inline bool  opt_tco_spb_colliders = true;
inline float opt_tco_spb_offset_x = 0.0f;
inline float opt_tco_spb_offset_y = 0.0f;
inline float opt_tco_spb_offset_z = 0.0f;
inline float opt_tco_spb_rot_y    = 0.0f;
inline bool  g_tco_spb_tp_center_req = false;
inline std::string g_tco_spb_status = "Ожидание карты";

inline bool  opt_garage_trees = true;
inline bool  opt_garage_winter_lights = true;
inline bool  opt_garage_winter_twinkle = true;
inline bool  opt_garage_winter_snow = true;

inline bool  opt_wl_3d_snow = true;
inline bool  opt_wl_3d_snow_drifts = true;
inline bool  opt_wl_3d_snow_trees = true;
inline bool  opt_wl_3d_snow_colliders = true;
inline std::string g_wl_3d_snow_status = "Ожидание FrozenLake";

inline bool  opt_rro_winter_stadium = false;
inline bool  opt_rro_wst_deco = true;
inline bool  opt_rro_wst_textures = true;
inline bool  opt_rro_wst_twinkle = true;
inline std::string g_rro_wst_status = "Ожидание Стадиона";

inline bool  opt_obj_deleter = false;
inline bool  opt_obj_deleter_protect_cars = false;
inline float opt_obj_deleter_range = 350.0f;
inline std::atomic<int>  g_obj_deleter_deleted_count{0};
inline std::atomic<bool> g_obj_deleter_undo_req{false};
inline std::atomic<bool> g_obj_deleter_restore_all_req{false};
