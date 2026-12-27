#pragma once
#include <cstdint>

namespace Offsets {

namespace Unity {
    constexpr uintptr_t Camera_ScreenPointToRay_Injected = 0x2A604DC;
    constexpr uintptr_t Camera_get_allowHDR              = 0x2A5F2E8;
    constexpr uintptr_t Camera_set_allowHDR              = 0x2A5F324;
    constexpr uintptr_t Camera_set_allowMSAA             = 0x2A5F368;
    constexpr uintptr_t Component_get_transform          = 0x2A84E70;
    constexpr uintptr_t Component_get_gameObject         = 0x2A84EAC;
    constexpr uintptr_t Behaviour_get_enabled            = 0x2A84340;
    constexpr uintptr_t Behaviour_set_enabled            = 0x2A8437C;
    constexpr uintptr_t GameObject_AddComponent          = 0x2A87930;
    constexpr uintptr_t GameObject_get_transform         = 0x2A87974;
    constexpr uintptr_t GameObject_SetActive             = 0x2A87A30;
    constexpr uintptr_t GameObject_get_activeSelf        = 0x2A87A74;
    constexpr uintptr_t Object_get_name                  = 0x2A8B038;
    constexpr uintptr_t Object_FindObjectsOfType         = 0x2A8BB50;
    constexpr uintptr_t Object_set_hideFlags             = 0x2A8BC60;
    constexpr uintptr_t Transform_get_parent             = 0x2A911E0;
    constexpr uintptr_t Transform_get_childCount         = 0x2A927FC;
    constexpr uintptr_t Transform_IsChildOf              = 0x2A92950;
    constexpr uintptr_t Transform_GetChild               = 0x2A92ABC;
    constexpr uintptr_t SceneManager_LoadScene           = 0x2A97C2C;
    constexpr uintptr_t Resources_Load                   = 0x2A8311C;
    constexpr uintptr_t Resources_GetBuiltinResource     = 0x2A83290;
    constexpr uintptr_t Light_get_type                   = 0x2A6E280;
    constexpr uintptr_t Light_get_color                  = 0x2A6E350;
    constexpr uintptr_t Light_set_color_Injected         = 0x2A6E3E8;
    constexpr uintptr_t Light_get_intensity              = 0x2A6E4A4;
    constexpr uintptr_t Light_set_intensity              = 0x2A6E4E0;
    constexpr uintptr_t Renderer_get_bounds_Injected     = 0x2A6BB7C;
    constexpr uintptr_t Renderer_get_enabled             = 0x2A6BD74;
    constexpr uintptr_t Renderer_get_material            = 0x2A6C070;
    constexpr uintptr_t Renderer_get_sharedMaterial      = 0x2A6C0F0;
    constexpr uintptr_t Shader_Find                      = 0x2A6C308;
    constexpr uintptr_t Material_get_shader              = 0x2A6C9C4;
    constexpr uintptr_t Material_set_shader              = 0x2A6CA00;
    constexpr uintptr_t Material_set_mainTexture         = 0x2A6CE1C;
    constexpr uintptr_t Material_HasProperty             = 0x2A6D1E8;
    constexpr uintptr_t Material_EnableKeyword           = 0x2A6D31C;
    constexpr uintptr_t Material_DisableKeyword          = 0x2A6D360;
    constexpr uintptr_t Material_set_Float               = 0x2A6D688;
    constexpr uintptr_t Material_set_Color               = 0x2A6D738;
    constexpr uintptr_t Material_set_Texture             = 0x2A6D834;
    constexpr uintptr_t Material_get_Float               = 0x2A6D8DC;
    constexpr uintptr_t Material_get_Color               = 0x2A6D980;
    constexpr uintptr_t QualitySettings_set_shadows      = 0x2A6B410;
    constexpr uintptr_t QualitySettings_set_antiAliasing = 0x2A6B4B0;
    constexpr uintptr_t QualitySettings_get_level        = 0x2A6B4EC;
    constexpr uintptr_t QualitySettings_set_level        = 0x2A6B514;
    constexpr uintptr_t Texture_set_wrapMode             = 0x2A70A14;
    constexpr uintptr_t Texture_set_filterMode           = 0x2A70A94;
    constexpr uintptr_t Texture2D_ctor4                  = 0x2A71F1C;
    constexpr uintptr_t Texture2D_Apply                  = 0x2A72518;
    constexpr uintptr_t Texture2D_SetPixels32            = 0x2A72794;
    constexpr uintptr_t ParticleSystem_Emit_ex           = 0x2ACF110;
    constexpr uintptr_t Physics_Raycast                  = 0x2AD23BC;
    constexpr uintptr_t RaycastHit_get_collider          = 0x2AD50B4;
    constexpr uintptr_t Rigidbody_set_velocity           = 0x2AD53F4;
    constexpr uintptr_t Rigidbody_get_angularVelocity    = 0x2AD548C;
    constexpr uintptr_t Rigidbody_set_angularVelocity    = 0x2AD552C;
    constexpr uintptr_t Collider_get_enabled             = 0x2AD6250;
    constexpr uintptr_t Collider_set_enabled             = 0x2AD628C;
    constexpr uintptr_t Collider_get_bounds_Injected     = 0x2AD63B8;
    constexpr uintptr_t TouchScreenKeyboard_Open7        = 0x2A8F3B4;
    constexpr uintptr_t TouchScreenKeyboard_get_text     = 0x2A8F46C;
    constexpr uintptr_t TouchScreenKeyboard_set_text     = 0x2A8F4A8;
    constexpr uintptr_t TouchScreenKeyboard_set_hideInput= 0x2A8F4EC;
    constexpr uintptr_t TouchScreenKeyboard_get_active   = 0x2A8F528;
    constexpr uintptr_t TouchScreenKeyboard_set_active   = 0x2A8F564;
    constexpr uintptr_t TouchScreenKeyboard_get_status   = 0x2A8F698;
}

namespace Photon {
    constexpr uintptr_t Network_Disconnect               = 0x1506100;
    constexpr uintptr_t Network_get_connected            = 0x1506BD0;
    constexpr uintptr_t Network_get_connectedAndReady    = 0x1508B34;
    constexpr uintptr_t Network_get_inRoom               = 0x150A29C;
    constexpr uintptr_t View_RPC_Player                  = 0x151658C;
    constexpr uintptr_t ChatClient_SendMessage           = 0x16A3FC8;
    constexpr uintptr_t ChatController_get_Instance      = 0x16A41BC;
}

namespace Game {
    constexpr uintptr_t PlayFab_ExecuteCloudScript       = 0x15574EC;
    constexpr uintptr_t CarSpawner_OpenFriendAdd         = 0x16E1440;
    constexpr uintptr_t CarSpawner_ClaimPlayer           = 0x16E2084;
    constexpr uintptr_t CarSpawner_BanPlayer             = 0x16E2290;
    constexpr uintptr_t CarSpawner_MutePlayer            = 0x16E249C;
    constexpr uintptr_t CarSpawner_FriendAdd             = 0x16E2A08;
    constexpr uintptr_t ClanAPI_JoinClan                 = 0x16A007C;
    constexpr uintptr_t ClanAPI_LeaveClan                = 0x16A01C8;
    constexpr uintptr_t ClanAPI_GetUserClanInfo          = 0x16A0948;
    constexpr uintptr_t ClanAPI_Donate                   = 0x16A0A94;
    constexpr uintptr_t ClanAPI_LevelUp                  = 0x16A0D34;
    constexpr uintptr_t Menu_CancelChallenge             = 0x173A2E4;
    constexpr uintptr_t LerpCar_SetNewSkinRPC            = 0x1725F94;
    constexpr uintptr_t LerpCar_SetNewSkin               = 0x1726154;
    constexpr uintptr_t UIWidget_set_color               = 0x149AA2C;
    constexpr uintptr_t Bloom_CheckResources             = 0x13AD28C;
    constexpr uintptr_t ColorCorrection_CheckResources   = 0x13B36C0;
    constexpr uintptr_t ColorCorrection_Convert          = 0x13B3B50;
}

namespace Fields {
    constexpr uintptr_t PlayFabAuthCtx_SessionTicket     = 0x18;
    constexpr uintptr_t Menu_ProfilePlayFabId            = 0x430;
    constexpr uintptr_t Menu_SelectedRoom                = 0x438;
    constexpr uintptr_t CarController_Transform          = 0x30;
    constexpr uintptr_t CarController_Drivetrain         = 0x80;
    constexpr uintptr_t Drivetrain_Transmission          = 0xD8;
}

}
