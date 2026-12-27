#pragma once

#include "imgui.h"
#include "config.hpp"
#include "model_pack_loader.hpp"
#include "watermark.hpp"
#include "podval_style.hpp"
#include "ui_sound.hpp"
#include "yandex_music.hpp"
#include "vk_music.hpp"
#include "MonoString.h"
#include "KittyMemory/KittyMemory.h"
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <mutex>
#include <cmath>
#include <string>
#include <chrono>

extern Vector3 carpos;
extern Vector3 lrot;
extern void* rccinst;
extern Vector3 savedPos[4];
extern bool hasSavedPos[4];
extern void teleportTo(Vector3 pos);
extern void setTransmission(int type);
extern void stealCrown();
extern void flingPlayer(float force);
extern void makeMeMaster();
extern void kickPlayer(int viewId);
extern void kickAllPlayers();
extern void teleportAllPlayersToMe();
extern void tossAllPlayersUp10();
extern void triggerChatSendOnce();
extern void actCrashRoom();
extern void actNoclipStep();
extern void applyCustomNickname(const std::string& nick);
extern void updateCarOverheadNickname(void* lerpCar, const std::string& nick, bool showOverhead = true);
extern void triggerTirePunctureTarget();
extern void triggerTirePunctureAll();
extern void triggerTirePunctureFixTarget();
extern void finishBombMatchDirect();
extern void finishCrownMatchDirect();
extern int getFinishMatchCooldownSec();
extern uintptr_t g_playFabAuthCtx;
extern uintptr_t getPlayFabAuthCtx();
extern void copyToClipboard(const std::string& text, const std::string& label);
extern void openBrowserUrl(const std::string& url);

static void openTelegramChatWithText(const std::string& text) {
    copyToClipboard(text, "Текст для Telegram");
    std::string encoded;
    for (char c : text) {
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '-' || c == '_' || c == '.' || c == '~') {
            encoded += c;
        } else if (c == ' ') {
            encoded += "%20";
        } else {
            char buf[4];
            snprintf(buf, sizeof(buf), "%%%02X", (unsigned char)c);
            encoded += buf;
        }
    }
    std::string url = std::string(OBF_STR("https://t.me/matveu_zov?text=")) + encoded;
    openBrowserUrl(url);
}
extern std::string getClipboardText();
extern void openAndroidKeyboard(int target, const std::string& initialText, const std::string& title, int kbType = 0);
extern std::string getDeviceHWID();
extern void validateProKeyAsync(const std::string& key, bool saveOnSuccess);
extern void loginWithCustomToken(const std::string& token, const std::string& playfabId, int slotIdx);
extern void loginWithCustomToken(const std::string& token, const std::string& playfabId);
extern void loginWithCustomToken(const std::string& token);
extern void restoreOriginalAccount();
extern void unlinkDeviceFromCurrentPlayFabAccount();
extern void saveCurrentToSlot(int slotIdx, const std::string& name);
extern void saveCurrentToSlot(int slotIdx);
extern void clearTokenSlot(int slotIdx);
extern std::string getLocalPlayerPlayFabId();
extern std::unordered_map<int, PlayerInfo> g_players;
extern std::recursive_mutex g_playersMutex;
extern void* carSpawnerInstance;
extern void* carSelectInstance;
extern void* getCarSpawnerInstance();
extern void (*CarSpawner__Respawn)(void* instance);
extern void (*CarSpawner__Restart)(void* instance);
extern int chamsint;
extern const char* Chams[];
extern ImVec4 visibleColor;
extern ImVec4 inWallColor;
extern bool enableRainbow;
extern bool enableRainbowWall;

struct CarSkinsCatalogEntry {
    int carId;
    const char* prefix;
    const char* carNameRu;
    int skinCount;
    const char* const* skins;
};

static const char* const kSkins_vaz2106[] = { "Сток", "Золотой", "Спорт1", "Военный", "Ралли", "Спорт2", "Медик", "ДПС", "Дрифт", "Стикербомб", "Боевая Классика", "Шохер из Ада", "Гагарин", "Адское зло", "Картон" };
static const char* const kSkins_ladapriora[] = { "Сток", "Патриот", "Хиппи 1960", "Адская", "Drag Racing", "Underground", "WestCoast", "Концепт" };
static const char* const kSkins_gaz21[] = { "Черная молния", "СССР", "Ретро", "Люкс", "Автоспорт", "Модерн" };
static const char* const kSkins_moskvich[] = { "Дед", "Ралли", "Токио Дрифт", "Стикербомб", "Милиция", "Motor Club", "Чарлик", "Эвакуатор", "Злой Дед" };
static const char* const kSkins_vaz2114[] = { "Сток", "Дракон", "Такси", "Спорт", "Дэдпул", "Неон", "Дрифт", "Bad Boy", "Корч" };
static const char* const kSkins_niva2121[] = { "Сток", "Грань", "Пиксель", "Череп", "Хэви-метал", "Ралли", "Пикап", "Оффроад", "Гелик", "Урбан", "Текстура" };
static const char* const kSkins_ladavesta[] = { "Сток", "Перестрелка", "Малахит", "Железный человек", "Человек-паук", "ДПС", "Рок-звезда", "Огонь", "WTCC Спорт", "Черепа", "Апокалипсис", "Камуфляж", "Спорт" };
static const char* const kSkins_vaz2107[] = { "Сток", "Блэк Джек", "Боевая классика", "Ралли", "ВПК-спорт", "Clubturbo", "Баклажан", "Баклажан 2.0" };
static const char* const kSkins_gaz24[] = { "Сток", "Голубая мечта", "Шериф", "Лоурайдер", "Rat Look", "Драг", "Гран-при", "Турбо", "Бизон", "Хуникорн", "Пикап" };
static const char* const kSkins_vaz2104[] = { "Сток", "Патрик", "Metallica", "#Стильбешенный", "Rat Look", "Злая", "Молот", "Фантастическая четверка", "Гробовозка", "Ghostbusters" };
static const char* const kSkins_vaz21099[] = { "Сток", "Небесная", "Монолит", "Спорт", "Ржавчина", "Золотой демон", "Баклажан" };
static const char* const kSkins_vaz2101[] = { "Сток", "Стикербомб", "Милиция", "Ну, погоди!", "Боевая классика", "Мурманск", "Drift King", "RDS", "Бык", "Бродяга", "Кока-Кола" };
static const char* const kSkins_vaz1111[] = { "Сток", "Эконом-такси", "Kramar", "Доплер", "Bad Boy", "Белка", "Гонщик", "Дакар", "Оказия" };
static const char* const kSkins_vaz2110[] = { "Сток", "Недрифт", "Лукойл", "Прототип", "Кровь", "Огонь", "Монстр", "Evolution" };
static const char* const kSkins_vaz2112[] = { "Сток", "Спорт", "Мятный пузотер", "Черныш", "Bad Boy", "Турбо", "Карамель", "Снежная", "Босс", "Медведь" };
static const char* const kSkins_marussia[] = { "Черная магия", "Бык", "Рыжая", "Hello Kitty", "Карбон", "ТРОН" };
static const char* const kSkins_gaz3102[] = { "Сток", "Бункер", "Милиция", "Купе", "Бояре", "Гонка", "Боевая Баржа", "Бандит", "Марк 2", "Хуниганка" };
static const char* const kSkins_vaz2108[] = { "Сток", "Дикая", "Акула", "Спутник", "DeLorean", "Кабриолет" };
static const char* const kSkins_vaz2109[] = { "Сток", "Робот", "Зубило", "Блинчик" };
static const char* const kSkins_taz[] = { "Бабушкин тазик", "Тазик для дрифта", "Классический тазик" };
static const char* const kSkins_zaz968[] = { "Сток", "Ретро", "Злая", "Оффроад", "Пикап" };
static const char* const kSkins_uaz452[] = { "Сток", "Аварийка", "Полиция", "Батон", "Оффроад" };
static const char* const kSkins_ladagranta[] = { "Сток", "Спорт", "Низкая", "Гонка" };
static const char* const kSkins_gazelle[] = { "Сток", "Маршрутка", "Грузовая", "Спорт" };
static const char* const kSkins_himera[] = { "Сток", "Полиция" };
static const char* const kSkins_izh2715[] = { "Сток", "Стиль", "Дрифт", "Гадкий утенок" };
static const char* const kSkins_uazhunter[] = { "Сток", "Полиция", "Военный", "Академег", "Булкин" };
static const char* const kSkins_aurussenat[] = { "Сток", "Пикап", "Опер", "Купе", "Элит" };
static const char* const kSkins_auruskomendant[] = { "Сток", "Оффроад", "Спорт", "Опер", "Элит" };

static const CarSkinsCatalogEntry kCarSkinsCatalog[29] = {
    { 0,  "vaz2106skin",        "ВАЗ 2106",        15, kSkins_vaz2106 },
    { 1,  "ladaprioraskin",     "LADA Priora",     8,  kSkins_ladapriora },
    { 2,  "gaz21skin",          "ГАЗ 21",          6,  kSkins_gaz21 },
    { 3,  "moskvichskin",       "АЗЛК 2140",       9,  kSkins_moskvich },
    { 4,  "vaz2114skin",        "ВАЗ 2114",        9,  kSkins_vaz2114 },
    { 5,  "niva2121skin",       "Нива 4x4",        11, kSkins_niva2121 },
    { 6,  "ladavestaskin",      "LADA Vesta",      13, kSkins_ladavesta },
    { 7,  "vaz2107skin",        "ВАЗ 2107",        8,  kSkins_vaz2107 },
    { 8,  "gaz24skin",          "ГАЗ 24",          11, kSkins_gaz24 },
    { 9,  "vaz2104skin",        "ВАЗ 2104",        10, kSkins_vaz2104 },
    { 10, "vaz21099skin",       "ВАЗ 21099",       7,  kSkins_vaz21099 },
    { 11, "vaz2101skin",        "ВАЗ 2101",        11, kSkins_vaz2101 },
    { 12, "vaz1111skin",        "Ока",             9,  kSkins_vaz1111 },
    { 13, "vaz2110skin",        "ВАЗ 2110",        8,  kSkins_vaz2110 },
    { 14, "vaz2112skin",        "ВАЗ 2112",        10, kSkins_vaz2112 },
    { 15, "marussiaskin",       "Marussia B2",     6,  kSkins_marussia },
    { 16, "gaz3102skin",        "ГАЗ 3102",        10, kSkins_gaz3102 },
    { 17, "vaz2108skin",        "ВАЗ 2108",        6,  kSkins_vaz2108 },
    { 18, "vaz2109skin",        "ВАЗ 2109",        4,  kSkins_vaz2109 },
    { 19, "tazskin",            "Тазик",           3,  kSkins_taz },
    { 20, "zaz968skin",         "ЗАЗ 968",         5,  kSkins_zaz968 },
    { 21, "uaz452skin",         "УАЗ 452",         5,  kSkins_uaz452 },
    { 22, "ladagrantaskin",     "LADA Granta",     4,  kSkins_ladagranta },
    { 23, "gazelleskin",        "ГАЗель",          4,  kSkins_gazelle },
    { 24, "himeraskin",         "Himera Q",        2,  kSkins_himera },
    { 25, "izh2715skin",        "ИЖ 2715",         4,  kSkins_izh2715 },
    { 26, "uazhunterskin",      "УАЗ Hunter",      5,  kSkins_uazhunter },
    { 27, "aurussenatskin",     "Аурус Сенат",     5,  kSkins_aurussenat },
    { 28, "auruskomendantskin", "Аурус Комендант", 5,  kSkins_auruskomendant }
};

static std::string g_skin_names_buf[64];
static const char* g_skin_names_ptrs[64] = { "Войдите в гараж" };
static int g_skin_names_count = 1;
static std::string g_skin_car_name = "";
static int g_skin_current_car_id = -1;
static std::string g_skin_current_prefab = "";

static std::string stripCarIdxPrefix(const char* raw) {
    if (!raw) return "";
    std::string s = raw;
    size_t cb = s.find("] ");
    if (cb != std::string::npos) s = s.substr(cb + 2);
    if (s == "Фургон") return "BreakingBadRV";
    return s;
}

inline std::string readMonoString_menu(uintptr_t addr) {
    if (addr < 0x1000 || addr > 0x7FFFFFFFFFFF) return "";
    MonoString* ms = reinterpret_cast<MonoString*>(addr);
    if (ms->length <= 0 || ms->length > 512) return "";
    return ms->get_string();
}

static int readObscuredInt(uintptr_t addr) {
    if (addr < 0x10000 || addr > 0x7FFFFFFFFFFF) return -1;
    int currentCryptoKey = 0;
    int hiddenValue = 0;
    int fakeValue = 0;
    KittyMemory::memRead(&currentCryptoKey, reinterpret_cast<void*>(addr), sizeof(int));
    KittyMemory::memRead(&hiddenValue, reinterpret_cast<void*>(addr + 4), sizeof(int));
    KittyMemory::memRead(&fakeValue, reinterpret_cast<void*>(addr + 8), sizeof(int));

    if (currentCryptoKey != 0) {
        int val = hiddenValue ^ currentCryptoKey;
        if (val >= 0 && val < 500) return val;
    }
    if (fakeValue >= 0 && fakeValue < 500) return fakeValue;
    return -1;
}

static std::string getSelectedCarPrefabName() {
    if (carSelectInstance && (uintptr_t)carSelectInstance > 0x10000 && (uintptr_t)carSelectInstance < 0x7FFFFFFFFFFF) {
        int carId = readObscuredInt((uintptr_t)carSelectInstance + 0x4C8);
        if (carId >= 0 && carId < 500) {
            uintptr_t pArray = 0;
            KittyMemory::memRead(&pArray, reinterpret_cast<void*>((uintptr_t)carSelectInstance + 0x20), sizeof(uintptr_t));
            if (pArray > 0x10000 && pArray < 0x7FFFFFFFFFFF) {
                int arrayLen = 0;
                KittyMemory::memRead(&arrayLen, reinterpret_cast<void*>(pArray + 0x18), sizeof(int));
                if (carId < arrayLen && arrayLen < 500) {
                    uintptr_t strPtr = 0;
                    KittyMemory::memRead(&strPtr, reinterpret_cast<void*>(pArray + 0x20 + (carId * sizeof(uintptr_t))), sizeof(uintptr_t));
                    if (strPtr > 0x10000 && strPtr < 0x7FFFFFFFFFFF) {
                        std::string name = readMonoString_menu(strPtr);
                        if (!name.empty()) {
                            return name + " (ID: " + std::to_string(carId) + ")";
                        }
                    }
                }
            }
            return "ID машины: " + std::to_string(carId);
        }
    }
    return "Не выбран в гараже";
}

static bool equalsAsciiIgnoreCaseMenu(const std::string& a, const char* b) {
    if (!b) return false;
    size_t blen = strlen(b);
    if (a.size() != blen) return false;
    for (size_t i = 0; i < blen; i++) {
        char ca = a[i];
        char cb = b[i];
        if (ca >= 'A' && ca <= 'Z') ca = (char)(ca - 'A' + 'a');
        if (cb >= 'A' && cb <= 'Z') cb = (char)(cb - 'A' + 'a');
        if (ca != cb) return false;
    }
    return true;
}

static const CarSkinsCatalogEntry* findCarSkinsCatalog(const std::string& prefix, int carId) {
    if (!prefix.empty()) {
        for (int i = 0; i < 29; i++) {
            if (equalsAsciiIgnoreCaseMenu(prefix, kCarSkinsCatalog[i].prefix)) {
                return &kCarSkinsCatalog[i];
            }
        }
    }
    if (carId >= 0 && carId < 29) {
        return &kCarSkinsCatalog[carId];
    }
    return nullptr;
}

static uintptr_t getActiveCarSkinPtr(bool* outInGame = nullptr) {
    if (rccinst && (uintptr_t)rccinst > 0x10000 && (uintptr_t)rccinst < 0x7FFFFFFFFFFF) {
        uintptr_t cs = 0;
        KittyMemory::memRead(&cs, reinterpret_cast<void*>((uintptr_t)rccinst + 0x88), sizeof(uintptr_t));
        if (cs > 0x10000 && cs < 0x7FFFFFFFFFFF) {
            if (outInGame) *outInGame = true;
            return cs;
        }
    }
    if (carSelectInstance && (uintptr_t)carSelectInstance > 0x10000 && (uintptr_t)carSelectInstance < 0x7FFFFFFFFFFF) {
        uintptr_t cs = 0;
        KittyMemory::memRead(&cs, reinterpret_cast<void*>((uintptr_t)carSelectInstance + 0x460), sizeof(uintptr_t));
        if (cs > 0x10000 && cs < 0x7FFFFFFFFFFF) {
            if (outInGame) *outInGame = false;
            return cs;
        }
    }
    if (outInGame) *outInGame = false;
    return 0;
}

static int parsePositiveIntMenu(const std::string& s) {
    if (s.empty()) return -1;
    for (char c : s) {
        if (c < '0' || c > '9') return -1;
    }
    return atoi(s.c_str());
}

static void refreshSkinNamesList(bool force = false) {
    static uintptr_t s_lastCarSkin = 0;
    static int s_lastGarageCarId = -1;
    static long long s_lastRefreshMs = 0;

    uintptr_t carSkinInst = getActiveCarSkinPtr();
    int garageCarId = -1;
    if (carSelectInstance && (uintptr_t)carSelectInstance > 0x10000 && (uintptr_t)carSelectInstance < 0x7FFFFFFFFFFF) {
        garageCarId = readObscuredInt((uintptr_t)carSelectInstance + 0x468);
    }

    long long nowMs = steadyNowMs();
    if (!force && carSkinInst == s_lastCarSkin && garageCarId == s_lastGarageCarId && (nowMs - s_lastRefreshMs) < 300) {
        return;
    }
    s_lastCarSkin = carSkinInst;
    s_lastGarageCarId = garageCarId;
    s_lastRefreshMs = nowMs;

    int count = 0;
    const CarSkinsCatalogEntry* entry = nullptr;

    if (carSkinInst) {
        uintptr_t prefixPtr = 0;
        KittyMemory::memRead(&prefixPtr, reinterpret_cast<void*>(carSkinInst + 0x38), sizeof(uintptr_t));
        std::string prefix = readMonoString_menu(prefixPtr);

        uintptr_t carIdStrPtr = 0;
        KittyMemory::memRead(&carIdStrPtr, reinterpret_cast<void*>(carSkinInst + 0x40), sizeof(uintptr_t));
        int carId = parsePositiveIntMenu(readMonoString_menu(carIdStrPtr));
        if (carId < 0) carId = garageCarId;

        entry = findCarSkinsCatalog(prefix, carId);

        uintptr_t skinsArray = 0;
        KittyMemory::memRead(&skinsArray, reinterpret_cast<void*>(carSkinInst + 0x30), sizeof(uintptr_t));
        int skinsLen = 0;
        if (skinsArray > 0x10000 && skinsArray < 0x7FFFFFFFFFFF) {
            KittyMemory::memRead(&skinsLen, reinterpret_cast<void*>(skinsArray + 0x18), sizeof(int));
        }

        if (skinsLen > 0 && skinsLen <= 64) {
            count = skinsLen;
        } else if (entry) {
            count = entry->skinCount;
        }

        for (int i = 0; i < count; i++) {
            if (entry && i < entry->skinCount) {
                g_skin_names_buf[i] = entry->skins[i];
            } else {
                std::string extraName;
                if (skinsArray > 0x10000 && skinsArray < 0x7FFFFFFFFFFF) {
                    uintptr_t skinObj = 0;
                    KittyMemory::memRead(&skinObj, reinterpret_cast<void*>(skinsArray + 0x20 + (i * sizeof(uintptr_t))), sizeof(uintptr_t));
                    if (skinObj > 0x10000 && skinObj < 0x7FFFFFFFFFFF) {
                        uintptr_t matArr = 0;
                        KittyMemory::memRead(&matArr, reinterpret_cast<void*>(skinObj + 0x20), sizeof(uintptr_t));
                        if (matArr > 0x10000 && matArr < 0x7FFFFFFFFFFF) {
                            int matLen = 0;
                            KittyMemory::memRead(&matLen, reinterpret_cast<void*>(matArr + 0x18), sizeof(int));
                            if (matLen > 0 && matLen <= 16) {
                                for (int j = 0; j < matLen; j++) {
                                    uintptr_t sp = 0;
                                    KittyMemory::memRead(&sp, reinterpret_cast<void*>(matArr + 0x20 + (j * sizeof(uintptr_t))), sizeof(uintptr_t));
                                    std::string s = readMonoString_menu(sp);
                                    if (!s.empty()) { extraName = s; break; }
                                }
                            }
                        }
                    }
                }
                g_skin_names_buf[i] = !extraName.empty() ? extraName : ("Доп. скин " + std::to_string(i + 1));
            }
            g_skin_names_ptrs[i] = g_skin_names_buf[i].c_str();
        }
        g_skin_car_name = entry ? entry->carNameRu : "";
        g_skin_current_car_id = entry ? entry->carId : carId;
        if (g_skin_current_car_id >= 0 && g_skin_current_car_id < 29) {
            g_skin_current_prefab = stripCarIdxPrefix(all_cars_names_static[g_skin_current_car_id]);
        } else {
            g_skin_current_prefab = "";
        }
        if (g_skin_current_prefab.empty() && garageCarId >= 0 && carSelectInstance &&
            (uintptr_t)carSelectInstance > 0x10000 && (uintptr_t)carSelectInstance < 0x7FFFFFFFFFFF) {
            uintptr_t pArray = 0;
            KittyMemory::memRead(&pArray, reinterpret_cast<void*>((uintptr_t)carSelectInstance + 0x20), sizeof(uintptr_t));
            if (pArray > 0x10000 && pArray < 0x7FFFFFFFFFFF) {
                int arrayLen = 0;
                KittyMemory::memRead(&arrayLen, reinterpret_cast<void*>(pArray + 0x18), sizeof(int));
                if (garageCarId < arrayLen && arrayLen < 500) {
                    uintptr_t strPtr = 0;
                    KittyMemory::memRead(&strPtr, reinterpret_cast<void*>(pArray + 0x20 + (garageCarId * sizeof(uintptr_t))), sizeof(uintptr_t));
                    g_skin_current_prefab = readMonoString_menu(strPtr);
                }
            }
        }
    } else if (garageCarId >= 0) {
        entry = findCarSkinsCatalog("", garageCarId);
        if (entry) {
            count = entry->skinCount;
            for (int i = 0; i < count; i++) {
                g_skin_names_buf[i] = entry->skins[i];
                g_skin_names_ptrs[i] = g_skin_names_buf[i].c_str();
            }
            g_skin_car_name = entry->carNameRu;
            g_skin_current_car_id = entry->carId;
            g_skin_current_prefab = (entry->carId >= 0 && entry->carId < 29)
                ? stripCarIdxPrefix(all_cars_names_static[entry->carId])
                : "";
        } else {
            g_skin_current_car_id = -1;
            g_skin_current_prefab = "";
        }
    } else {
        g_skin_current_car_id = -1;
        g_skin_current_prefab = "";
    }

    if (count == 0) {
        count = 1;
        g_skin_names_buf[0] = "Войдите в гараж";
        g_skin_names_ptrs[0] = g_skin_names_buf[0].c_str();
        g_skin_car_name = "";
        g_skin_current_car_id = -1;
        g_skin_current_prefab = "";
    }

    g_skin_names_count = count;
    if (selected_skin_idx < 0 || selected_skin_idx >= g_skin_names_count) {
        selected_skin_idx = 0;
    }
}

static std::string getCurrentSkinInfo() {
    refreshSkinNamesList(false);
    bool inGame = false;
    uintptr_t carSkinInst = getActiveCarSkinPtr(&inGame);
    if (carSkinInst) {
        int currentSkin = 0;
        KittyMemory::memRead(&currentSkin, reinterpret_cast<void*>(carSkinInst + 0x48), sizeof(int));

        uintptr_t skinsArray = 0;
        KittyMemory::memRead(&skinsArray, reinterpret_cast<void*>(carSkinInst + 0x30), sizeof(uintptr_t));
        int skinsCount = 0;
        if (skinsArray > 0x10000 && skinsArray < 0x7FFFFFFFFFFF) {
            KittyMemory::memRead(&skinsCount, reinterpret_cast<void*>(skinsArray + 0x18), sizeof(int));
        }

        std::string skinName = (currentSkin >= 0 && currentSkin < g_skin_names_count)
            ? g_skin_names_ptrs[currentSkin]
            : "Неизвестный";
        if (!g_skin_car_name.empty()) {
            return std::string(inGame ? "" : "Гараж: ") + g_skin_car_name + " / " + skinName + " (" + std::to_string(skinsCount) + " шт.)";
        }
        return skinName + " (" + std::to_string(skinsCount) + " шт.)";
    }
    return "Не в игре";
}

static std::string generateRandomPlayFabId() {
    static const char hexChars[] = "0123456789ABCDEF";
    std::string res = "";
    res.reserve(16);
    for (int i = 0; i < 16; i++) {
        res += hexChars[rand() % 16];
    }
    return res;
}

static void actGenerateRandomPlayFabId() {
    opt_spoofed_playfab_id = generateRandomPlayFabId();
    opt_spoof_playfab_id = true;
    saveConfig();
}

static void actPastePlayFabIdFromClipboard() {
    std::string clip = getClipboardText();
    if (!clip.empty()) {
        opt_spoofed_playfab_id = clip;
        opt_spoof_playfab_id = true;
        saveConfig();
    }
}

static void actResetPlayFabIdSpoof() {
    opt_spoof_playfab_id = true;
    opt_spoofed_playfab_id = "CDFCF7F0C5238523";
    saveConfig();
}

static void copyAccountToken() {
    if (g_playFabAuthCtx == 0) g_playFabAuthCtx = getPlayFabAuthCtx();
    if (g_playFabAuthCtx != 0) {
        uintptr_t pTicket = 0;
        KittyMemory::memRead(&pTicket, reinterpret_cast<void*>(g_playFabAuthCtx + 0x18), sizeof(uintptr_t));
        std::string ticket = readMonoString_menu(pTicket);
        if (!ticket.empty()) copyToClipboard(ticket, "Токен аккаунта");
    }
}

static void saveSlot1() { savedPos[0] = carpos; hasSavedPos[0] = true; }
static void tpSlot1() { if (hasSavedPos[0]) teleportTo(savedPos[0]); }
static void saveSlot2() { savedPos[1] = carpos; hasSavedPos[1] = true; }
static void tpSlot2() { if (hasSavedPos[1]) teleportTo(savedPos[1]); }
static void saveSlot3() { savedPos[2] = carpos; hasSavedPos[2] = true; }
static void tpSlot3() { if (hasSavedPos[2]) teleportTo(savedPos[2]); }
static void saveSlot4() { savedPos[3] = carpos; hasSavedPos[3] = true; }
static void tpSlot4() { if (hasSavedPos[3]) teleportTo(savedPos[3]); }

static void actCrown() { stealCrown(); }
static void actFinishBombMatch() { finishBombMatchDirect(); }
static void actFinishCrownMatch() { finishCrownMatchDirect(); }
static void actFling() { flingPlayer(flingPower); }
static void actMakeMaster() { if (auth_guard::isProAuthorized()) makeMeMaster(); }
static void actKickAll() { if (auth_guard::isProAuthorized()) kickAllPlayers(); }
static void actNoclipStepCall() { actNoclipStep(); }
extern void triggerProPlusScreamer();
extern int  getScreamerCooldownSec();
static void actTriggerScreamer() {
    if (isProPlusAuthorized() || auth_guard::isProAuthorized()) {
        triggerProPlusScreamer();
    }
}

extern void saveCarPrefab();
extern void spawnCarPrefabAhead();
extern bool g_hasSavedCar;
static void actSaveCarPrefab() { saveCarPrefab(); }
static void actSpawnCarPrefabAhead() { spawnCarPrefabAhead(); }

extern void spawnBlockPrefabDirect();
extern void spawnMyCarDirect();
extern void spawnBelazDirect();
extern void spawnBBRVDirect();
extern void spawnSelectedPropDirect();

extern bool opt_fake_money;
extern std::string opt_fake_rub;
extern std::string opt_fake_gm;
extern std::string opt_fake_fr;
extern bool btn_paste_rub;
extern bool btn_paste_gm;
extern bool btn_paste_fr;
extern bool opt_fake_clan;
extern std::string opt_fake_clan_tag;
extern std::string opt_fake_clan_title;
extern float opt_fake_clan_level;
extern bool opt_fake_clan_admin;
extern bool btn_paste_clan_tag;
extern bool btn_open_fake_clan;
extern bool btn_fetch_real_clan;
extern bool btn_close_clan_menu;
extern std::atomic<bool> g_trigger_fetch_clan_info;
extern std::atomic<bool> g_trigger_open_fake_clan;
extern std::atomic<bool> g_trigger_close_clan_menu;
extern void actOpenFakeClan();
extern void actCloseFakeClan();
extern void fetchRealClanInfo(const std::string& tag);
extern std::string getClanColorTag(int level);
extern void* g_last_menu_instance;
extern void applyFakeMoneyDirect(void* instance);
extern int opt_fun_mode;
extern int opt_selected_prop_idx;
extern bool opt_auto_spawn_prop;
extern float opt_prop_spawn_rate;
extern std::atomic<int> g_spawned_props_count;

extern std::atomic<int> g_spawned_blocks_count;
extern std::atomic<int> g_spawned_ramps_count;
extern std::atomic<int> g_spawned_cars_count;
extern std::atomic<int> g_spawned_belaz_count;
extern std::atomic<int> g_spawned_coins_count;
extern void resetSpawnCounters();
extern int getSpawnedPrefabsCount();
extern void destroyAllSpawnedObjectsDirect();

extern void spawnTrailerDirect();
extern void spawnCarBoxDirect();
extern void spawnCatalogPrefabDirect();
extern void spawnCoinAheadDirect();
extern void spawnCoinForSelectedPlayerDirect();
extern void teleportSelectedPlayerToCoinDirect();
extern void jailPlayerAtPos(Vector3 pos, int viewId);
extern void jailAllPlayers();
extern bool isPlayerFrozen(int viewId);
extern void freezePlayer(int viewId, bool freeze);
extern void freezeAllPlayers(bool freeze);
extern bool isPlayerHijacked(int viewId);
extern void hijackPlayer(int viewId, bool hijack);
extern void launchPlayerIntoSpace(Vector3 pos, int viewId);
extern void launchAllPlayersIntoSpace();
extern float opt_belaz_catapult_y;

extern bool opt_auto_spawn_block;
extern bool opt_block_persist;
extern float opt_block_spawn_rate;
extern bool opt_auto_spawn_car;
extern float opt_car_spawn_rate_ms;
extern bool opt_auto_spawn_belaz;
extern float opt_belaz_spawn_rate;

extern void spawnBlockDickDirect();
extern void spawnSkillRampDirect();
static void actSpawnBlockPrefab() { spawnBlockPrefabDirect(); }
static void actSpawnBlockDick() { if (auth_guard::isProAuthorized()) spawnBlockDickDirect(); }
static void actSpawnSkillRamp() { if (auth_guard::isProAuthorized() || isProPlusAuthorized()) spawnSkillRampDirect(); }
static void actSpawnMyCar() { if (auth_guard::isProAuthorized()) spawnMyCarDirect(); }
static void actSpawnBelaz() { if (auth_guard::isProAuthorized()) spawnBelazDirect(); }
static void actSpawnBBRV() { if (auth_guard::isProAuthorized()) spawnBBRVDirect(); }
static void actSpawnSelectedProp() { if (auth_guard::isProAuthorized()) spawnSelectedPropDirect(); }
static void actSpawnTrailer() { if (auth_guard::isProAuthorized()) spawnTrailerDirect(); }
static void actSpawnCarBox() { if (auth_guard::isProAuthorized()) spawnCarBoxDirect(); }
static void actSpawnCatalogPrefab() { if (auth_guard::isProAuthorized()) spawnCatalogPrefabDirect(); }
static void actSpawnCoinAhead() { if (auth_guard::isProAuthorized()) spawnCoinAheadDirect(); }
static void actSpawnCoinForPlayer() { if (auth_guard::isProAuthorized()) spawnCoinForSelectedPlayerDirect(); }
static void actTeleportPlayerToCoin() { if (auth_guard::isProAuthorized()) teleportSelectedPlayerToCoinDirect(); }
static void actResetSpawnCounters() { resetSpawnCounters(); }
static void actDestroyAllSpawned() { destroyAllSpawnedObjectsDirect(); }
static const char* getDestroyAllSpawnedDesc() {
    static std::string s_desc;
    int cnt = getSpawnedPrefabsCount();
    if (cnt > 0) {
        s_desc = "Свои (" + std::to_string(cnt) + " шт.) + чужие блоки/БелАЗы/клоны";
    } else {
        s_desc = "Скан: убрать свои и чужие блоки, БелАЗы, пропы";
    }
    return s_desc.c_str();
}

extern void (*CarSelect__CarPlus)(void* instance, void* methodInfo);
extern void (*CarSelect__CarMinus)(void* instance, void* methodInfo);
extern void (*CarSelect__Select)(void* instance, void* methodInfo);
extern void (*CarSelect__OpenPumpMainMenu)(void* instance, void* methodInfo);
extern void (*CarSelect__SkinPlus)(void* instance, void* methodInfo);
extern void (*CarSelect__SkinMinus)(void* instance, void* methodInfo);
extern void (*CarSelect__SelectSkin)(void* instance, void* methodInfo);

static void actNextCar() {
    if (carSelectInstance && (uintptr_t)carSelectInstance > 0x10000 && (uintptr_t)carSelectInstance < 0x7FFFFFFFFFFF) {
        if (CarSelect__CarPlus) CarSelect__CarPlus(carSelectInstance, nullptr);
    }
}

static void actPrevCar() {
    if (carSelectInstance && (uintptr_t)carSelectInstance > 0x10000 && (uintptr_t)carSelectInstance < 0x7FFFFFFFFFFF) {
        if (CarSelect__CarMinus) CarSelect__CarMinus(carSelectInstance, nullptr);
    }
}

static void actSelectCar() {
    if (!auth_guard::isProAuthorized()) return;
    if (carSelectInstance && (uintptr_t)carSelectInstance > 0x10000 && (uintptr_t)carSelectInstance < 0x7FFFFFFFFFFF) {
        if (CarSelect__Select) CarSelect__Select(carSelectInstance, nullptr);
    }
}

static void actOpenPumpMainMenu() {
    if (!auth_guard::isProAuthorized()) return;
    if (carSelectInstance && (uintptr_t)carSelectInstance > 0x10000 && (uintptr_t)carSelectInstance < 0x7FFFFFFFFFFF) {
        if (CarSelect__OpenPumpMainMenu) CarSelect__OpenPumpMainMenu(carSelectInstance, nullptr);
    }
}

static void actNextSkin() {
    if (carSelectInstance && (uintptr_t)carSelectInstance > 0x10000 && (uintptr_t)carSelectInstance < 0x7FFFFFFFFFFF) {
        if (CarSelect__SkinPlus) CarSelect__SkinPlus(carSelectInstance, nullptr);
    }
}

static void actPrevSkin() {
    if (carSelectInstance && (uintptr_t)carSelectInstance > 0x10000 && (uintptr_t)carSelectInstance < 0x7FFFFFFFFFFF) {
        if (CarSelect__SkinMinus) CarSelect__SkinMinus(carSelectInstance, nullptr);
    }
}

static void actSelectSkinCall() {
    if (carSelectInstance && (uintptr_t)carSelectInstance > 0x10000 && (uintptr_t)carSelectInstance < 0x7FFFFFFFFFFF) {
        if (CarSelect__SelectSkin) CarSelect__SelectSkin(carSelectInstance, nullptr);
    }
}
extern void queueSkinChange(int skinIdx);

static void actApplySelectedSkin() {
    queueSkinChange(selected_skin_idx);
}

static void actApplyCustomNick() {
    opt_spoof_nickname = true;
    std::string formatted = getFormattedNickname(opt_custom_nickname);
    applyCustomNickname(formatted);
    saveConfig();
}

static void actPasteCustomNick() {
    std::string clip = getClipboardText();
    if (!clip.empty()) {
        opt_custom_nickname = clip;
        opt_spoof_nickname = true;
        std::string formatted = getFormattedNickname(opt_custom_nickname);
        applyCustomNickname(formatted);
        saveConfig();
    }
}

static void actTypeCustomNick() {
    openAndroidKeyboard(KB_TARGET_NICKNAME, opt_custom_nickname, "Никнейм (Photon)", 0);
}

static void actResetDefaultNick() {
    opt_custom_nickname = "ТГ ElementMOD";
    opt_nick_bold = false;
    opt_nick_underline = false;
    opt_nick_italic = false;
    opt_nick_strike = false;
    opt_nick_color_mode = 1;
    if (opt_spoof_nickname) {
        std::string formatted = getFormattedNickname(opt_custom_nickname);
        applyCustomNickname(formatted);
    }
    saveConfig();
}

namespace fa {
    inline const char* user        = "\xEF\x80\x87";
    inline const char* key         = "\xEF\x82\x84";
    inline const char* copy        = "\xEF\x83\x85";
    inline const char* location    = "\xEF\x84\xA4";
    inline const char* map_marker  = "\xEF\x81\x81";
    inline const char* save        = "\xEF\x83\x87";
    inline const char* road        = "\xEF\x80\x98";
    inline const char* car         = "\xEF\x86\xB9";
    inline const char* expand      = "\xEF\x81\xB2";
    inline const char* camera      = "\xEF\x80\xB0";
    inline const char* lock        = "\xEF\x80\xA3";
    inline const char* unlock      = "\xEF\x82\x9C";
    inline const char* tachometer  = "\xEF\x83\xA4";
    inline const char* sync        = "\xEF\x80\xA1";
    inline const char* bolt        = "\xEF\x83\xA7";
    inline const char* arrow_up    = "\xEF\x81\xA2";
    inline const char* ghost       = "\xEF\x83\x98";
    inline const char* forward     = "\xEF\x81\x8E";
    inline const char* eye         = "\xEF\x81\xAE";
    inline const char* crown       = "\xEF\x82\x85";
    inline const char* bomb        = "\xEF\x87\xA2";
    inline const char* user_times  = "\xEF\x88\xB5";
    inline const char* users       = "\xEF\x83\x80";
    inline const char* shield      = "\xEF\x84\xBA";
    inline const char* palette     = "\xEF\x81\x83";
    inline const char* cogs        = "\xEF\x80\x93";
    inline const char* clock       = "\xEF\x80\x97";
    inline const char* cube        = "\xEF\x86\xB2";
    inline const char* fire        = "\xEF\x81\xAD";
    inline const char* magic       = "\xEF\x83\x90";
    inline const char* refresh     = "\xEF\x80\xA1";
    inline const char* sliders_h   = "\xEF\x87\x9E";
    inline const char* eye_slash   = "\xEF\x81\xB0";
    inline const char* compass     = "\xEF\x85\x8E";
    inline const char* id_card     = "\xEF\x8B\x82";
    inline const char* gamepad     = "\xEF\x84\x9B";
    inline const char* magnet      = "\xEF\x81\xB6";
    inline const char* check       = "\xEF\x80\x8C";
    inline const char* times       = "\xEF\x80\x8D";
    inline const char* trash       = "\xEF\x87\xB8";
    inline const char* arrow_left  = "\xEF\x81\xA0";
    inline const char* circle      = "\xEF\x84\x91";
    inline const char* snowflake   = "\xEF\x8B\x9C";
    inline const char* search      = "\xEF\x80\x82";
    inline const char* edit        = "\xEF\x81\x84";
    inline const char* keyboard    = "\xEF\x84\x9C";
    inline const char* music       = "\xEF\x80\x81";
}

namespace menu {

inline bool visible = false;
inline int win_x = 0, win_y = 0, win_w = 0, win_h = 0;
inline int wm_x = 0, wm_y = 0, wm_w = 0, wm_h = 0;
static int tab = 0;
static int sub = 0;

static void set_tab(int t) { tab = t; sub = 0; }

enum set_kind { SET_BOOL, SET_SLIDER, SET_TYPE, SET_COLOR, SET_COLOR2, SET_BUTTON };

struct setting {
    const char* name;
    set_kind kind;
    bool* b;
    float* f;
    int* i;
    int opts;
    const char** opt_names;
    float lo, hi, step;
    ImVec4* c;
    ImVec4* c2 = nullptr;
};

struct cell {
    const char* name;
    const char* desc;
    bool* val;
    setting* sets;
    int nset;
    void (*action)() = nullptr;
    const char* icon = nullptr;
    bool expand_btn = false;
    int cooldown_sec = 0;
    uint8_t mod_badge = 0;
    bool always_open = false;
    bool is_separator = false;
    ImU32 desc_col = 0;
    int mod_preview_id = 0;
    setting* prefab_photo_st = nullptr;
};

inline int getModCarPaintModeForPreview(int modKind) {
    switch (modKind) {
        case CUSTOM_CAR_MERC:   return opt_merc_paint_mode;
        case CUSTOM_CAR_JEEP:   return opt_jeep_paint_mode;
        case CUSTOM_CAR_CLS:    return opt_cls_paint_mode;
        case CUSTOM_CAR_S65:    return opt_s65_paint_mode;
        case CUSTOM_CAR_CAMRY:  return opt_camry_paint_mode;
        case CUSTOM_CAR_E34:    return opt_e34_paint_mode;
        case CUSTOM_CAR_GT3:    return opt_gt3_paint_mode;
        case CUSTOM_CAR_M5:     return opt_m5_paint_mode;
        case CUSTOM_CAR_GTR:    return opt_gtr_paint_mode;
        case CUSTOM_CAR_AZIMUT: return opt_azimut_paint_mode;
        case CUSTOM_CAR_MCBOAT: return opt_mcboat_paint_mode;
        case CUSTOM_CAR_T34:    return 0;
        case CUSTOM_CAR_COCACOLA: return 0;
        case CUSTOM_CAR_M3:     return opt_m3_paint_mode;
        case CUSTOM_CAR_ROSSA:  return opt_rossa_paint_mode;
        case CUSTOM_CAR_M8:     return opt_m8_paint_mode;
        case CUSTOM_CAR_SUPRA:  return 0;
        case CUSTOM_CAR_R33:    return opt_r33_paint_mode;
        case CUSTOM_CAR_CHARGER: return opt_charger_paint_mode;
        case CUSTOM_CAR_S1000RR: return 0;
        case CUSTOM_CAR_PEELP50: return opt_peelp50_paint_mode;
        case CUSTOM_CAR_VAZ2115:
        case CUSTOM_CAR_VAZ2115_SPORT: return opt_vaz2115_paint_mode;
        case CUSTOM_CAR_C219:   return opt_c219_paint_mode;
        case CUSTOM_CAR_PARTA:  return 0;
        case CUSTOM_CAR_KALINA: return opt_kalina_paint_mode;
        case CUSTOM_CAR_X7:     return opt_x7_paint_mode;
        case CUSTOM_CAR_GLS600: return opt_gls600_paint_mode;
        case CUSTOM_CAR_GRANTA_FL: return opt_granta_fl_paint_mode;
        case CUSTOM_CAR_R35_LE: return opt_r35_le_paint_mode;
        case CUSTOM_CAR_M2:     return opt_m2_paint_mode;
        default:                return 0;
    }
}

enum CarModCatId : int {
    CAR_CAT_ACTIVE   = 0,
    CAR_CAT_ALL      = 1,
    CAR_CAT_GERMAN   = 2,
    CAR_CAT_JDM_US   = 3,
    CAR_CAT_SPORT    = 4,
    CAR_CAT_RU       = 5,
    CAR_CAT_FUN      = 6,
    CAR_CAT_INTERIOR = 7,
    CAR_CAT_COUNT    = 8
};

static const char* const kCarModCatNames[CAR_CAT_COUNT] = {
    "Активные", "Все", "Немцы", "JDM & США",
    "Спорт & Трек", "Отечественные", "Фан & Безумие", "С салоном"
};

static int         g_carModCatIdx         = CAR_CAT_ALL;
static bool        g_carModPrevActive[64] = {};
static double      g_carModGraceUntil[64] = {};
static std::string g_carModRouletteMsg;
static double      g_carModRouletteUntil  = 0.0;

inline uint32_t getCarModCategoryMask(int modKind) {
    constexpr uint32_t B_GER = 1u << CAR_CAT_GERMAN;
    constexpr uint32_t B_JDM = 1u << CAR_CAT_JDM_US;
    constexpr uint32_t B_SPT = 1u << CAR_CAT_SPORT;
    constexpr uint32_t B_RU  = 1u << CAR_CAT_RU;
    constexpr uint32_t B_FUN = 1u << CAR_CAT_FUN;
    constexpr uint32_t B_INT = 1u << CAR_CAT_INTERIOR;
    switch (modKind) {
        case CUSTOM_CAR_X7:           return B_GER | B_INT;
        case CUSTOM_CAR_MERC:         return B_GER;
        case CUSTOM_CAR_JEEP:         return B_JDM;
        case CUSTOM_CAR_C37:          return B_SPT;
        case CUSTOM_CAR_CLS:          return B_GER;
        case CUSTOM_CAR_S65:          return B_GER | B_INT;
        case CUSTOM_CAR_CAMRY:        return B_JDM | B_INT;
        case CUSTOM_CAR_E34:          return B_GER | B_INT;
        case CUSTOM_CAR_GT3:          return B_GER | B_SPT | B_INT;
        case CUSTOM_CAR_M5:           return B_GER | B_INT;
        case CUSTOM_CAR_GTR:          return B_JDM | B_SPT;
        case CUSTOM_CAR_CHEBUREK:     return B_FUN;
        case CUSTOM_CAR_AZIMUT:       return B_RU;
        case CUSTOM_CAR_MCBOAT:       return B_FUN;
        case CUSTOM_CAR_T34:          return B_FUN;
        case CUSTOM_CAR_COCACOLA:     return B_FUN;
        case CUSTOM_CAR_M3:           return B_GER | B_SPT | B_INT;
        case CUSTOM_CAR_ROSSA:        return B_SPT;
        case CUSTOM_CAR_M8:           return B_GER | B_SPT | B_INT;
        case CUSTOM_CAR_SUPRA:        return B_JDM | B_SPT;
        case CUSTOM_CAR_R33:          return B_JDM | B_SPT | B_INT;
        case CUSTOM_CAR_CHARGER:      return B_JDM | B_SPT;
        case CUSTOM_CAR_S1000RR:      return B_GER | B_SPT | B_FUN | B_INT;
        case CUSTOM_CAR_PEELP50:      return B_FUN | B_INT;
        case CUSTOM_CAR_VAZ2115:
        case CUSTOM_CAR_VAZ2115_SPORT:return B_RU  | B_INT;
        case CUSTOM_CAR_C219:         return B_GER | B_INT;
        case CUSTOM_CAR_PARTA:        return B_FUN | B_INT;
        case CUSTOM_CAR_KALINA:       return B_RU  | B_INT;
        case CUSTOM_CAR_GLS600:       return B_GER | B_INT;
        case CUSTOM_CAR_GRANTA_FL:    return B_RU  | B_INT;
        case CUSTOM_CAR_R35_LE:       return B_JDM | B_SPT;
        case CUSTOM_CAR_M2:           return B_GER | B_SPT;
        default:                      return 0u;
    }
}

inline int carModGraceSlot(int modKind) {

    if (modKind == CUSTOM_CAR_VAZ2115_SPORT) modKind = CUSTOM_CAR_VAZ2115;
    return (modKind >= 0 && modKind < 64) ? modKind : 0;
}

inline float getCarModGraceRemaining(int modKind, double nowSec) {
    int slot = carModGraceSlot(modKind);
    double rem = g_carModGraceUntil[slot] - nowSec;
    return (rem > 0.0) ? (float)rem : 0.0f;
}

inline void updateCarModGraceTimers(cell* cs, int nc, double nowSec) {
    for (int i = 0; i < nc; ++i) {
        if (cs[i].mod_preview_id <= 0 || !cs[i].val) continue;
        int slot = carModGraceSlot(cs[i].mod_preview_id);
        bool curOn = *cs[i].val;
        if (curOn) {
            g_carModGraceUntil[slot] = 0.0;
        } else if (g_carModPrevActive[slot]) {

            g_carModGraceUntil[slot] = nowSec + 5.0;
        }
        g_carModPrevActive[slot] = curOn;
    }
}

inline bool carModMatchesCategory(int modKind, bool isActive, float graceRem, int catIdx) {
    if (catIdx == CAR_CAT_ALL) return true;
    if (catIdx == CAR_CAT_ACTIVE) return (isActive || graceRem > 0.0f);
    return (getCarModCategoryMask(modKind) & (1u << catIdx)) != 0u;
}

static std::string formatPingText(bool connected, int pingMs) {
    if (!connected || pingMs < 0) return "Нет подключения";
    const char* q = (pingMs <= 80) ? "Отличный" : (pingMs <= 160 ? "Средний" : "Высокий");
    return std::to_string(pingMs) + " мс • " + q;
}

static std::string formatCooldownMMSS(int sec) {
    if (sec <= 0) return "0:00";
    char buf[16];
    snprintf(buf, sizeof(buf), "%d:%02d", sec / 60, sec % 60);
    return std::string(buf);
}

static std::string all_cars_buf[64];
static const char* all_cars_names[64];
static setting s_sets_car_list[1];
inline int selected_catalog_car_idx = 0;

static int fill_car_list() {
    int count = 0;
    if (carSelectInstance && (uintptr_t)carSelectInstance > 0x10000 && (uintptr_t)carSelectInstance < 0x7FFFFFFFFFFF) {
        uintptr_t pArray = 0;
        KittyMemory::memRead(&pArray, reinterpret_cast<void*>((uintptr_t)carSelectInstance + 0x20), sizeof(uintptr_t));
        if (pArray > 0x10000 && pArray < 0x7FFFFFFFFFFF) {
            int len = 0;
            KittyMemory::memRead(&len, reinterpret_cast<void*>(pArray + 0x18), sizeof(int));
            if (len > 0 && len <= 64) {
                count = len;
                for (int i = 0; i < len; i++) {
                    uintptr_t strPtr = 0;
                    KittyMemory::memRead(&strPtr, reinterpret_cast<void*>(pArray + 0x20 + (i * sizeof(uintptr_t))), sizeof(uintptr_t));
                    std::string name = readMonoString_menu(strPtr);
                    if (name.empty()) name = "Car";
                    all_cars_buf[i] = "[" + std::to_string(i) + "] " + name;
                    all_cars_names[i] = all_cars_buf[i].c_str();
                }
            }
        }
    }
    if (count == 0) {
        count = 29;
        for (int i = 0; i < 29; i++) {
            all_cars_names[i] = all_cars_names_static[i];
        }
    }
    return count;
}

static void copyAllCarCatalog() {
    int count = fill_car_list();
    if (count > 0) {
        std::string fullList = "";
        for (int i = 0; i < count; i++) {
            if (i > 0) fullList += "\n";
            fullList += std::string(all_cars_names[i]);
        }
        copyToClipboard(fullList, "Каталог авто");
    }
}

static setting s_sets_fling[1];
static setting s_sets_speedhack[1];
static setting s_sets_chams[5];
static setting s_sets_neon[3];
static setting s_sets_snow_colosseum[2];
static setting s_sets_snow_fall[3];
static setting s_sets_tco_wl[7];
static bool btn_tco_wl_tp_center = false;
static bool btn_tco_wl_reset_pos = false;
static setting s_sets_tco_st[7];
static bool btn_tco_st_tp_center = false;
static bool btn_tco_st_reset_pos = false;
static setting s_sets_tco_spb[8];
static bool btn_tco_spb_tp_center = false;
static bool btn_tco_spb_reset_pos = false;
static setting s_sets_obj_deleter[4];
static bool btn_obj_deleter_undo = false;
static bool btn_obj_deleter_restore_all = false;
static setting s_sets_garage_trees[3];
static setting s_sets_wl_3d_snow[3];
static setting s_sets_rro_wst[3];
static setting s_sets_rro_wgr[4];
static setting s_sets_rro_ogr[3];
static setting s_sets_chat_spammer[5];
static setting s_sets_drone[4];
static setting s_sets_football_ball[5];
static setting s_sets_ad_gazelle[4];
static bool btn_kb_chat_spam = false;
static bool btn_paste_chat_spam = false;
static bool btn_send_chat_once = false;
static setting s_sets_custom_prefab[1];
static setting s_sets_interactive_props[2];
static bool btn_garage_select = false;
static bool btn_garage_pump = false;
static setting s_sets_unlock_cars[2];
static const char* interactive_props_names[9] = {
    "[0] Блок (Block)",
    "[1] Ящик с лутом (CarBox)",
    "[2] БелАЗ (Belaz)",
    "[3] Грузовой прицеп (Trailer)",
    "[4] Буханка (UAZ_452)",
    "[5] Газель (Gazelle)",
    "[6] ИЖ Каблук (IZH_2715)",
    "[7] УАЗ Хантер (Hunter)",
    "[8] Клон своей машины"
};
static setting s_sets_block_spawn[1];
static setting s_sets_car_spawn[1];
static setting s_sets_belaz_spawn[1];
static setting s_sets_skin_list[2];
static setting s_sets_unlock_pump[1];
static bool btn_open_pump_slider = false;
static bool pump_pop = false;
static int pump_dragging_idx = -1;
static setting s_sets_car_scale[1];
static setting s_sets_coin[3];
static setting s_sets_anti_coin[1];
static bool btn_spawn_coin_for_player = false;
static bool btn_tp_player_to_coin = false;

static std::string coin_player_buf[MAX_COIN_PLAYERS];
static const char* coin_player_names[MAX_COIN_PLAYERS];

static bool player_expanded[16] = { false };
static bool player_tp_trigger[16] = { false };
static bool player_launch_trigger[16] = { false };
static bool player_jail_trigger[16] = { false };
static bool player_freeze_trigger[16] = { false };
static bool player_hijack_trigger[16] = { false };
static bool player_kick_trigger[16] = { false };
static bool player_coin_trigger[16] = { false };
static bool prev_player_coin[16] = { false };
static setting s_sets_player_actions[16][7];

static setting s_sets_theme[1];
static const char* theme_names_static[9] = { "Персиковая (Gold)", "Неоновая (Purple)", "Киберпанк (Cyan)", "Изумрудная (Green)", "Рубиновая (Red)", "Белая (Blue)", "Океан (Teal)", "Монохром (Gray)", "Liquid Glass (iOS 27)" };
static setting s_sets_spider[4];
static setting s_sets_god_flight[3];
static const char* drift_mult_names[6] = { "x2 (Удвоение)", "x5 (Быстрый топ)", "x10 (Мега буст)", "x25 (Турбо фарм)", "x50 (Космос)", "x100 (Бог дрифта)" };
static int opt_drift_mult_idx = 1;
static const char* drift_combo_names[6] = { "x5 (Сток макс)", "x10 (Двойное)", "x25 (Супер комбо)", "x50 (Мега комбо)", "x100 (Ультра)", "x200 (Максимум)" };
static int opt_drift_combo_idx = 1;
static const char* drift_slip_names[3] = { "Легкое (0.45)", "Среднее (0.32)", "Экстрим / Лед (0.20)" };
static int opt_drift_slip_idx = 1;
static setting s_sets_drift_mult[1];
static setting s_sets_drift_combo[1];
static setting s_sets_drift_angle[1];
static setting s_sets_drift_slip[2];
static setting s_sets_ds4[3];
static const char* ds4_profile_names[2] = { "Стандарт Android (A=✕, B=○, X=□, Y=△)", "Старый драйвер (B=✕, C=○, A=□, X=△)" };
static setting s_sets_fun_mode[1];
static const char* fun_mode_names[2] = { "Кнопки (Одиночный)", "Тумблеры (Авто-спам)" };
static setting s_sets_belaz_y[1];
static setting s_sets_clone[3];
static const char* clone_mode_names[2] = { "Одиночная машина", "Спам машинами" };
static const char* clone_speed_names[3] = { "1 машина/сек", "10 машин/сек", "60 машин/сек" };
static setting s_sets_wheel_friction[2];
static setting s_sets_stance[5];
static setting s_sets_fov[1];
static setting s_sets_fpv[5];
static setting s_sets_view_distance[1];
static setting s_sets_trail[2];
static setting s_sets_esp[6];
static bool btn_spoof_random_id = false;
static bool btn_spoof_paste_id = false;
static bool btn_spoof_reset_id = false;
static bool btn_kb_spoof_id = false;
static setting s_sets_spoof_id[4];
static bool btn_kb_nick = false;
static bool btn_paste_nick = false;
static bool btn_reset_nick = false;
static setting s_sets_nick[8];
static setting s_sets_fake_money[3];
static bool btn_kb_clan_title = false;
static setting s_sets_fake_clan[7];
static int opt_menu_layout = 0;
static const char* menu_layout_names[2] = { "Оригинал (Классика)", "Новый (Логичный)" };
static setting s_sets_layout[1];
static setting s_sets_hud_binds[8];
static setting s_sets_ram[3];
static setting s_sets_phantom_ram[5];
static setting s_sets_tire_puncture[5];
static bool btn_tire_puncture_target = false;
static bool btn_tire_puncture_all = false;
static bool btn_tire_puncture_fix = false;
static const char* phantom_ram_car_names[9] = {
    "Своя текущая", "Случайная авто", "Газель", "Буханка (UAZ 452)",
    "Aurus Komendant", "ВАЗ-2107", "LADA Priora", "ГАЗ-24", "Нива"
};
static setting s_sets_telekinesis[5];
static bool btn_tk_release = false;
static bool btn_circle_set_here = false;
static bool btn_circle_toggle = false;
static setting s_sets_circle[3];
static setting s_sets_aura[1];
static setting s_sets_gold_led[5];
static const char* body_shader_style_names[6] = {
    "Жидкое Золото (24K Хром)",
    "Хамелеон (RGB Металлик)",
    "Кованый Карбон + Золото",
    "Ледяной Кибер-Хром (Циан)",
    "Кровавый Рубин (Candy Red)",
    "Чёрный Сатин + Золотые Соты"
};
static setting s_sets_tron_floor[1];
static const char* merc_paint_names[2] = {
    "Чёрный (Глянец)",
    "Белый (Сток)"
};
static setting s_sets_merc[7];
static const char* jeep_paint_names[2] = {
    "Оранжевый (Сток)",
    "Военный (Хаки 1941)"
};
static setting s_sets_jeep[7];
static setting s_sets_c37[6];
static const char* cls_paint_names[2] = {
    "Чёрный (Глянец)",
    "Белый (Сток)"
};
static setting s_sets_cls[7];
static const char* s65_paint_names[2] = {
    "Чёрный (Глянец S65)",
    "Белый (Перламутр S65)"
};
static setting s_sets_s65[7];
static const char* camry_paint_names[2] = {
    "Белый (Перламутр)",
    "Чёрный (Глянец)"
};
static setting s_sets_camry[7];
static const char* e34_paint_names[2] = {
    "Чисто чёрный (Jet Black)",
    "Синий (M5 Avus)"
};
static setting s_sets_e34[7];
static const char* gt3_paint_names[2] = {
    "Red Bull Глянец (Сток)",
    "Red Bull Матовый (F1)"
};
static setting s_sets_gt3[7];
static const char* m5_paint_names[2] = {
    "Синий (Marina Bay Blue)",
    "Матовый (Frozen Black)"
};
static setting s_sets_m5[7];
static const char* m3_paint_names[5] = {
    "Фиолетовый (Twilight Purple)",
    "Зелёный (Isle of Man Green)",
    "Матовый (Frozen Black)",
    "Серый (Brooklyn Grey)",
    "Красный (Toronto Red)"
};
static setting s_sets_m3[8];
static const char* rossa_paint_names[3] = {
    "Чёрный мат (Stealth Black)",
    "Белый мат GT3 (Полосы Black)",
    "Гран-При (Титан + Тёмно-красные полосы)"
};
static setting s_sets_rossa[7];
static const char* m8_paint_names[5] = {
    "Графит мат (Frozen Brands Hatch Grey)",
    "Чёрный мат (Frozen Black)",
    "Вишнёвый (Ametrin Metallic)",
    "Синий M (Marina Bay Blue)",
    "Белый (Alpine White)"
};
static setting s_sets_m8[7];
static setting s_sets_supra[6];
static const char* r33_paint_names[2] = {
    "Синий мат • Полосы GT-R",
    "Серый мат • Полосы GT-R"
};
static setting s_sets_r33[7];
static const char* charger_paint_names[2] = {
    "Чёрный (Матовый)",
    "Чёрный (Глянец)"
};
static setting s_sets_charger[7];
static setting s_sets_s1000rr[7];
static const char* peelp50_paint_names[5] = {
    "Красный (Daytona Red)",
    "Голубой (Capri Blue)",
    "Белый (Dragon White)",
    "Зелёный (British Racing Green)",
    "Чёрный (Frozen Matte)"
};
static setting s_sets_peelp50[4];
static const char* vaz2115_skin_names[2] = {
    "Обычная (Сток ВАЗ-2115)",
    "Спорт (Обвес + Slik L186S)"
};
static const char* vaz2115_paint_names[8] = {
    "Снежная королева (Серебро)",
    "Кварц (Тёмно-серый)",
    "Космос (Чёрный глянец)",
    "Чёрный мат (Frozen Matte)",
    "Белое облако (Белый)",
    "Портвейн (Вишнёвый)",
    "Синяя полночь (Тёмно-синий)",
    "Цунами (Тёмно-зелёный)"
};
static setting s_sets_vaz2115[8];
static const char* c219_paint_names[5] = {
    "Чёрный глянец (Obsidian Black)",
    "Серебристый (Iridium Silver)",
    "Белый перламутр (Diamond White)",
    "Тёмно-синий (Mystic Blue)",
    "Чёрный мат (Frozen Matte)"
};
static setting s_sets_c219[7];
static setting s_sets_parta[6];
static const char* kalina_paint_names[6] = {
    "Магма (Оранжевый металлик)",
    "Кориандр (Золотистый)",
    "Белое облако (Белый)",
    "Пантера (Чёрный глянец)",
    "Портвейн (Вишнёвый)",
    "Персей (Синий металлик)"
};
static setting s_sets_kalina[7];
static const char* x7_paint_names[6] = {
    "Alpine White (Белый перламутр)",
    "Black Sapphire (Чёрный металлик)",
    "Tanzanite Blue (Глубокий синий)",
    "Manhattan Green (Оливковый металлик)",
    "Dravit Grey (Графитовый металлик)",
    "Aventurine Red (Бордовый металлик)"
};
static setting s_sets_x7[7];
static const char* gls600_paint_names[3] = {
    "Чёрный глянец (Obsidian Black)",
    "Чёрный мат (Night Black Magno)",
    "Белый перламутр (Diamond White)"
};
static setting s_sets_gls600[10];
static const char* granta_fl_paint_names[6] = {
    "Белое облако (Белый глянец)",
    "Пантера (Чёрный глянец)",
    "Сердолик (Красный металлик)",
    "Кориандр (Золотисто-коричневый)",
    "Борнео (Тёмно-серый металлик)",
    "Голубая планета (Синий металлик)"
};
static setting s_sets_granta_fl[7];
static const char* r35_le_paint_names[6] = {
    "Pearl White (Белый перламутр)",
    "Jet Black (Чёрный глянец)",
    "Bayside Blue (Синий металлик)",
    "Ultimate Silver (Серебристый)",
    "Blaze Metallic Red (Красный)",
    "Gun Metallic (Графитовый)"
};
static setting s_sets_r35_le[7];
static const char* m2_paint_names[3] = {
    "Белый мат (Frozen White)",
    "Чёрный мат (Frozen Black)",
    "Винил M Motorsport (Матовый)"
};
static setting s_sets_m2[7];
static const char* gtr_paint_names[2] = {
    "NFS Most Wanted (Глянец)",
    "NFS Most Wanted (Матовый)"
};
static setting s_sets_gtr[7];
static setting s_sets_cheb[3];
static const char* azimut_paint_names[10] = {
    "Белый «Ледниковый»",
    "Светло-серый «Платина»",
    "Тёмно-серый «Булат»",
    "Чёрный «Пантера»",
    "Бежевый «Гоби»",
    "Тёмно-зелёный «Эмеральд»",
    "Синий «Серенада»",
    "Красный «Фламенко»",
    "Тёмно-сине-зел. «Борнео»",
    "Коричневый «Кориандр»"
};
static setting s_sets_azimut[8];
static const char* mcboat_wood_names[7] = {
    "Дуб (Классика)",
    "Берёза (Светлая)",
    "Ель (Тёмная)",
    "Тёмный дуб (Шоколад)",
    "Вишня (Minecraft 1.20)",
    "Багровый лес (Незер)",
    "Искажённый лес (Бирюза)"
};
static setting s_sets_mcboat[7];
static setting s_sets_t34[2];
static setting s_sets_coca[7];

static const char* custom_music_slot_names[5] = {
    "Все 4 трека (Везде)",
    "Меню (Jungle Minus)",
    "Заезд: Roller Genoa",
    "Заезд: taz96",
    "Заезд: Mag Seven"
};
static setting s_sets_custom_music[6];
static bool btn_open_yandex_music = false;
static bool btn_open_vk_music = false;
static std::vector<std::string> g_mp3_ui_labels;
static std::vector<const char*> g_mp3_ui_ptrs;
static int g_mp3_ui_idx = 0;
static bool btn_mp3_explorer = false;
static bool g_mp3_picker_has_real_files = false;

static void refreshMp3PickerUi(bool forceScan, bool requestPerm) {
    if (forceScan || !music_mod::g_mp3_scanned_once) {
        music_mod::scanMp3Files(requestPerm);
    }
    g_mp3_ui_labels.clear();
    g_mp3_ui_ptrs.clear();
    {
        std::lock_guard<std::mutex> lock(music_mod::g_mp3_mutex);
        if (!music_mod::g_mp3_list.empty()) {
            g_mp3_picker_has_real_files = true;
            g_mp3_ui_idx = 0;
            g_mp3_ui_labels.reserve(music_mod::g_mp3_list.size());
            for (size_t k = 0; k < music_mod::g_mp3_list.size(); k++) {
                g_mp3_ui_labels.push_back(music_mod::g_mp3_list[k].displayName);
                if (!opt_custom_music_path.empty() && music_mod::g_mp3_list[k].source == opt_custom_music_path) {
                    g_mp3_ui_idx = (int)k;
                }
            }
        } else {
            g_mp3_picker_has_real_files = false;
            g_mp3_ui_labels.push_back("Нажми «Выбрать MP3 (Проводник)»");
            g_mp3_ui_idx = 0;
        }
    }
    g_mp3_ui_ptrs.reserve(g_mp3_ui_labels.size());
    for (const auto& lbl : g_mp3_ui_labels) {
        g_mp3_ui_ptrs.push_back(lbl.c_str());
    }
    s_sets_custom_music[2].opts = (int)g_mp3_ui_ptrs.size();
    s_sets_custom_music[2].opt_names = g_mp3_ui_ptrs.data();
}

static const char* formatEpakSubtext(EpakModelId id, bool enabled, const char* readyText, const char* offText) {
    if (!enabled) return offText;
    epakRequestLoad(id);
    int st = epakGetState(id);
    static std::string s_pakStatusBuf[EPAK_COUNT];
    if (st == EPAK_DOWNLOADING) {
        s_pakStatusBuf[id] = "Загрузка модели (" + std::to_string(epakGetProgress(id)) + "%)...";
        return s_pakStatusBuf[id].c_str();
    }
    if (st == EPAK_ERROR) {
        return "Ошибка загрузки (проверь интернет)";
    }
    if (st == EPAK_READY) {
        return readyText;
    }
    return "Проверка кэша...";
}

static const char* getScreamerCardSubtext() {
    static char cdBuf[96];
    int rem = getScreamerCooldownSec();
    if (rem > 0) {
        snprintf(cdBuf, sizeof(cdBuf), "Перезарядка: %d сек", rem);
        return cdBuf;
    }
    if (isProPlusAuthorized()) {
        return formatEpakSubtext(EPAK_PIG_DEMON, false,
            "Готов • КД 20 сек • Нажми для запуска",
            "Жёсткий 3D FNAF-скример всем PRO / PRO+ в комнате (КД 20 сек)");
    }
    return formatEpakSubtext(EPAK_PIG_DEMON, false,
        "Готов • КД 60 сек • Нажми для запуска",
        "Жёсткий 3D FNAF-скример всем PRO / PRO+ в комнате (КД 60 сек)");
}

static void picker_open(setting* st);
static setting s_sets_manual_gb[12];
static setting s_sets_podval_ui[6];
static bool btn_podval_reset_ui = false;
static void actOpenPodvalTg() {
    openBrowserUrl(OBF_STR("https://t.me/matveu_zov"));
}
static setting s_sets_room_max[2];
static setting s_sets_drive_swap[1];
static const char* drive_swap_type_names[3] = {
    "Заднеприводный",
    "Переднеприводный",
    "Полноприводный"
};
static const char* getDriveSwapDesc() {
    if (opt_drive_swap) {
        if (opt_drive_swap_type == 0) return "ВКЛ: Заднеприводный (ведущие задние колёса)";
        if (opt_drive_swap_type == 1) return "ВКЛ: Переднеприводный (ведущие передние колёса)";
        return "ВКЛ: Полноприводный (ведущие все четыре колеса)";
    }
    int st = g_live_stock_drive_type.load(std::memory_order_relaxed);
    if (st == 0) return "Заводской привод (сейчас: Заднеприводный)";
    if (st == 1) return "Заводской привод (сейчас: Переднеприводный)";
    if (st >= 2) return "Заводской привод (сейчас: Полноприводный)";
    return "Задний, передний или полноприводный на любое авто";
}

static void actBuyProPlusTg();

static void appendModCarCells(cell* c, int& n) {
    auto appendMapModCells = [&]() {
        cell& sepMaps = c[n++];
        sepMaps = { (!isProPlusAuthorized() ? "КАРТЫ • БЕСПЛАТНО" : "КАРТЫ"), "", NULL, NULL, 0, NULL, fa::road };
        sepMaps.is_separator = true;

        c[n++] = { "Новая WinterLake (TCO)", formatEpakSubtext(EPAK_TCO_WINTERLAKE, opt_tco_winterlake, g_tco_wl_status.c_str(), "Стандартная карта RRO"), &opt_tco_winterlake, s_sets_tco_wl, 7, NULL, fa::road };
        c[n++] = { "Новый Стадион (TCO)", formatEpakSubtext(EPAK_TCO_STADIUM, opt_tco_stadium, g_tco_st_status.c_str(), "Стандартная карта RRO"), &opt_tco_stadium, s_sets_tco_st, 7, NULL, fa::road };
        c[n++] = { "Питер / SPB (вместо Свалки)", (opt_tco_spb ? g_tco_spb_status.c_str() : "Авто-замена Свалки (JUNK) ВКЛ"), &opt_tco_spb, s_sets_tco_spb, 8, NULL, fa::road };
        c[n++] = { "Снег 3D (Обычная WinterLake)", (opt_wl_3d_snow ? g_wl_3d_snow_status.c_str() : "Выключен"), &opt_wl_3d_snow, s_sets_wl_3d_snow, 3, NULL, fa::magic };
        c[n++] = { "Снежный Стадион (Обычный RRO)", formatEpakSubtext(EPAK_WINTER_STADIUM, opt_rro_winter_stadium, g_rro_wst_status.c_str(), "Зимний Стадион RRO: примёрзшая дорога вместо травы, ёлка в центре (без коллизии), гирлянды, арки"), &opt_rro_winter_stadium, s_sets_rro_wst, 3, NULL, fa::magic };
        c[n++] = { "Зимние Гаражи (Новогодние)", formatEpakSubtext(EPAK_WINTER_GARAGES, opt_rro_winter_garages, g_rro_wgr_status.c_str(), "Новогодние Гаражи RRO: заснеженный асфальт, шатёр гирлянд над 16м ёлкой (светятся даже без Glow!), «2027», 4 ярмарочных домика, 14 фонарей, леденцы, Дед Мороз, 3D-снег, сугробы и лёд"), &opt_rro_winter_garages, s_sets_rro_wgr, 4, NULL, fa::magic };
        c[n++] = { "Старые Зимние Гаражи (Олд RRO)", formatEpakSubtext(EPAK_OLD_GARAGES, opt_rro_old_garages, g_rro_ogr_status.c_str(), "Официальные старые Новогодние Гаражи из олд-версии RRO: оригинальный зимний асфальт и дороги, 83 сугроба (с коллизией) и легендарная 24-метровая ёлка с баннером"), &opt_rro_old_garages, s_sets_rro_ogr, 3, NULL, fa::magic };
    };

    if (!isProPlusAuthorized()) {
        appendMapModCells();
    }

    static std::string s_music_desc;
    if (music_mod::g_picker_busy.load()) {
        s_music_desc = "Копирование песни в список...";
    } else if (opt_custom_music && !opt_custom_music_name.empty()) {
        s_music_desc = "ВКЛ: " + opt_custom_music_name;
    } else if (!opt_custom_music_name.empty()) {
        s_music_desc = "ВЫКЛ (Старая песня) • " + opt_custom_music_name;
    } else {
        s_music_desc = "Выбери .mp3 через проводник (сохранится в список)";
    }
    cell& mc = c[n++];
    mc = { "Заменить песню", s_music_desc.c_str(), &opt_custom_music, s_sets_custom_music, 6, NULL, fa::music };
    mc.always_open = true;

    cell& sepCars = c[n++];
    sepCars = { "МАШИНЫ", "", NULL, NULL, 0, NULL, fa::car };
    sepCars.is_separator = true;

    auto addCarModCell = [&](int modKind, const char* title, const char* sub, bool* val, setting* sets, int nset) {
        cell& m = c[n++];
        m = { title, sub, val, sets, nset, NULL, fa::car };
        m.mod_preview_id = modKind;
    };
    static std::string s_x7_sub;
    {
        const char* x7Name = x7_paint_names[(opt_x7_paint_mode >= 0 && opt_x7_paint_mode < 6) ? opt_x7_paint_mode : 0];
        s_x7_sub = (opt_x7_only_oka ? "ВКЛ: Сток ОКА • " : "ВКЛ: Все авто • ") + std::string(x7Name);
    }
    addCarModCell(CUSTOM_CAR_X7, (!isProPlusAuthorized() ? "BMW X7 M50i (ОКА) • БЕСПЛАТНО" : "BMW X7 M50i (ОКА)"), formatEpakSubtext(EPAK_X7, opt_x7_visual, s_x7_sub.c_str(), "Доступен в бесплатной версии • Флагманский BMW X7 G07: прозрачные стёкла и двойная панорама без тонировки, белый салон Merino, HD-приборка Live Cockpit + iDrive 7, динамики B&W, хрусталь Swarovski, рабочий руль M Sport, FPV-вид, 6 цветов"), &opt_x7_visual, s_sets_x7, 7);
    addCarModCell(CUSTOM_CAR_CHEBUREK, (!isProPlusAuthorized() ? "Тазоссани ВАЗ-2106 • БЕСПЛАТНО" : "Тазоссани ВАЗ-2106 (Картон / Карбон)"), formatEpakSubtext(EPAK_CHEBUREK, opt_cheb_visual, (opt_cheb_only_2106_skin ? "ВКЛ: Только 2106 Картон/Карбон (Дед Мороз + Подарки)" : "ВКЛ: Тазоссани (Дед Мороз + Подарки)"), "Доступен в бесплатной версии • Замена ВАЗ-2106 Картон/Карбон на Тазоссани (Дед Мороз, подарки в багажнике, без колёс)"), &opt_cheb_visual, s_sets_cheb, 3);

    if (!isProPlusAuthorized()) {
        c[n++] = { OBF_STR("Остальные моды авто — PRO+"), OBF_STR("Все карты, BMW X7 и Тазоссани доступны бесплатно • остальные авто в демо-просмотре | Купить у @matveu_zov"), NULL, NULL, 0, actBuyProPlusTg, fa::crown };
    }
    addCarModCell(CUSTOM_CAR_MERC, "Саженный Мерс (Баклажан 2.0)", formatEpakSubtext(EPAK_MERC, opt_merc_visual, (opt_merc_only_baklajan ? "ВКЛ: ВАЗ-2107 Баклажан 2.0" : merc_paint_names[(opt_merc_paint_mode == 1) ? 1 : 0]), "Замена Баклажан 2.0 (или всех авто) на Мерс"), &opt_merc_visual, s_sets_merc, 7);
    addCarModCell(CUSTOM_CAR_JEEP, "Jeep Wrangler 1941 (ОКА)", formatEpakSubtext(EPAK_JEEP, opt_jeep_visual, (opt_jeep_only_oka ? "ВКЛ: Только Сток ОКА (VAZ 1111)" : jeep_paint_names[(opt_jeep_paint_mode == 1) ? 1 : 0]), "Замена Сток ОКИ (или всех авто) на Jeep"), &opt_jeep_visual, s_sets_jeep, 7);
    addCarModCell(CUSTOM_CAR_C37, "Concept 037 (ГАЗ-24 Бизон)", formatEpakSubtext(EPAK_C37, opt_c37_visual, (opt_c37_only_bizon ? "ВКЛ: ГАЗ-24 Скин Бизон" : "ВКЛ: Concept 037 (Все авто)"), "Замена ГАЗ-24 (Бизон) на Concept 037"), &opt_c37_visual, s_sets_c37, 6);
    addCarModCell(CUSTOM_CAR_CLS, "Mercedes CLS C218 (Приора)", formatEpakSubtext(EPAK_CLS, opt_cls_visual, (opt_cls_only_priora ? "ВКЛ: Только Сток Приора" : cls_paint_names[(opt_cls_paint_mode == 1) ? 1 : 0]), "Замена Сток Приоры (или всех авто) на CLS C218"), &opt_cls_visual, s_sets_cls, 7);
    addCarModCell(CUSTOM_CAR_S65, "Mercedes S65 W222 (Веста)", formatEpakSubtext(EPAK_S65, opt_s65_visual, (opt_s65_only_vesta ? "ВКЛ: Только Сток Веста (Салон + Прозрач. стёкла)" : s65_paint_names[(opt_s65_paint_mode == 1) ? 1 : 0]), "Замена Сток Весты (или всех авто) на S65 W222 с прозрачными стёклами"), &opt_s65_visual, s_sets_s65, 7);
    addCarModCell(CUSTOM_CAR_CAMRY, "Toyota Camry 2020 (Гранта)", formatEpakSubtext(EPAK_CAMRY, opt_camry_visual, (opt_camry_only_granta ? "ВКЛ: Только Сток Гранта (Салон + Прозрач. стёкла)" : camry_paint_names[(opt_camry_paint_mode == 1) ? 1 : 0]), "Замена Сток Гранты (или всех авто) на Camry 2020"), &opt_camry_visual, s_sets_camry, 7);
    addCarModCell(CUSTOM_CAR_E34, "BMW E34 Stance (ВАЗ-21099)", formatEpakSubtext(EPAK_E34, opt_e34_visual, (opt_e34_only_21099 ? "ВКЛ: Только Сток 21099 (PBR + BBS + Салон)" : e34_paint_names[(opt_e34_paint_mode == 1) ? 1 : 0]), "Замена Сток 21099 (или всех авто) на BMW E34 Stance с PBR и BBS"), &opt_e34_visual, s_sets_e34, 7);
    addCarModCell(CUSTOM_CAR_GT3, "Mercedes-AMG GT3 Red Bull (Маруся)", formatEpakSubtext(EPAK_GT3, opt_gt3_visual, (opt_gt3_only_marussia ? "ВКЛ: Только Сток Маруся (Red Bull + Салон)" : gt3_paint_names[(opt_gt3_paint_mode == 1) ? 1 : 0]), "Замена Сток Маруси (или всех авто) на AMG GT3 Evo Red Bull Racing"), &opt_gt3_visual, s_sets_gt3, 7);
    addCarModCell(CUSTOM_CAR_M5, "BMW M5 F90 Competition (ГАЗ-3102)", formatEpakSubtext(EPAK_M5, opt_m5_visual, (opt_m5_only_gaz3102 ? "ВКЛ: Только Сток ГАЗ-3102 (Салон + Пахучка)" : m5_paint_names[(opt_m5_paint_mode == 1) ? 1 : 0]), "Замена Сток ГАЗ-3102 (или всех авто) на BMW M5 F90 Competition с салоном и пахучкой"), &opt_m5_visual, s_sets_m5, 7);
    addCarModCell(CUSTOM_CAR_GTR, "Nissan GT-R NFS Most Wanted (Himera Q)", formatEpakSubtext(EPAK_GTR, opt_gtr_visual, (opt_gtr_only_himera ? "ВКЛ: Только Сток Himera Q (BMW M3 GTR Ливрея)" : gtr_paint_names[(opt_gtr_paint_mode == 1) ? 1 : 0]), "Замена Сток Himera Q (или всех авто) на Nissan GT-R Widebody NFS Most Wanted"), &opt_gtr_visual, s_sets_gtr, 7);
    static std::string s_azimut_sub;
    {
        const char* aPaint = azimut_paint_names[(opt_azimut_paint_mode >= 0 && opt_azimut_paint_mode < 10) ? opt_azimut_paint_mode : 0];
        s_azimut_sub = opt_azimut_black_roof ? (std::string(aPaint) + " + Чёрная крыша") : std::string(aPaint);
    }
    addCarModCell(CUSTOM_CAR_AZIMUT, "Lada Azimut 2025 (Веста)", formatEpakSubtext(EPAK_AZIMUT, opt_azimut_visual, s_azimut_sub.c_str(), "Замена Сток Весты (или всех авто) на кроссовер Lada Azimut (10 цветов + чёрная крыша)"), &opt_azimut_visual, s_sets_azimut, 8);
    static std::string s_mcb_sub;
    {
        const char* wName = mcboat_wood_names[(opt_mcboat_paint_mode >= 0 && opt_mcboat_paint_mode < 7) ? opt_mcboat_paint_mode : 0];
        s_mcb_sub = opt_mcboat_only_niva ? (std::string("ВКЛ: Сток Нива • ") + wName) : std::string(wName);
    }
    addCarModCell(CUSTOM_CAR_MCBOAT, "DriftBoat MC (Нива)", formatEpakSubtext(EPAK_MCBOAT, opt_mcboat_visual, s_mcb_sub.c_str(), "Замена Сток Нивы (или всех авто) на лодку из Minecraft с дисками Deep-Dish и GT-спойлером"), &opt_mcboat_visual, s_sets_mcboat, 7);
    addCarModCell(CUSTOM_CAR_T34, "Танк Т-34-76 (2K HD)", formatEpakSubtext(EPAK_T34, opt_t34_visual, "ВКЛ: 2K HD • Гусеницы • Башня по камере", "Советский танк Т-34-76 2K HD (Сток): рабочие гусеницы и катки, поворот башни и дула за камерой"), &opt_t34_visual, s_sets_t34, 2);
    addCarModCell(CUSTOM_CAR_COCACOLA, "Coca-Cola Фура 2027 (ГАЗель)", formatEpakSubtext(EPAK_COCACOLA, opt_coca_visual, (opt_coca_only_gazelle ? "ВКЛ: ГАЗель • Фура 9.8м • @ElementMod 2027" : "ВКЛ: Все авто • Фура 9.8м • @ElementMod 2027"), "Замена ГАЗели (или всех авто) на длинную 4-осную новогоднюю фуру Coca-Cola: С Новым Годом 2027, @ElementMod, мерцающая 3D-гирлянда"), &opt_coca_visual, s_sets_coca, 7);
    static std::string s_m3_sub;
    {
        const char* pName = m3_paint_names[(opt_m3_paint_mode >= 0 && opt_m3_paint_mode < 5) ? opt_m3_paint_mode : 0];
        s_m3_sub = (opt_m3_only_2110 ? "ВКЛ: Сток ВАЗ-2110 • " : "ВКЛ: Все авто • ") + std::string(pName) + (opt_m3_physics ? " • Физика M3" : "");
    }
    addCarModCell(CUSTOM_CAR_M3, "BMW M3 G80 Competition (ВАЗ-2110)", formatEpakSubtext(EPAK_M3, opt_m3_visual, s_m3_sub.c_str(), "Замена Сток ВАЗ-2110 (или всех авто) на BMW M3 G80 Competition: карбон, салон, рабочий руль, экраны, задние тормоза + физика M3 (510 л.с. RWD)"), &opt_m3_visual, s_sets_m3, 8);
    static std::string s_rossa_sub;
    {
        const char* rName = rossa_paint_names[(opt_rossa_paint_mode >= 0 && opt_rossa_paint_mode < 3) ? opt_rossa_paint_mode : 2];
        s_rossa_sub = (opt_rossa_only_marussia ? "ВКЛ: Сток Маруся • " : "ВКЛ: Все авто • ") + std::string(rName);
    }
    addCarModCell(CUSTOM_CAR_ROSSA, "Rossa LM GT 2023 (Маруся)", formatEpakSubtext(EPAK_ROSSA, opt_rossa_visual, s_rossa_sub.c_str(), "Замена Сток Маруси (или всех авто) на гиперкар Rossa LM GT Prototype 2023: аэро-обвес, антикрыло, тонировка в круг, 3 фирменные раскраски"), &opt_rossa_visual, s_sets_rossa, 7);
    static std::string s_m8_sub;
    {
        const char* m8Name = m8_paint_names[(opt_m8_paint_mode >= 0 && opt_m8_paint_mode < 5) ? opt_m8_paint_mode : 0];
        s_m8_sub = (opt_m8_only_priora ? "ВКЛ: Сток Приора • " : "ВКЛ: Все авто • ") + std::string(m8Name);
    }
    addCarModCell(CUSTOM_CAR_M8, "BMW M8 F92 Competition (Приора)", formatEpakSubtext(EPAK_M8, opt_m8_visual, s_m8_sub.c_str(), "Замена Сток Приоры (или всех авто) на BMW M8 F92 Coupé Competition: карбон-пакет, салон Sakhir Orange, рабочий руль, экраны M, 5 цветов"), &opt_m8_visual, s_sets_m8, 7);
    addCarModCell(CUSTOM_CAR_SUPRA, "Toyota Supra MK4 F&F Bomex (Химера)", formatEpakSubtext(EPAK_SUPRA, opt_supra_visual, (opt_supra_only_himera ? "ВКЛ: Сток Химера • Fast & Furious Bomex" : "ВКЛ: Все авто • Fast & Furious Bomex"), "Замена Сток Химеры (или всех авто) на легендарную 1994 Toyota Supra MK4 Bomex из Форсажа с оригинальным винилом и салоном"), &opt_supra_visual, s_sets_supra, 6);
    static std::string s_r33_sub;
    {
        const char* r33Name = r33_paint_names[(opt_r33_paint_mode >= 0 && opt_r33_paint_mode < 2) ? opt_r33_paint_mode : 0];
        s_r33_sub = (opt_r33_only_gaz24 ? "ВКЛ: Сток ГАЗ-24 • " : "ВКЛ: Все авто • ") + std::string(r33Name);
    }
    addCarModCell(CUSTOM_CAR_R33, "Nissan Skyline GT-R V-Spec R33 (ГАЗ-24)", formatEpakSubtext(EPAK_R33, opt_r33_visual, s_r33_sub.c_str(), "Замена Сток ГАЗ-24 (или всех авто) на 1997 Nissan Skyline GT-R V-Spec R33: 2 матовых цвета с винилом GT-R, шильдики, правый руль JDM, салон, диски R33 + Brembo Gold"), &opt_r33_visual, s_sets_r33, 7);
    static std::string s_charger_sub;
    {
        const char* chgName = charger_paint_names[(opt_charger_paint_mode == 1) ? 1 : 0];
        s_charger_sub = (opt_charger_only_gaz3102 ? "ВКЛ: Сток ГАЗ-3102 • " : "ВКЛ: Все авто • ") + std::string(chgName);
    }
    addCarModCell(CUSTOM_CAR_CHARGER, "1970 Dodge Charger R/T F&F (ГАЗ-3102)", formatEpakSubtext(EPAK_CHARGER, opt_charger_visual, s_charger_sub.c_str(), "Замена Сток ГАЗ-3102 (или всех авто) на 1970 Dodge Charger R/T из Форсажа: хром-нагнетатель Blower, дрэг-шины Mickey Thompson, глухая тонировка, выбор Матовый / Глянец"), &opt_charger_visual, s_sets_charger, 7);
    addCarModCell(CUSTOM_CAR_S1000RR, "BMW S1000RR 2019 M Motorsport (ВАЗ-2106)", formatEpakSubtext(EPAK_S1000RR, opt_s1000rr_visual, (opt_s1000rr_only_2106 ? "ВКЛ: Сток ВАЗ-2106 • M Motorsport Мат" : "ВКЛ: Все авто • M Motorsport Мат"), "Спортбайк BMW S1000RR 2019: 2 колеса, поворотная вилка, наклон в поворотах (Lean), вилли, мото-физика, мото-камера, 6.5\" TFT, звук мотора Akrapovič"), &opt_s1000rr_visual, s_sets_s1000rr, 7);
    static std::string s_peelp50_sub;
    {
        const char* p50Name = peelp50_paint_names[(opt_peelp50_paint_mode >= 0 && opt_peelp50_paint_mode < 5) ? opt_peelp50_paint_mode : 0];
        s_peelp50_sub = (opt_peelp50_only_oka ? "ВКЛ: Сток ОКА • " : "ВКЛ: Все авто • ") + std::string(p50Name);
    }
    addCarModCell(CUSTOM_CAR_PEELP50, "1962 Peel P50 (ОКА)", formatEpakSubtext(EPAK_PEELP50, opt_peelp50_visual, s_peelp50_sub.c_str(), "Самый маленький серийный автомобиль в мире 1962 Peel P50 (1.37м): 3 рабочих колеса (2 передних поворотных + 1 заднее), салон и рабочий руль, FPV-вид, 5 цветов"), &opt_peelp50_visual, s_sets_peelp50, 4);
    static std::string s_vaz2115_sub;
    {
        const bool isV15Sport = (opt_vaz2115_skin_mode == 1);
        const char* skName = vaz2115_skin_names[isV15Sport ? 1 : 0];
        const char* pmName = vaz2115_paint_names[(opt_vaz2115_paint_mode >= 0 && opt_vaz2115_paint_mode < 8) ? opt_vaz2115_paint_mode : 0];
        s_vaz2115_sub = std::string(isV15Sport ? "Спорт • " : "Обычная • ") + pmName + (opt_vaz2115_only_2114 ? " (ВАЗ-2114)" : " (Все авто)");
        CustomCarModelId v15Kind = isV15Sport ? CUSTOM_CAR_VAZ2115_SPORT : CUSTOM_CAR_VAZ2115;
        EpakModelId v15Epak = isV15Sport ? EPAK_VAZ2115_SPORT : EPAK_VAZ2115;
        (void)skName;
        addCarModCell(v15Kind, "ВАЗ-2115 (Обычная / Спорт) (ВАЗ-2114)", formatEpakSubtext(v15Epak, opt_vaz2115_visual, s_vaz2115_sub.c_str(), "ВАЗ-2115 Самара (выбор скина Обычная Сток / Спорт-обвес + выбор 8 цветов кузова): полный салон, рабочий руль, FPV-вид, номера РФ, штампы / ковка Slik L186S + суппорты Brembo"), &opt_vaz2115_visual, s_sets_vaz2115, 8);
    }
    static std::string s_c219_sub;
    {
        const char* c219Name = c219_paint_names[(opt_c219_paint_mode >= 0 && opt_c219_paint_mode < 5) ? opt_c219_paint_mode : 0];
        s_c219_sub = (opt_c219_only_priora ? "ВКЛ: Сток Приора • " : "ВКЛ: Все авто • ") + std::string(c219Name);
    }
    addCarModCell(CUSTOM_CAR_C219, "Mercedes CLS C219 «Банан» (Приора)", formatEpakSubtext(EPAK_C219, opt_c219_visual, s_c219_sub.c_str(), "Легендарный «Банан» Mercedes-Benz CLS C219 AMG: полный кожаный салон с деревом и приборкой 320 км/ч, рабочий руль, FPV-вид, диски AMG 5-Spoke + тормоза, 5 цветов"), &opt_c219_visual, s_sets_c219, 7);
    addCarModCell(CUSTOM_CAR_PARTA, "Школьная парта V8 (ВАЗ-2106)", formatEpakSubtext(EPAK_PARTA, opt_parta_visual, (opt_parta_only_2106 ? "ВКЛ: Сток ВАЗ-2106 • Парта + Мотор V8" : "ВКЛ: Все авто • Парта + Мотор V8"), "Легендарная школьная парта на колёсах: дубовый стол и 2 стула, огромный мотор спереди, деревянный спойлер, рабочий руль из тетрадки в клеточку, фары ГАЗ-69 и фонари КАМАЗ"), &opt_parta_visual, s_sets_parta, 6);
    static std::string s_kalina_sub;
    {
        const char* klnName = kalina_paint_names[(opt_kalina_paint_mode >= 0 && opt_kalina_paint_mode < 6) ? opt_kalina_paint_mode : 0];
        s_kalina_sub = (opt_kalina_only_oka ? "ВКЛ: Сток ОКА • " : "ВКЛ: Все авто • ") + std::string(klnName);
    }
    addCarModCell(CUSTOM_CAR_KALINA, "LADA Kalina 2 (ОКА)", formatEpakSubtext(EPAK_KALINA, opt_kalina_visual, s_kalina_sub.c_str(), "Замена Сток ОКИ (VAZ_1111) на LADA Kalina 2 хэтчбек: полный салон Kalina 2, рабочий руль, FPV-вид, литые диски KalinaSport, пустые номера, 6 заводских цветов"), &opt_kalina_visual, s_sets_kalina, 7);
    static std::string s_gls600_sub;
    {
        const char* gName = gls600_paint_names[(opt_gls600_paint_mode >= 0 && opt_gls600_paint_mode < 3) ? opt_gls600_paint_mode : 0];
        s_gls600_sub = (opt_gls600_only_aurus ? "ВКЛ: Aurus Komendant • " : "ВКЛ: Все авто • ") + std::string(gName) + (opt_gls600_bounce ? " • BOUNCE ВКЛ" : "");
    }
    addCarModCell(CUSTOM_CAR_GLS600, "Maybach GLS 600 • Bounce (Aurus)", formatEpakSubtext(EPAK_GLS600, opt_gls600_visual, s_gls600_sub.c_str(), "Замена Aurus Komendant на Mercedes-Maybach GLS 600: танцующая подвеска E-ACTIVE BODY CONTROL (синхрон в комнате!), коньячный салон Nappa, HD-экраны MBUX, фиолетовый RGB, кованые диски 23\", 3 цвета"), &opt_gls600_visual, s_sets_gls600, 10);
    static std::string s_granta_fl_sub;
    {
        const char* gflName = granta_fl_paint_names[(opt_granta_fl_paint_mode >= 0 && opt_granta_fl_paint_mode < 6) ? opt_granta_fl_paint_mode : 0];
        s_granta_fl_sub = (opt_granta_fl_only_granta ? "ВКЛ: Сток Гранта • " : "ВКЛ: Все авто • ") + std::string(gflName);
    }
    addCarModCell(CUSTOM_CAR_GRANTA_FL, "LADA Granta FL Drive Active (Гранта)", formatEpakSubtext(EPAK_GRANTA_FL, opt_granta_fl_visual, s_granta_fl_sub.c_str(), "Замена обычной LADA Granta на рестайлинг Granta FL Drive Active: X-образная решётка, полный салон с ромбиками, рабочий руль, FPV-вид, диски Drive Active, 6 заводских цветов"), &opt_granta_fl_visual, s_sets_granta_fl, 7);
    static std::string s_r35_le_sub;
    {
        const char* r35Name = r35_le_paint_names[(opt_r35_le_paint_mode >= 0 && opt_r35_le_paint_mode < 6) ? opt_r35_le_paint_mode : 0];
        s_r35_le_sub = (opt_r35_le_only_himera ? "ВКЛ: Сток Himera Q • " : "ВКЛ: Все авто • ") + std::string(r35Name);
    }
    addCarModCell(CUSTOM_CAR_R35_LE, "Nissan GT-R R35 Limited Edition (Himera)", formatEpakSubtext(EPAK_R35_LE, opt_r35_le_visual, s_r35_le_sub.c_str(), "Nissan GT-R R35 Limited Edition: каркас безопасности, салон GT-R, FPV-вид, диски RAYS GT-M с перфорированными тормозами Brembo, 4 трубы выхлопа, 6 заводских цветов"), &opt_r35_le_visual, s_sets_r35_le, 7);
    static std::string s_m2_sub;
    {
        const char* m2Name = m2_paint_names[(opt_m2_paint_mode >= 0 && opt_m2_paint_mode < 3) ? opt_m2_paint_mode : 0];
        s_m2_sub = (opt_m2_only_2114 ? "ВКЛ: Сток ВАЗ-2114 • " : "ВКЛ: Все авто • ") + std::string(m2Name);
    }
    addCarModCell(CUSTOM_CAR_M2, "BMW M2 Competition GT3 CSL (ВАЗ-2114)", formatEpakSubtext(EPAK_M2, opt_m2_visual, s_m2_sub.c_str(), "2018 BMW M2 Competition GT3/CSL (Сатин): карбоновый Swan-Neck спойлер, сплиттер с титановыми тягами и канарды, 4-плавниковый диффузор + F1 стоп, жёлтые лазерные ДХО CSL и OLED-фонари, бункер-тонировка, 3 сатиновых скина (Белый, Чёрный, Винил Stealth Gold)"), &opt_m2_visual, s_sets_m2, 7);

    if (isProPlusAuthorized()) {
        appendMapModCells();
    }
}

static void actRoomCopyName();
static void actRoomCopyPassword();
static void actRoomToggleVisible();
static void actRoomToggleOpen();

static const char* ram_player_names[16];

static void appendRoomTabCells(cell* c, int& n) {
    if (btn_room_apply_max_players) {
        btn_room_apply_max_players = false;
        int mp = (int)lroundf(opt_room_custom_max_players);
        if (mp < 1) mp = 1;
        if (mp > 199) mp = 199;
        g_room_cmd_set_max_players.store(mp, std::memory_order_release);
    }

    RoomLiveInfo ri;
    {
        std::lock_guard<std::mutex> lock(g_roomInfoMutex);
        ri = g_roomInfo;
    }

    static std::string s_room_name_desc;
    static std::string s_room_players_desc;
    static std::string s_room_vis_desc;
    static std::string s_room_open_desc;
    static std::string s_room_pass_desc;
    static std::string s_room_ping_desc;
    static std::string s_room_max_desc;

    if (ri.inRoom) {
        s_room_name_desc = ri.name.empty() ? "(без имени)" : (ri.name + " (тап — скопировать)");
        s_room_players_desc = std::to_string(ri.playerCount) + " из " + std::to_string(ri.maxPlayers) + " макс.";
        s_room_vis_desc = ri.isVisible ? "ДА — видна всем (нажми чтобы скрыть)" : "НЕТ — скрыта из списка (нажми чтобы показать)";
        s_room_open_desc = ri.isOpen ? "ДА — открыта для входа (нажми чтобы закрыть)" : "НЕТ — закрыта (нажми чтобы открыть)";
        s_room_pass_desc = ri.password.empty() ? "Пароля нет (свободный вход)" : ("Пароль: " + ri.password + " (тап — скопировать)");
    } else {
        s_room_name_desc = "Вы сейчас не в комнате";
        s_room_players_desc = "Нет активной комнаты";
        s_room_vis_desc = "Зайди в комнату для просмотра/смены";
        s_room_open_desc = "Зайди в комнату для просмотра/смены";
        s_room_pass_desc = "Зайди в комнату для просмотра";
    }
    s_room_ping_desc = formatPingText(ri.connected, ri.pingMs);

    int targetMp = (int)lroundf(opt_room_custom_max_players);
    if (targetMp < 1) targetMp = 1;
    if (targetMp > 199) targetMp = 199;
    s_room_max_desc = std::string(opt_room_custom_max_on_create ? "При создании: ВКЛ" : "При создании: ВЫКЛ") +
                      " • Лимит: " + std::to_string(targetMp) + " чел.";

    c[n++] = { "Название комнаты", s_room_name_desc.c_str(), NULL, NULL, 0, actRoomCopyName, fa::id_card };
    c[n++] = { "Игроки в комнате", s_room_players_desc.c_str(), NULL, NULL, 0, NULL, fa::users };
    cell& pingCell = c[n++];
    pingCell = { "Пинг", s_room_ping_desc.c_str(), NULL, NULL, 0, NULL, fa::tachometer };
    pingCell.desc_col = getPingColor(ri.connected, ri.pingMs);
    c[n++] = { "Видна в списке", s_room_vis_desc.c_str(), NULL, NULL, 0, actRoomToggleVisible, ri.isVisible ? fa::eye : fa::eye_slash };
    c[n++] = { "Можно ли зайти в комнату", s_room_open_desc.c_str(), NULL, NULL, 0, actRoomToggleOpen, ri.isOpen ? fa::unlock : fa::lock };
    c[n++] = { "Пароль комнаты", s_room_pass_desc.c_str(), NULL, NULL, 0, actRoomCopyPassword, fa::key };
    cell& maxCell = c[n++];
    maxCell = { "Кастом макс. игроков (до 199)", s_room_max_desc.c_str(), NULL, s_sets_room_max, 2, NULL, fa::sliders_h };
    maxCell.always_open = true;
}
static std::string ram_player_buf[16];
static int s_last_selected_ram_viewid = -1;
static int s_last_selected_viewid = -1;
static const char* trail_color_names[6] = { "Радужный RGB", "Неоновый Cyan", "Огненный Red", "Золотой Gold", "Призрачный Purple", "Матрица Green" };
static const char* manual_ui_style_names[2] = { "H-Кулиса (5-ступ + N + R)", "Секвенталка (+ / - / N / R)" };
static const char* manual_clutch_mode_names[2] = { "Строго со сцеплением", "Полуавтомат (Помощь)" };
static const char* clutch_input_mode_names[2] = { "Педаль (Нажал = Выжал)", "Ползунок (По высоте 0-100%)" };
static const char* manual_layout_preset_names[2] = { "Справа у педалей (Реализм)", "Сцепление слева (2 пальца)" };
static void fill_sets() {
    s_sets_spider[0]            = { "Сила прижима к стенам", SET_SLIDER, NULL, &opt_spider_force, NULL, 0, NULL, 15.0f, 80.0f, 1.0f, NULL };
    s_sets_spider[1]            = { "Скорость заезда на стену", SET_SLIDER, NULL, &opt_spider_turn_speed, NULL, 0, NULL, 6.0f, 28.0f, 1.0f, NULL };
    s_sets_spider[2]            = { "Авто-заезд на стенки", SET_BOOL, &opt_spider_auto_climb, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_spider[3]            = { "Поворот камеры по стенам", SET_BOOL, &opt_spider_camera, NULL, NULL, 0, NULL, 0, 0, 0, NULL };

    s_sets_god_flight[0]        = { "Скорость полёта", SET_SLIDER, NULL, &opt_god_flight_speed, NULL, 0, NULL, 5.0f, 200.0f, 1.0f, NULL };
    s_sets_god_flight[1]        = { "Скорость высоты", SET_SLIDER, NULL, &opt_god_flight_vert_speed, NULL, 0, NULL, 5.0f, 120.0f, 1.0f, NULL };
    s_sets_god_flight[2]        = { "Скорость поворота", SET_SLIDER, NULL, &opt_god_flight_turn_speed, NULL, 0, NULL, 20.0f, 300.0f, 5.0f, NULL };
    s_sets_aura[0]              = { "Сила пламени и света", SET_SLIDER, NULL, &opt_purple_aura_power, NULL, 0, NULL, 0.5f, 2.0f, 0.1f, NULL };
    s_sets_gold_led[0]          = { "Стиль покраски (PBR)", SET_TYPE, NULL, NULL, &opt_body_shader_style, 6, body_shader_style_names, 0, 0, 0, NULL };
    s_sets_gold_led[1]          = { "Металл и глянец", SET_SLIDER, NULL, &opt_gold_led_power, NULL, 0, NULL, 0.20f, 1.00f, 0.02f, NULL };
    s_sets_gold_led[2]          = { "Глубина перелива", SET_SLIDER, NULL, &opt_body_shader_rim, NULL, 0, NULL, 0.00f, 1.00f, 0.05f, NULL };
    s_sets_gold_led[3]          = { "Масштаб текстуры", SET_SLIDER, NULL, &opt_gold_led_tiling, NULL, 0, NULL, 1.0f, 12.0f, 0.5f, NULL };
    s_sets_gold_led[4]          = { "Подсветка вокруг авто", SET_BOOL, &opt_body_shader_glow, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_tron_floor[0]        = { "Скорость пульсации пола", SET_SLIDER, NULL, &opt_tron_floor_speed, NULL, 0, NULL, 0.0f, 3.0f, 0.1f, NULL };
    s_sets_merc[0]              = { "Только 2107 Баклажан 2.0", SET_BOOL, &opt_merc_only_baklajan, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_merc[1]              = { "Цвет / Покрытие кузова", SET_TYPE, NULL, NULL, &opt_merc_paint_mode, 2, merc_paint_names, 0, 0, 0, NULL };
    s_sets_merc[2]              = { "Замена колёс (Диски)", SET_BOOL, &opt_merc_wheels, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_merc[3]              = { "Клиренс (Посадка Y)", SET_SLIDER, NULL, &opt_merc_ride_y, NULL, 0, NULL, -0.35f, 0.35f, 0.01f, NULL };
    s_sets_merc[4]              = { "Масштаб кузова", SET_SLIDER, NULL, &opt_merc_scale, NULL, 0, NULL, 0.75f, 1.35f, 0.01f, NULL };
    s_sets_merc[5]              = { "Размер колёс", SET_SLIDER, NULL, &opt_merc_wheel_scale, NULL, 0, NULL, 0.70f, 1.35f, 0.01f, NULL };
    s_sets_merc[6]              = { "Вылет колёс (Offset)", SET_SLIDER, NULL, &opt_merc_wheel_offset, NULL, 0, NULL, -0.25f, 0.25f, 0.01f, NULL };
    s_sets_jeep[0]              = { "Только Сток ОКА (VAZ 1111)", SET_BOOL, &opt_jeep_only_oka, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_jeep[1]              = { "Цвет кузова Jeep", SET_TYPE, NULL, NULL, &opt_jeep_paint_mode, 2, jeep_paint_names, 0, 0, 0, NULL };
    s_sets_jeep[2]              = { "Замена колёс (Beadlock)", SET_BOOL, &opt_jeep_wheels, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_jeep[3]              = { "Клиренс (Лифт Y)", SET_SLIDER, NULL, &opt_jeep_ride_y, NULL, 0, NULL, -0.35f, 0.35f, 0.01f, NULL };
    s_sets_jeep[4]              = { "Масштаб кузова", SET_SLIDER, NULL, &opt_jeep_scale, NULL, 0, NULL, 0.75f, 1.35f, 0.01f, NULL };
    s_sets_jeep[5]              = { "Размер колёс", SET_SLIDER, NULL, &opt_jeep_wheel_scale, NULL, 0, NULL, 0.70f, 1.35f, 0.01f, NULL };
    s_sets_jeep[6]              = { "Вылет колёс (Offset)", SET_SLIDER, NULL, &opt_jeep_wheel_offset, NULL, 0, NULL, -0.25f, 0.25f, 0.01f, NULL };
    s_sets_c37[0]               = { "Только ГАЗ-24 Бизон", SET_BOOL, &opt_c37_only_bizon, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_c37[1]               = { "Замена колёс (Sport)", SET_BOOL, &opt_c37_wheels, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_c37[2]               = { "Клиренс (Посадка Y)", SET_SLIDER, NULL, &opt_c37_ride_y, NULL, 0, NULL, -0.35f, 0.35f, 0.01f, NULL };
    s_sets_c37[3]               = { "Масштаб кузова", SET_SLIDER, NULL, &opt_c37_scale, NULL, 0, NULL, 0.75f, 1.35f, 0.01f, NULL };
    s_sets_c37[4]               = { "Размер колёс", SET_SLIDER, NULL, &opt_c37_wheel_scale, NULL, 0, NULL, 0.70f, 1.35f, 0.01f, NULL };
    s_sets_c37[5]               = { "Вылет колёс (Offset)", SET_SLIDER, NULL, &opt_c37_wheel_offset, NULL, 0, NULL, -0.25f, 0.25f, 0.01f, NULL };
    s_sets_cls[0]               = { "Только Сток Приора (Priora)", SET_BOOL, &opt_cls_only_priora, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_cls[1]               = { "Цвет кузова CLS C218", SET_TYPE, NULL, NULL, &opt_cls_paint_mode, 2, cls_paint_names, 0, 0, 0, NULL };
    s_sets_cls[2]               = { "Замена колёс (E63 AMG)", SET_BOOL, &opt_cls_wheels, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_cls[3]               = { "Клиренс (Посадка Y)", SET_SLIDER, NULL, &opt_cls_ride_y, NULL, 0, NULL, -0.35f, 0.35f, 0.01f, NULL };
    s_sets_cls[4]               = { "Масштаб кузова", SET_SLIDER, NULL, &opt_cls_scale, NULL, 0, NULL, 0.75f, 1.35f, 0.01f, NULL };
    s_sets_cls[5]               = { "Размер колёс", SET_SLIDER, NULL, &opt_cls_wheel_scale, NULL, 0, NULL, 0.70f, 1.35f, 0.01f, NULL };
    s_sets_cls[6]               = { "Вылет колёс (Offset)", SET_SLIDER, NULL, &opt_cls_wheel_offset, NULL, 0, NULL, -0.25f, 0.25f, 0.01f, NULL };
    s_sets_s65[0]               = { "Только Сток Веста (Vesta)", SET_BOOL, &opt_s65_only_vesta, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_s65[1]               = { "Цвет кузова S65 W222", SET_TYPE, NULL, NULL, &opt_s65_paint_mode, 2, s65_paint_names, 0, 0, 0, NULL };
    s_sets_s65[2]               = { "Замена колёс (S65 AMG)", SET_BOOL, &opt_s65_wheels, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_s65[3]               = { "Клиренс (Посадка Y)", SET_SLIDER, NULL, &opt_s65_ride_y, NULL, 0, NULL, -0.35f, 0.35f, 0.01f, NULL };
    s_sets_s65[4]               = { "Масштаб кузова", SET_SLIDER, NULL, &opt_s65_scale, NULL, 0, NULL, 0.75f, 1.35f, 0.01f, NULL };
    s_sets_s65[5]               = { "Размер колёс", SET_SLIDER, NULL, &opt_s65_wheel_scale, NULL, 0, NULL, 0.70f, 1.35f, 0.01f, NULL };
    s_sets_s65[6]               = { "Вылет колёс (Offset)", SET_SLIDER, NULL, &opt_s65_wheel_offset, NULL, 0, NULL, -0.25f, 0.25f, 0.01f, NULL };
    s_sets_camry[0]             = { "Только Сток Гранта (Granta)", SET_BOOL, &opt_camry_only_granta, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_camry[1]             = { "Цвет кузова Camry 2020", SET_TYPE, NULL, NULL, &opt_camry_paint_mode, 2, camry_paint_names, 0, 0, 0, NULL };
    s_sets_camry[2]             = { "Замена колёс (Camry)", SET_BOOL, &opt_camry_wheels, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_camry[3]             = { "Клиренс (Посадка Y)", SET_SLIDER, NULL, &opt_camry_ride_y, NULL, 0, NULL, -0.35f, 0.35f, 0.01f, NULL };
    s_sets_camry[4]             = { "Масштаб кузова", SET_SLIDER, NULL, &opt_camry_scale, NULL, 0, NULL, 0.75f, 1.35f, 0.01f, NULL };
    s_sets_camry[5]             = { "Размер колёс", SET_SLIDER, NULL, &opt_camry_wheel_scale, NULL, 0, NULL, 0.70f, 1.35f, 0.01f, NULL };
    s_sets_camry[6]             = { "Вылет колёс (Offset)", SET_SLIDER, NULL, &opt_camry_wheel_offset, NULL, 0, NULL, -0.25f, 0.25f, 0.01f, NULL };
    s_sets_e34[0]               = { "Только Сток 21099 (VAZ_21099)", SET_BOOL, &opt_e34_only_21099, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_e34[1]               = { "Цвет кузова BMW E34", SET_TYPE, NULL, NULL, &opt_e34_paint_mode, 2, e34_paint_names, 0, 0, 0, NULL };
    s_sets_e34[2]               = { "Замена колёс (BBS RS)", SET_BOOL, &opt_e34_wheels, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_e34[3]               = { "Клиренс (Посадка Y)", SET_SLIDER, NULL, &opt_e34_ride_y, NULL, 0, NULL, -0.35f, 0.35f, 0.01f, NULL };
    s_sets_e34[4]               = { "Масштаб кузова", SET_SLIDER, NULL, &opt_e34_scale, NULL, 0, NULL, 0.75f, 1.35f, 0.01f, NULL };
    s_sets_e34[5]               = { "Размер колёс", SET_SLIDER, NULL, &opt_e34_wheel_scale, NULL, 0, NULL, 0.70f, 1.35f, 0.01f, NULL };
    s_sets_e34[6]               = { "Вылет колёс (Offset)", SET_SLIDER, NULL, &opt_e34_wheel_offset, NULL, 0, NULL, -0.25f, 0.25f, 0.01f, NULL };
    s_sets_gt3[0]               = { "Только Сток Маруся (Marussia)", SET_BOOL, &opt_gt3_only_marussia, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_gt3[1]               = { "Покрытие AMG GT3 Red Bull", SET_TYPE, NULL, NULL, &opt_gt3_paint_mode, 2, gt3_paint_names, 0, 0, 0, NULL };
    s_sets_gt3[2]               = { "Замена колёс (AMG CenterLock)", SET_BOOL, &opt_gt3_wheels, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_gt3[3]               = { "Клиренс (Посадка Y)", SET_SLIDER, NULL, &opt_gt3_ride_y, NULL, 0, NULL, -0.35f, 0.35f, 0.01f, NULL };
    s_sets_gt3[4]               = { "Масштаб кузова", SET_SLIDER, NULL, &opt_gt3_scale, NULL, 0, NULL, 0.75f, 1.35f, 0.01f, NULL };
    s_sets_gt3[5]               = { "Размер колёс", SET_SLIDER, NULL, &opt_gt3_wheel_scale, NULL, 0, NULL, 0.70f, 1.35f, 0.01f, NULL };
    s_sets_gt3[6]               = { "Вылет колёс (Offset)", SET_SLIDER, NULL, &opt_gt3_wheel_offset, NULL, 0, NULL, -0.25f, 0.25f, 0.01f, NULL };
    s_sets_m5[0]                = { "Только Сток ГАЗ-3102 (GAZ_3102)", SET_BOOL, &opt_m5_only_gaz3102, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_m5[1]                = { "Цвет кузова BMW M5 F90", SET_TYPE, NULL, NULL, &opt_m5_paint_mode, 2, m5_paint_names, 0, 0, 0, NULL };
    s_sets_m5[2]                = { "Замена колёс (M Competition)", SET_BOOL, &opt_m5_wheels, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_m5[3]                = { "Клиренс (Посадка Y)", SET_SLIDER, NULL, &opt_m5_ride_y, NULL, 0, NULL, -0.35f, 0.35f, 0.01f, NULL };
    s_sets_m5[4]                = { "Масштаб кузова", SET_SLIDER, NULL, &opt_m5_scale, NULL, 0, NULL, 0.75f, 1.35f, 0.01f, NULL };
    s_sets_m5[5]                = { "Размер колёс", SET_SLIDER, NULL, &opt_m5_wheel_scale, NULL, 0, NULL, 0.70f, 1.35f, 0.01f, NULL };
    s_sets_m5[6]                = { "Вылет колёс (Offset)", SET_SLIDER, NULL, &opt_m5_wheel_offset, NULL, 0, NULL, -0.25f, 0.25f, 0.01f, NULL };
    s_sets_m3[0]                = { "Только Сток ВАЗ-2110 (VAZ_2110)", SET_BOOL, &opt_m3_only_2110, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_m3[1]                = { "Физика BMW M3 Competition (510 л.с. RWD)", SET_BOOL, &opt_m3_physics, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_m3[2]                = { "Цвет кузова BMW M3 G80", SET_TYPE, NULL, NULL, &opt_m3_paint_mode, 5, m3_paint_names, 0, 0, 0, NULL };
    s_sets_m3[3]                = { "Замена колёс (M + Задние тормоза)", SET_BOOL, &opt_m3_wheels, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_m3[4]                = { "Клиренс (Посадка Y)", SET_SLIDER, NULL, &opt_m3_ride_y, NULL, 0, NULL, -0.35f, 0.35f, 0.01f, NULL };
    s_sets_m3[5]                = { "Масштаб кузова", SET_SLIDER, NULL, &opt_m3_scale, NULL, 0, NULL, 0.75f, 1.35f, 0.01f, NULL };
    s_sets_m3[6]                = { "Размер колёс", SET_SLIDER, NULL, &opt_m3_wheel_scale, NULL, 0, NULL, 0.70f, 1.35f, 0.01f, NULL };
    s_sets_m3[7]                = { "Вылет колёс (Offset)", SET_SLIDER, NULL, &opt_m3_wheel_offset, NULL, 0, NULL, -0.25f, 0.25f, 0.01f, NULL };
    s_sets_rossa[0]             = { "Только Сток Маруся (Marussia)", SET_BOOL, &opt_rossa_only_marussia, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_rossa[1]             = { "Раскраска Rossa LM GT", SET_TYPE, NULL, NULL, &opt_rossa_paint_mode, 3, rossa_paint_names, 0, 0, 0, NULL };
    s_sets_rossa[2]             = { "Замена колёс (Rossa Aero + Суппорты)", SET_BOOL, &opt_rossa_wheels, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_rossa[3]             = { "Клиренс (Посадка Y)", SET_SLIDER, NULL, &opt_rossa_ride_y, NULL, 0, NULL, -0.35f, 0.35f, 0.01f, NULL };
    s_sets_rossa[4]             = { "Масштаб кузова", SET_SLIDER, NULL, &opt_rossa_scale, NULL, 0, NULL, 0.75f, 1.35f, 0.01f, NULL };
    s_sets_rossa[5]             = { "Размер колёс", SET_SLIDER, NULL, &opt_rossa_wheel_scale, NULL, 0, NULL, 0.70f, 1.35f, 0.01f, NULL };
    s_sets_rossa[6]             = { "Вылет колёс (Offset)", SET_SLIDER, NULL, &opt_rossa_wheel_offset, NULL, 0, NULL, -0.25f, 0.25f, 0.01f, NULL };
    s_sets_m8[0]                = { "Только Сток Приора (Priora)", SET_BOOL, &opt_m8_only_priora, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_m8[1]                = { "Цвет кузова BMW M8 F92", SET_TYPE, NULL, NULL, &opt_m8_paint_mode, 5, m8_paint_names, 0, 0, 0, NULL };
    s_sets_m8[2]                = { "Замена колёс (M 813M + Суппорты)", SET_BOOL, &opt_m8_wheels, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_m8[3]                = { "Клиренс (Посадка Y)", SET_SLIDER, NULL, &opt_m8_ride_y, NULL, 0, NULL, -0.35f, 0.35f, 0.01f, NULL };
    s_sets_m8[4]                = { "Масштаб кузова", SET_SLIDER, NULL, &opt_m8_scale, NULL, 0, NULL, 0.75f, 1.35f, 0.01f, NULL };
    s_sets_m8[5]                = { "Размер колёс", SET_SLIDER, NULL, &opt_m8_wheel_scale, NULL, 0, NULL, 0.70f, 1.35f, 0.01f, NULL };
    s_sets_m8[6]                = { "Вылет колёс (Offset)", SET_SLIDER, NULL, &opt_m8_wheel_offset, NULL, 0, NULL, -0.25f, 0.25f, 0.01f, NULL };
    s_sets_supra[0]             = { "Только Сток Химера (Himera)", SET_BOOL, &opt_supra_only_himera, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_supra[1]             = { "Замена колёс (RacingHart M5)", SET_BOOL, &opt_supra_wheels, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_supra[2]             = { "Клиренс (Посадка Y)", SET_SLIDER, NULL, &opt_supra_ride_y, NULL, 0, NULL, -0.35f, 0.35f, 0.01f, NULL };
    s_sets_supra[3]             = { "Масштаб кузова", SET_SLIDER, NULL, &opt_supra_scale, NULL, 0, NULL, 0.75f, 1.35f, 0.01f, NULL };
    s_sets_supra[4]             = { "Размер колёс", SET_SLIDER, NULL, &opt_supra_wheel_scale, NULL, 0, NULL, 0.70f, 1.35f, 0.01f, NULL };
    s_sets_supra[5]             = { "Вылет колёс (Offset)", SET_SLIDER, NULL, &opt_supra_wheel_offset, NULL, 0, NULL, -0.25f, 0.25f, 0.01f, NULL };
    s_sets_r33[0]               = { "Только Сток ГАЗ-24 (GAZ_24)", SET_BOOL, &opt_r33_only_gaz24, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_r33[1]               = { "Цвет кузова Skyline GT-R R33", SET_TYPE, NULL, NULL, &opt_r33_paint_mode, 2, r33_paint_names, 0, 0, 0, NULL };
    s_sets_r33[2]               = { "Замена колёс (R33 GT-R + Brembo Gold)", SET_BOOL, &opt_r33_wheels, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_r33[3]               = { "Клиренс (Посадка Y)", SET_SLIDER, NULL, &opt_r33_ride_y, NULL, 0, NULL, -0.35f, 0.35f, 0.01f, NULL };
    s_sets_r33[4]               = { "Масштаб кузова", SET_SLIDER, NULL, &opt_r33_scale, NULL, 0, NULL, 0.75f, 1.35f, 0.01f, NULL };
    s_sets_r33[5]               = { "Размер колёс", SET_SLIDER, NULL, &opt_r33_wheel_scale, NULL, 0, NULL, 0.70f, 1.35f, 0.01f, NULL };
    s_sets_r33[6]               = { "Вылет колёс (Offset)", SET_SLIDER, NULL, &opt_r33_wheel_offset, NULL, 0, NULL, -0.25f, 0.25f, 0.01f, NULL };
    s_sets_charger[0]           = { "Только Сток ГАЗ-3102 (GAZ_3102)", SET_BOOL, &opt_charger_only_gaz3102, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_charger[1]           = { "Покрытие Dodge Charger R/T", SET_TYPE, NULL, NULL, &opt_charger_paint_mode, 2, charger_paint_names, 0, 0, 0, NULL };
    s_sets_charger[2]           = { "Замена колёс (American Racing + M/T)", SET_BOOL, &opt_charger_wheels, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_charger[3]           = { "Клиренс (Посадка Y)", SET_SLIDER, NULL, &opt_charger_ride_y, NULL, 0, NULL, -0.35f, 0.35f, 0.01f, NULL };
    s_sets_charger[4]           = { "Масштаб кузова", SET_SLIDER, NULL, &opt_charger_scale, NULL, 0, NULL, 0.75f, 1.35f, 0.01f, NULL };
    s_sets_charger[5]           = { "Размер колёс", SET_SLIDER, NULL, &opt_charger_wheel_scale, NULL, 0, NULL, 0.70f, 1.35f, 0.01f, NULL };
    s_sets_charger[6]           = { "Вылет колёс (Offset)", SET_SLIDER, NULL, &opt_charger_wheel_offset, NULL, 0, NULL, -0.25f, 0.25f, 0.01f, NULL };
    s_sets_s1000rr[0]           = { "Только Сток ВАЗ-2106 (VAZ_2106)", SET_BOOL, &opt_s1000rr_only_2106, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_s1000rr[1]           = { "Мото-физика (207 л.с. + Lean + Вилли)", SET_BOOL, &opt_s1000rr_physics, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_s1000rr[2]           = { "Мото-камера (3-е лицо + Шлем FPV)", SET_BOOL, &opt_s1000rr_moto_cam, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_s1000rr[3]           = { "Звук мотора S1000RR (Akrapovič)", SET_BOOL, &opt_s1000rr_sound, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_s1000rr[4]           = { "Громкость звука мотора", SET_SLIDER, NULL, &opt_s1000rr_sound_vol, NULL, 0, NULL, 0.10f, 1.00f, 0.05f, NULL };
    s_sets_s1000rr[5]           = { "Посадка байка Y", SET_SLIDER, NULL, &opt_s1000rr_ride_y, NULL, 0, NULL, -0.35f, 0.35f, 0.01f, NULL };
    s_sets_s1000rr[6]           = { "Масштаб мотоцикла", SET_SLIDER, NULL, &opt_s1000rr_scale, NULL, 0, NULL, 0.75f, 1.45f, 0.01f, NULL };
    s_sets_peelp50[0]           = { "Только Сток ОКА (VAZ_1111)", SET_BOOL, &opt_peelp50_only_oka, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_peelp50[1]           = { "Цвет кузова Peel P50", SET_TYPE, NULL, NULL, &opt_peelp50_paint_mode, 5, peelp50_paint_names, 0, 0, 0, NULL };
    s_sets_peelp50[2]           = { "Клиренс (Посадка Y)", SET_SLIDER, NULL, &opt_peelp50_ride_y, NULL, 0, NULL, -0.35f, 0.35f, 0.01f, NULL };
    s_sets_peelp50[3]           = { "Масштаб микрокара", SET_SLIDER, NULL, &opt_peelp50_scale, NULL, 0, NULL, 0.70f, 1.60f, 0.01f, NULL };
    s_sets_vaz2115[0]           = { "Только Сток ВАЗ-2114 (VAZ_2114)", SET_BOOL, &opt_vaz2115_only_2114, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_vaz2115[1]           = { "Скин ВАЗ-2115 (Обычная / Спорт)", SET_TYPE, NULL, NULL, &opt_vaz2115_skin_mode, 2, vaz2115_skin_names, 0, 0, 0, NULL };
    s_sets_vaz2115[2]           = { "Цвет кузова ВАЗ-2115", SET_TYPE, NULL, NULL, &opt_vaz2115_paint_mode, 8, vaz2115_paint_names, 0, 0, 0, NULL };
    s_sets_vaz2115[3]           = { "Замена колёс (Штампы / Slik L186S)", SET_BOOL, &opt_vaz2115_wheels, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_vaz2115[4]           = { "Клиренс (Посадка Y)", SET_SLIDER, NULL, &opt_vaz2115_ride_y, NULL, 0, NULL, -0.35f, 0.35f, 0.01f, NULL };
    s_sets_vaz2115[5]           = { "Масштаб кузова", SET_SLIDER, NULL, &opt_vaz2115_scale, NULL, 0, NULL, 0.75f, 1.35f, 0.01f, NULL };
    s_sets_vaz2115[6]           = { "Размер колёс", SET_SLIDER, NULL, &opt_vaz2115_wheel_scale, NULL, 0, NULL, 0.70f, 1.35f, 0.01f, NULL };
    s_sets_vaz2115[7]           = { "Вылет колёс (Offset)", SET_SLIDER, NULL, &opt_vaz2115_wheel_offset, NULL, 0, NULL, -0.25f, 0.25f, 0.01f, NULL };
    s_sets_c219[0]              = { "Только Сток Приора (Lada_Priora)", SET_BOOL, &opt_c219_only_priora, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_c219[1]              = { "Цвет кузова CLS C219 «Банан»", SET_TYPE, NULL, NULL, &opt_c219_paint_mode, 5, c219_paint_names, 0, 0, 0, NULL };
    s_sets_c219[2]              = { "Замена колёс (AMG 5-Spoke + Тормоза)", SET_BOOL, &opt_c219_wheels, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_c219[3]              = { "Клиренс (Посадка Y)", SET_SLIDER, NULL, &opt_c219_ride_y, NULL, 0, NULL, -0.35f, 0.35f, 0.01f, NULL };
    s_sets_c219[4]              = { "Масштаб кузова", SET_SLIDER, NULL, &opt_c219_scale, NULL, 0, NULL, 0.75f, 1.35f, 0.01f, NULL };
    s_sets_c219[5]              = { "Размер колёс", SET_SLIDER, NULL, &opt_c219_wheel_scale, NULL, 0, NULL, 0.70f, 1.35f, 0.01f, NULL };
    s_sets_c219[6]              = { "Вылет колёс (Offset)", SET_SLIDER, NULL, &opt_c219_wheel_offset, NULL, 0, NULL, -0.25f, 0.25f, 0.01f, NULL };
    s_sets_parta[0]             = { "Только Сток ВАЗ-2106 (VAZ_2106)", SET_BOOL, &opt_parta_only_2106, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_parta[1]             = { "Замена колёс (Штампы)", SET_BOOL, &opt_parta_wheels, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_parta[2]             = { "Клиренс (Посадка Y)", SET_SLIDER, NULL, &opt_parta_ride_y, NULL, 0, NULL, -0.35f, 0.35f, 0.01f, NULL };
    s_sets_parta[3]             = { "Масштаб парты", SET_SLIDER, NULL, &opt_parta_scale, NULL, 0, NULL, 0.70f, 1.40f, 0.01f, NULL };
    s_sets_parta[4]             = { "Размер колёс", SET_SLIDER, NULL, &opt_parta_wheel_scale, NULL, 0, NULL, 0.70f, 1.35f, 0.01f, NULL };
    s_sets_parta[5]             = { "Вылет колёс (Offset)", SET_SLIDER, NULL, &opt_parta_wheel_offset, NULL, 0, NULL, -0.25f, 0.25f, 0.01f, NULL };
    s_sets_kalina[0]            = { "Только Сток ОКА (VAZ_1111)", SET_BOOL, &opt_kalina_only_oka, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_kalina[1]            = { "Цвет кузова LADA Kalina 2", SET_TYPE, NULL, NULL, &opt_kalina_paint_mode, 6, kalina_paint_names, 0, 0, 0, NULL };
    s_sets_kalina[2]            = { "Замена колёс (Литьё KalinaSport)", SET_BOOL, &opt_kalina_wheels, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_kalina[3]            = { "Клиренс (Посадка Y)", SET_SLIDER, NULL, &opt_kalina_ride_y, NULL, 0, NULL, -0.35f, 0.35f, 0.01f, NULL };
    s_sets_kalina[4]            = { "Масштаб кузова", SET_SLIDER, NULL, &opt_kalina_scale, NULL, 0, NULL, 0.75f, 1.35f, 0.01f, NULL };
    s_sets_kalina[5]            = { "Размер колёс", SET_SLIDER, NULL, &opt_kalina_wheel_scale, NULL, 0, NULL, 0.70f, 1.35f, 0.01f, NULL };
    s_sets_kalina[6]            = { "Вылет колёс (Offset)", SET_SLIDER, NULL, &opt_kalina_wheel_offset, NULL, 0, NULL, -0.25f, 0.25f, 0.01f, NULL };
    s_sets_x7[0]                = { "Только Сток ОКА (VAZ_1111)", SET_BOOL, &opt_x7_only_oka, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_x7[1]                = { "Цвет кузова BMW X7", SET_TYPE, NULL, NULL, &opt_x7_paint_mode, 6, x7_paint_names, 0, 0, 0, NULL };
    s_sets_x7[2]                = { "Замена колёс (BMW 22\" M Sport)", SET_BOOL, &opt_x7_wheels, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_x7[3]                = { "Клиренс (Посадка Y)", SET_SLIDER, NULL, &opt_x7_ride_y, NULL, 0, NULL, -0.35f, 0.35f, 0.01f, NULL };
    s_sets_x7[4]                = { "Масштаб кузова", SET_SLIDER, NULL, &opt_x7_scale, NULL, 0, NULL, 0.75f, 1.35f, 0.01f, NULL };
    s_sets_x7[5]                = { "Размер колёс", SET_SLIDER, NULL, &opt_x7_wheel_scale, NULL, 0, NULL, 0.70f, 1.35f, 0.01f, NULL };
    s_sets_x7[6]                = { "Вылет колёс (Offset)", SET_SLIDER, NULL, &opt_x7_wheel_offset, NULL, 0, NULL, -0.25f, 0.25f, 0.01f, NULL };
    s_sets_gls600[0]            = { "Только Сток Aurus Komendant", SET_BOOL, &opt_gls600_only_aurus, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_gls600[1]            = { "Цвет кузова Maybach GLS 600", SET_TYPE, NULL, NULL, &opt_gls600_paint_mode, 3, gls600_paint_names, 0, 0, 0, NULL };
    s_sets_gls600[2]            = { "Танцующая подвеска (Bounce Mode)", SET_BOOL, &opt_gls600_bounce, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_gls600[3]            = { "Высота прыжка подвески", SET_SLIDER, NULL, &opt_gls600_bounce_amp, NULL, 0, NULL, 0.08f, 0.42f, 0.01f, NULL };
    s_sets_gls600[4]            = { "Скорость танца (ритм Гц)", SET_SLIDER, NULL, &opt_gls600_bounce_speed, NULL, 0, NULL, 0.80f, 3.50f, 0.05f, NULL };
    s_sets_gls600[5]            = { "Замена колёс (Maybach 23\" Ковка)", SET_BOOL, &opt_gls600_wheels, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_gls600[6]            = { "Клиренс (Посадка Y)", SET_SLIDER, NULL, &opt_gls600_ride_y, NULL, 0, NULL, -0.35f, 0.35f, 0.01f, NULL };
    s_sets_gls600[7]            = { "Масштаб кузова", SET_SLIDER, NULL, &opt_gls600_scale, NULL, 0, NULL, 0.75f, 1.35f, 0.01f, NULL };
    s_sets_gls600[8]            = { "Размер колёс", SET_SLIDER, NULL, &opt_gls600_wheel_scale, NULL, 0, NULL, 0.70f, 1.35f, 0.01f, NULL };
    s_sets_gls600[9]            = { "Вылет колёс (Offset)", SET_SLIDER, NULL, &opt_gls600_wheel_offset, NULL, 0, NULL, -0.25f, 0.25f, 0.01f, NULL };
    s_sets_granta_fl[0]         = { "Только Сток Гранта (LADA_Granta)", SET_BOOL, &opt_granta_fl_only_granta, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_granta_fl[1]         = { "Цвет кузова LADA Granta FL", SET_TYPE, NULL, NULL, &opt_granta_fl_paint_mode, 6, granta_fl_paint_names, 0, 0, 0, NULL };
    s_sets_granta_fl[2]         = { "Замена колёс (Drive Active)", SET_BOOL, &opt_granta_fl_wheels, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_granta_fl[3]         = { "Клиренс (Посадка Y)", SET_SLIDER, NULL, &opt_granta_fl_ride_y, NULL, 0, NULL, -0.35f, 0.35f, 0.01f, NULL };
    s_sets_granta_fl[4]         = { "Масштаб кузова", SET_SLIDER, NULL, &opt_granta_fl_scale, NULL, 0, NULL, 0.75f, 1.35f, 0.01f, NULL };
    s_sets_granta_fl[5]         = { "Размер колёс", SET_SLIDER, NULL, &opt_granta_fl_wheel_scale, NULL, 0, NULL, 0.70f, 1.35f, 0.01f, NULL };
    s_sets_granta_fl[6]         = { "Вылет колёс (Offset)", SET_SLIDER, NULL, &opt_granta_fl_wheel_offset, NULL, 0, NULL, -0.25f, 0.25f, 0.01f, NULL };
    s_sets_r35_le[0]            = { "Только Сток Himera Q (Himera)", SET_BOOL, &opt_r35_le_only_himera, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_r35_le[1]            = { "Цвет кузова Nissan GT-R R35 LE", SET_TYPE, NULL, NULL, &opt_r35_le_paint_mode, 6, r35_le_paint_names, 0, 0, 0, NULL };
    s_sets_r35_le[2]            = { "Замена колёс (RAYS GT-M + Brembo)", SET_BOOL, &opt_r35_le_wheels, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_r35_le[3]            = { "Клиренс (Посадка Y)", SET_SLIDER, NULL, &opt_r35_le_ride_y, NULL, 0, NULL, -0.35f, 0.35f, 0.01f, NULL };
    s_sets_r35_le[4]            = { "Масштаб кузова", SET_SLIDER, NULL, &opt_r35_le_scale, NULL, 0, NULL, 0.75f, 1.35f, 0.01f, NULL };
    s_sets_r35_le[5]            = { "Размер колёс", SET_SLIDER, NULL, &opt_r35_le_wheel_scale, NULL, 0, NULL, 0.70f, 1.35f, 0.01f, NULL };
    s_sets_r35_le[6]            = { "Вылет колёс (Offset)", SET_SLIDER, NULL, &opt_r35_le_wheel_offset, NULL, 0, NULL, -0.25f, 0.25f, 0.01f, NULL };
    s_sets_m2[0]                = { "Только Сток ВАЗ-2114 (VAZ_2114)", SET_BOOL, &opt_m2_only_2114, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_m2[1]                = { "Скин BMW M2 Competition (Мат)", SET_TYPE, NULL, NULL, &opt_m2_paint_mode, 3, m2_paint_names, 0, 0, 0, NULL };
    s_sets_m2[2]                = { "Замена колёс (BMW 763M + Тормоза)", SET_BOOL, &opt_m2_wheels, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_m2[3]                = { "Клиренс (Посадка Y)", SET_SLIDER, NULL, &opt_m2_ride_y, NULL, 0, NULL, -0.35f, 0.35f, 0.01f, NULL };
    s_sets_m2[4]                = { "Масштаб кузова", SET_SLIDER, NULL, &opt_m2_scale, NULL, 0, NULL, 0.75f, 1.35f, 0.01f, NULL };
    s_sets_m2[5]                = { "Размер колёс", SET_SLIDER, NULL, &opt_m2_wheel_scale, NULL, 0, NULL, 0.70f, 1.35f, 0.01f, NULL };
    s_sets_m2[6]                = { "Вылет колёс (Offset)", SET_SLIDER, NULL, &opt_m2_wheel_offset, NULL, 0, NULL, -0.25f, 0.25f, 0.01f, NULL };
    s_sets_gtr[0]               = { "Только Сток Himera Q (Himera)", SET_BOOL, &opt_gtr_only_himera, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_gtr[1]               = { "Покрытие Nissan GT-R MW", SET_TYPE, NULL, NULL, &opt_gtr_paint_mode, 2, gtr_paint_names, 0, 0, 0, NULL };
    s_sets_gtr[2]               = { "Замена колёс (R35 + Brembo)", SET_BOOL, &opt_gtr_wheels, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_gtr[3]               = { "Клиренс (Посадка Y)", SET_SLIDER, NULL, &opt_gtr_ride_y, NULL, 0, NULL, -0.35f, 0.35f, 0.01f, NULL };
    s_sets_gtr[4]               = { "Масштаб кузова", SET_SLIDER, NULL, &opt_gtr_scale, NULL, 0, NULL, 0.75f, 1.35f, 0.01f, NULL };
    s_sets_gtr[5]               = { "Размер колёс", SET_SLIDER, NULL, &opt_gtr_wheel_scale, NULL, 0, NULL, 0.70f, 1.35f, 0.01f, NULL };
    s_sets_gtr[6]               = { "Вылет колёс (Offset)", SET_SLIDER, NULL, &opt_gtr_wheel_offset, NULL, 0, NULL, -0.25f, 0.25f, 0.01f, NULL };
    s_sets_cheb[0]              = { "Только 2106 Картон / Карбон", SET_BOOL, &opt_cheb_only_2106_skin, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_cheb[1]              = { "Клиренс (Посадка Y)", SET_SLIDER, NULL, &opt_cheb_ride_y, NULL, 0, NULL, -0.35f, 0.35f, 0.01f, NULL };
    s_sets_cheb[2]              = { "Масштаб кузова", SET_SLIDER, NULL, &opt_cheb_scale, NULL, 0, NULL, 0.75f, 1.35f, 0.01f, NULL };
    s_sets_azimut[0]            = { "Только Сток Веста (LADA_Vesta)", SET_BOOL, &opt_azimut_only_vesta, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_azimut[1]            = { "Цвет кузова Lada Azimut", SET_TYPE, NULL, NULL, &opt_azimut_paint_mode, 10, azimut_paint_names, 0, 0, 0, NULL };
    s_sets_azimut[2]            = { "Чёрная крыша (2 цвета)", SET_BOOL, &opt_azimut_black_roof, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_azimut[3]            = { "Замена колёс (Azimut 19\")", SET_BOOL, &opt_azimut_wheels, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_azimut[4]            = { "Клиренс (Посадка Y)", SET_SLIDER, NULL, &opt_azimut_ride_y, NULL, 0, NULL, -0.35f, 0.35f, 0.01f, NULL };
    s_sets_azimut[5]            = { "Масштаб кузова", SET_SLIDER, NULL, &opt_azimut_scale, NULL, 0, NULL, 0.75f, 1.35f, 0.01f, NULL };
    s_sets_azimut[6]            = { "Размер колёс", SET_SLIDER, NULL, &opt_azimut_wheel_scale, NULL, 0, NULL, 0.70f, 1.35f, 0.01f, NULL };
    s_sets_azimut[7]            = { "Вылет колёс (Offset)", SET_SLIDER, NULL, &opt_azimut_wheel_offset, NULL, 0, NULL, -0.25f, 0.25f, 0.01f, NULL };
    s_sets_mcboat[0]            = { "Только Сток Нива (LADA Niva)", SET_BOOL, &opt_mcboat_only_niva, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_mcboat[1]            = { "Порода дерева (Minecraft)", SET_TYPE, NULL, NULL, &opt_mcboat_paint_mode, 7, mcboat_wood_names, 0, 0, 0, NULL };
    s_sets_mcboat[2]            = { "Замена колёс (Deep-Dish 5-Spoke)", SET_BOOL, &opt_mcboat_wheels, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_mcboat[3]            = { "Клиренс (Посадка Y)", SET_SLIDER, NULL, &opt_mcboat_ride_y, NULL, 0, NULL, -0.35f, 0.35f, 0.01f, NULL };
    s_sets_mcboat[4]            = { "Масштаб кузова", SET_SLIDER, NULL, &opt_mcboat_scale, NULL, 0, NULL, 0.75f, 1.35f, 0.01f, NULL };
    s_sets_mcboat[5]            = { "Размер колёс", SET_SLIDER, NULL, &opt_mcboat_wheel_scale, NULL, 0, NULL, 0.70f, 1.35f, 0.01f, NULL };
    s_sets_mcboat[6]            = { "Вылет колёс (Offset)", SET_SLIDER, NULL, &opt_mcboat_wheel_offset, NULL, 0, NULL, -0.25f, 0.25f, 0.01f, NULL };
    s_sets_t34[0]               = { "Клиренс (Посадка Y)", SET_SLIDER, NULL, &opt_t34_ride_y, NULL, 0, NULL, -0.35f, 0.35f, 0.01f, NULL };
    s_sets_t34[1]               = { "Масштаб корпуса", SET_SLIDER, NULL, &opt_t34_scale, NULL, 0, NULL, 0.70f, 1.45f, 0.01f, NULL };
    s_sets_coca[0]              = { "Только ГАЗель (Gazelle)", SET_BOOL, &opt_coca_only_gazelle, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_coca[1]              = { "Кованые хром-диски (Spike)", SET_BOOL, &opt_coca_wheels, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_coca[2]              = { "Мерцание гирлянды", SET_BOOL, &opt_coca_twinkle, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_coca[3]              = { "Клиренс (Посадка Y)", SET_SLIDER, NULL, &opt_coca_ride_y, NULL, 0, NULL, -0.35f, 0.35f, 0.01f, NULL };
    s_sets_coca[4]              = { "Масштаб фуры", SET_SLIDER, NULL, &opt_coca_scale, NULL, 0, NULL, 0.70f, 1.45f, 0.01f, NULL };
    s_sets_coca[5]              = { "Размер колёс", SET_SLIDER, NULL, &opt_coca_wheel_scale, NULL, 0, NULL, 0.70f, 1.40f, 0.01f, NULL };
    s_sets_coca[6]              = { "Вылет колёс (Offset)", SET_SLIDER, NULL, &opt_coca_wheel_offset, NULL, 0, NULL, -0.25f, 0.25f, 0.01f, NULL };
    s_sets_drift_mult[0]        = { "Коэффициент умножения", SET_TYPE, NULL, NULL, &opt_drift_mult_idx, 6, drift_mult_names, 0, 0, 0, NULL };
    s_sets_drift_combo[0]       = { "Фиксация комбо", SET_TYPE, NULL, NULL, &opt_drift_combo_idx, 6, drift_combo_names, 0, 0, 0, NULL };
    s_sets_drift_angle[0]       = { "Целевой угол заноса", SET_SLIDER, NULL, &opt_drift_assist_angle, NULL, 0, NULL, 30.0f, 75.0f, 5.0f, NULL };
    s_sets_drift_slip[0]        = { "Степень скольжения зада", SET_TYPE, NULL, NULL, &opt_drift_slip_idx, 3, drift_slip_names, 0, 0, 0, NULL };
    s_sets_drift_slip[1]        = { "Выворот передних колес", SET_SLIDER, NULL, &opt_drift_steer_angle, NULL, 0, NULL, 40.0f, 70.0f, 2.0f, NULL };
    opt_drift_multiplier_val    = (opt_drift_mult_idx == 0 ? 2 : (opt_drift_mult_idx == 1 ? 5 : (opt_drift_mult_idx == 2 ? 10 : (opt_drift_mult_idx == 3 ? 25 : (opt_drift_mult_idx == 4 ? 50 : 100)))));
    opt_drift_combo_val         = (opt_drift_combo_idx == 0 ? 5 : (opt_drift_combo_idx == 1 ? 10 : (opt_drift_combo_idx == 2 ? 25 : (opt_drift_combo_idx == 3 ? 50 : (opt_drift_combo_idx == 4 ? 100 : 200)))));
    opt_drift_rear_slip         = (opt_drift_slip_idx == 0 ? 0.45f : (opt_drift_slip_idx == 1 ? 0.32f : 0.20f));
    s_sets_layout[0]            = { "Раскладка меню", SET_TYPE, NULL, NULL, &opt_menu_layout, 2, menu_layout_names, 0, 0, 0, NULL };
    s_sets_podval_ui[0]         = { "Стекло (%)", SET_SLIDER, NULL, &opt_podval_panel, NULL, 0, NULL, 50.0f, 100.0f, 1.0f, NULL };
    s_sets_podval_ui[1]         = { "Затемнение (%)", SET_SLIDER, NULL, &opt_podval_backdrop, NULL, 0, NULL, 0.0f, 100.0f, 1.0f, NULL };
    s_sets_podval_ui[2]         = { "Watermark и HUD (%)", SET_SLIDER, NULL, &opt_watermark_alpha, NULL, 0, NULL, 20.0f, 100.0f, 1.0f, NULL };
    s_sets_podval_ui[3]         = { "Звуки интерфейса", SET_BOOL, &opt_ui_sounds, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_podval_ui[4]         = { "Громкость звуков (%)", SET_SLIDER, NULL, &opt_ui_sound_vol, NULL, 0, NULL, 5.0f, 100.0f, 1.0f, NULL };
    s_sets_podval_ui[5]         = { "Сбросить вид по умолчанию", SET_BUTTON, &btn_podval_reset_ui, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    ui_sound::setConfig(opt_ui_sounds, opt_ui_sound_vol * 0.01f);
    if (btn_podval_reset_ui) {
        btn_podval_reset_ui = false;
        opt_podval_panel = 88.0f;
        opt_podval_backdrop = 0.0f;
        opt_watermark_alpha = 100.0f;
        opt_podval_accent_mode = 0;
        opt_ui_sounds = true;
        opt_ui_sound_vol = 40.0f;
        ui_sound::setConfig(true, 0.40f);
        ui_sound::ok();
        g_podval_reset_pos_req = true;
        saveConfig();
    }
    s_sets_theme[0]             = { "Тема меню", SET_TYPE, NULL, NULL, &g_theme_idx, 9, theme_names_static, 0, 0, 0, NULL };
    s_sets_ds4[0]               = { "HUD Виджет кнопок (PS4)", SET_BOOL, &opt_ds4_hud, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_ds4[1]               = { "Мёртвая зона стика", SET_SLIDER, NULL, &opt_ds4_deadzone, NULL, 0, NULL, 0.02f, 0.40f, 0.02f, NULL };
    s_sets_ds4[2]               = { "Профиль Bluetooth", SET_TYPE, NULL, NULL, &opt_ds4_bt_profile, 2, ds4_profile_names, 0, 0, 0, NULL };
    s_sets_hud_binds[0]         = { "Сбросить позицию (Центр)", SET_BUTTON, &btn_reset_binds_pos, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_hud_binds[1]         = { "🚀 Ракета 500 км/ч", SET_BOOL, &opt_bind_rocket, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_hud_binds[2]         = { "⚡ Speedhack (x2)", SET_BOOL, &opt_bind_speedhack, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_hud_binds[3]         = { "👻 Проход сквозь стены (Коллайдеры)", SET_BOOL, &opt_bind_noclip, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_hud_binds[4]         = { "⬆ Slap Car (+10м по Y)", SET_BOOL, &opt_bind_fling, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_hud_binds[5]         = { "🧱 Сброс Блока сзади", SET_BOOL, &opt_bind_block, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_hud_binds[6]         = { "📷 Вид от 1-го лица (Салон)", SET_BOOL, &opt_bind_fpv, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_hud_binds[7]         = { "🕊 Полёт бога", SET_BOOL, &opt_bind_god_flight, NULL, NULL, 0, NULL, 0, 0, 0, NULL };

    if (btn_reset_binds_pos) {
        btn_reset_binds_pos = false;
        opt_hud_binds_x = -1.0f;
        opt_hud_binds_y = -1.0f;
        saveConfig();
    }
    s_sets_spoof_id[0]         = { "\xEF\x84\x9C Ввести свой ID (Клавиатура)", SET_BUTTON, &btn_kb_spoof_id, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_spoof_id[1]         = { "Сгенерировать рандомный ID", SET_BUTTON, &btn_spoof_random_id, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_spoof_id[2]         = { "Вставить ID из буфера", SET_BUTTON, &btn_spoof_paste_id, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_spoof_id[3]         = { "Сбросить спуф ID", SET_BUTTON, &btn_spoof_reset_id, NULL, NULL, 0, NULL, 0, 0, 0, NULL };

    static std::string s_pump_btn_label;
    if (opt_unlock_pump_combine) {
        s_pump_btn_label = "Уровень прокачки (" + std::to_string(clampPumpLvl(opt_unlock_pump_level)) + "/20)";
    } else {
        s_pump_btn_label = "Прокачка (" + std::to_string(getPumpEngineLevel()) + "/" +
                           std::to_string(getPumpBrakeLevel()) + "/" +
                           std::to_string(getPumpHandleLevel()) + ")";
    }
    s_sets_unlock_pump[0]      = { s_pump_btn_label.c_str(), SET_BUTTON, &btn_open_pump_slider, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    if (btn_open_pump_slider) {
        btn_open_pump_slider = false;
        pump_pop = true;
        pump_dragging_idx = -1;
    }

    if (btn_kb_spoof_id) {
        btn_kb_spoof_id = false;
        openAndroidKeyboard(KB_TARGET_PLAYFAB_ID, opt_spoofed_playfab_id, "PlayFab ID (HEX)", 0);
    }
    if (btn_spoof_random_id) {
        btn_spoof_random_id = false;
        actGenerateRandomPlayFabId();
    }
    if (btn_spoof_paste_id) {
        btn_spoof_paste_id = false;
        actPastePlayFabIdFromClipboard();
    }
    if (btn_spoof_reset_id) {
        btn_spoof_reset_id = false;
        actResetPlayFabIdSpoof();
    }

    s_sets_nick[0]              = { "\xEF\x84\x9C Написать ник (Клавиатура)", SET_BUTTON, &btn_kb_nick, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_nick[1]              = { "Вставить ник из буфера", SET_BUTTON, &btn_paste_nick, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_nick[2]              = { "Цвет ника", SET_TYPE, NULL, NULL, &opt_nick_color_mode, 11, nick_color_names, 0, 0, 0, NULL };
    s_sets_nick[3]              = { "Жирный текст [b]", SET_BOOL, &opt_nick_bold, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_nick[4]              = { "Подчеркнутый [u]", SET_BOOL, &opt_nick_underline, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_nick[5]              = { "Курсив [i]", SET_BOOL, &opt_nick_italic, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_nick[6]              = { "Зачеркнутый [s]", SET_BOOL, &opt_nick_strike, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_nick[7]              = { "Сбросить ник на дефолт", SET_BUTTON, &btn_reset_nick, NULL, NULL, 0, NULL, 0, 0, 0, NULL };

    if (btn_kb_nick) {
        btn_kb_nick = false;
        actTypeCustomNick();
    }
    if (btn_paste_nick) {
        btn_paste_nick = false;
        actPasteCustomNick();
    }
    if (btn_reset_nick) {
        btn_reset_nick = false;
        actResetDefaultNick();
    }

    s_sets_fake_money[0]        = { "\xEF\x84\x9C Ввести рубли (RU)", SET_BUTTON, &btn_paste_rub, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_fake_money[1]        = { "\xEF\x84\x9C Ввести поршни (GM)", SET_BUTTON, &btn_paste_gm, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_fake_money[2]        = { "\xEF\x84\x9C Ввести очки (FR)", SET_BUTTON, &btn_paste_fr, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_fake_clan[0]         = { "\xEF\x84\x9C Написать тег клана", SET_BUTTON, &btn_paste_clan_tag, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_fake_clan[1]         = { "\xEF\x84\x9C Написать название клана", SET_BUTTON, &btn_kb_clan_title, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_fake_clan[2]         = { "Загрузить реальные данные", SET_BUTTON, &btn_fetch_real_clan, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_fake_clan[3]         = { "Режим Лидера Клана (CL)", SET_BOOL, &opt_fake_clan_admin, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_fake_clan[4]         = { "Уровень клана (1 - 10)", SET_SLIDER, NULL, &opt_fake_clan_level, NULL, 0, NULL, 1.0f, 10.0f, 1.0f, NULL };
    s_sets_fake_clan[5]         = { "Открыть меню клана", SET_BUTTON, &btn_open_fake_clan, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_fake_clan[6]         = { "Закрыть меню клана (Выйти)", SET_BUTTON, &btn_close_clan_menu, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_fun_mode[0]          = { "Режим в Приколюхах", SET_TYPE, NULL, NULL, &opt_fun_mode, 2, fun_mode_names, 0, 0, 0, NULL };
    s_sets_belaz_y[0]           = { "Высота (Y)", SET_SLIDER, NULL, &opt_belaz_catapult_y, NULL, 0, NULL, -2.0f, 2.0f, 0.1f, NULL };
    s_sets_interactive_props[0] = { "Выбор объекта", SET_TYPE, NULL, NULL, &opt_selected_prop_idx, 9, interactive_props_names, 0, 0, 0, NULL };
    s_sets_interactive_props[1] = { "Задержка спама (сек)", SET_SLIDER, NULL, &opt_prop_spawn_rate, NULL, 0, NULL, 0.05f, 5.0f, 0.05f, NULL };
    s_sets_clone[0] = { "Режим клонирования", SET_TYPE, NULL, NULL, &clone_mode, 2, clone_mode_names, 0, 0, 0, NULL };
    s_sets_clone[1] = { "Скорость спавна", SET_TYPE, NULL, NULL, &clone_speed_idx, 3, clone_speed_names, 0, 0, 0, NULL };
    s_sets_clone[2] = { "Задержка спавна (мс)", SET_SLIDER, NULL, &carCloneRateMs, NULL, 0, NULL, 10.f, 5000.f, 10.f, NULL };
    s_sets_fling[0] = { "Настройка высоты", SET_SLIDER, NULL, &flingPower, NULL, 0, NULL, -10.f, 30.f, 1.f, NULL };
    s_sets_speedhack[0] = { "Умножение скорости", SET_SLIDER, NULL, &speedhackValue, NULL, 0, NULL, 1.f, 10.f, 0.5f, NULL };
    s_sets_car_scale[0] = { "Масштаб (Scale)", SET_SLIDER, NULL, &carScaleValue, NULL, 0, NULL, 0.1f, 10.0f, 0.1f, NULL };
    s_sets_wheel_friction[0] = { "Боковое сцепление", SET_SLIDER, NULL, &wheelSideGripValue, NULL, 0, NULL, 0.05f, 3.0f, 0.05f, NULL };
    s_sets_wheel_friction[1] = { "Продольное сцепление", SET_SLIDER, NULL, &wheelFwdGripValue, NULL, 0, NULL, 0.1f, 5.0f, 0.1f, NULL };
    s_sets_stance[0] = { "Развал перед (Camber)", SET_SLIDER, NULL, &opt_stance_camber_front, NULL, 0, NULL, -5.0f, 5.0f, 0.05f, NULL };
    s_sets_stance[1] = { "Развал зад (Camber)", SET_SLIDER, NULL, &opt_stance_camber_rear, NULL, 0, NULL, -5.0f, 5.0f, 0.05f, NULL };
    s_sets_stance[2] = { "Вылет перед (Offset)", SET_SLIDER, NULL, &opt_stance_offset_front, NULL, 0, NULL, -5.0f, 5.0f, 0.05f, NULL };
    s_sets_stance[3] = { "Вылет зад (Offset)", SET_SLIDER, NULL, &opt_stance_offset_rear, NULL, 0, NULL, -5.0f, 5.0f, 0.05f, NULL };
    s_sets_stance[4] = { "Клиренс / Посадка", SET_SLIDER, NULL, &opt_stance_clearance, NULL, 0, NULL, -5.0f, 5.0f, 0.05f, NULL };
    s_sets_fov[0] = { "Угол обзора (FOV)", SET_SLIDER, NULL, &customFovValue, NULL, 0, NULL, 30.0f, 140.0f, 1.0f, NULL };
    s_sets_fpv[0] = { "FOV салона", SET_SLIDER, NULL, &opt_fpv_fov, NULL, 0, NULL, 45.0f, 110.0f, 1.0f, NULL };
    s_sets_fpv[1] = { "Высота глаз (Y)", SET_SLIDER, NULL, &opt_fpv_offset_y, NULL, 0, NULL, -0.30f, 0.35f, 0.01f, NULL };
    s_sets_fpv[2] = { "Вперёд / Назад (Z)", SET_SLIDER, NULL, &opt_fpv_offset_z, NULL, 0, NULL, -0.40f, 0.45f, 0.01f, NULL };
    s_sets_fpv[3] = { "Влево / Вправо (X)", SET_SLIDER, NULL, &opt_fpv_offset_x, NULL, 0, NULL, -0.60f, 0.60f, 0.01f, NULL };
    s_sets_fpv[4] = { "Поворот взгляда в занос", SET_BOOL, &opt_fpv_drift_look, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_view_distance[0] = { "Дальность прорисовки (м)", SET_SLIDER, NULL, &opt_view_distance, NULL, 0, NULL, 100.0f, 4000.0f, 50.0f, NULL };
    s_sets_trail[0] = { "Цвет шлейфа", SET_TYPE, NULL, NULL, &opt_trail_color_mode, 6, trail_color_names, 0, 0, 0, NULL };
    s_sets_trail[1] = { "Длина шлейфа (сек)", SET_SLIDER, NULL, &opt_trail_duration, NULL, 0, NULL, 0.5f, 4.0f, 0.1f, NULL };
    s_sets_esp[0] = { "Линии (Трейсеры)", SET_BOOL, &opt_esp_lines, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_esp[1] = { "Показывать своё авто", SET_BOOL, &opt_esp_show_local, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_esp[2] = { "Толщина линий", SET_SLIDER, NULL, &opt_esp_scale, NULL, 0, NULL, 0.70f, 1.60f, 0.05f, NULL };
    s_sets_esp[3] = { "Дальность ESP (м)", SET_SLIDER, NULL, &opt_esp_max_dist, NULL, 0, NULL, 50.0f, 2000.0f, 25.0f, NULL };
    s_sets_esp[4] = { "Радуга (RGB)", SET_BOOL, &opt_esp_rainbow, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_esp[5] = { "Цвет 3D бокса", SET_COLOR, NULL, NULL, NULL, 0, NULL, 0, 0, 0, &opt_esp_color };
    s_sets_chams[0] = { "Тип Чамсов", SET_TYPE, NULL, NULL, &chamsint, 8, Chams, 0, 0, 0, NULL };
    s_sets_chams[1] = { "Видимый цвет", SET_COLOR, NULL, NULL, NULL, 0, NULL, 0, 0, 0, &visibleColor };
    s_sets_chams[2] = { "Цвет за стеной", SET_COLOR, NULL, NULL, NULL, 0, NULL, 0, 0, 0, &inWallColor };
    s_sets_chams[3] = { "Радужный видимый", SET_BOOL, &enableRainbow, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_chams[4] = { "Радужный за стеной", SET_BOOL, &enableRainbowWall, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_neon[0]  = { "Радуга (RGB перелив)", SET_BOOL, &opt_neon_rainbow, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_neon[1]  = { "Скорость радуги", SET_SLIDER, NULL, &opt_neon_speed, NULL, 0, NULL, 0.2f, 5.0f, 0.1f, NULL };
    s_sets_neon[2]  = { "Цвет неона", SET_COLOR, NULL, NULL, NULL, 0, NULL, 0, 0, 0, &opt_neon_color };
    s_sets_snow_colosseum[0] = { "Гололёд (Скользкий снег)", SET_BOOL, &opt_snow_ice_drift, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_snow_colosseum[1] = { "Морозная дымка (Туман)", SET_BOOL, &opt_snow_winter_fog, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_snow_fall[0] = { "Густота снега", SET_SLIDER, NULL, &opt_snow_density, NULL, 0, NULL, 0.3f, 2.5f, 0.1f, NULL };
    s_sets_snow_fall[1] = { "Скорость / Ветер", SET_SLIDER, NULL, &opt_snow_speed, NULL, 0, NULL, 0.4f, 2.5f, 0.1f, NULL };
    s_sets_snow_fall[2] = { "Морозная атмосфера", SET_BOOL, &opt_snow_winter_tint, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_tco_wl[0] = { "Коллизии новой карты", SET_BOOL, &opt_tco_wl_colliders, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_tco_wl[1] = { "Телепорт на центр льда", SET_BUTTON, &btn_tco_wl_tp_center, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_tco_wl[2] = { "Сдвиг X", SET_SLIDER, NULL, &opt_tco_wl_offset_x, NULL, 0, NULL, -100.0f, 100.0f, 1.0f, NULL };
    s_sets_tco_wl[3] = { "Высота Y", SET_SLIDER, NULL, &opt_tco_wl_offset_y, NULL, 0, NULL, -30.0f, 30.0f, 0.5f, NULL };
    s_sets_tco_wl[4] = { "Сдвиг Z", SET_SLIDER, NULL, &opt_tco_wl_offset_z, NULL, 0, NULL, -100.0f, 100.0f, 1.0f, NULL };
    s_sets_tco_wl[5] = { "Поворот Y", SET_SLIDER, NULL, &opt_tco_wl_rot_y, NULL, 0, NULL, -180.0f, 180.0f, 1.0f, NULL };
    s_sets_tco_wl[6] = { "Сбросить сдвиг", SET_BUTTON, &btn_tco_wl_reset_pos, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    if (btn_tco_wl_tp_center) {
        btn_tco_wl_tp_center = false;
        g_tco_wl_tp_center_req = true;
    }
    if (btn_tco_wl_reset_pos) {
        btn_tco_wl_reset_pos = false;
        opt_tco_wl_offset_x = 0.0f;
        opt_tco_wl_offset_y = 0.0f;
        opt_tco_wl_offset_z = 0.0f;
        opt_tco_wl_rot_y    = 0.0f;
    }
    s_sets_tco_st[0] = { "Коллизии стадиона", SET_BOOL, &opt_tco_st_colliders, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_tco_st[1] = { "Телепорт в центр поля", SET_BUTTON, &btn_tco_st_tp_center, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_tco_st[2] = { "Сдвиг X", SET_SLIDER, NULL, &opt_tco_st_offset_x, NULL, 0, NULL, -100.0f, 100.0f, 1.0f, NULL };
    s_sets_tco_st[3] = { "Высота Y", SET_SLIDER, NULL, &opt_tco_st_offset_y, NULL, 0, NULL, -30.0f, 30.0f, 0.5f, NULL };
    s_sets_tco_st[4] = { "Сдвиг Z", SET_SLIDER, NULL, &opt_tco_st_offset_z, NULL, 0, NULL, -100.0f, 100.0f, 1.0f, NULL };
    s_sets_tco_st[5] = { "Поворот Y", SET_SLIDER, NULL, &opt_tco_st_rot_y, NULL, 0, NULL, -180.0f, 180.0f, 1.0f, NULL };
    s_sets_tco_st[6] = { "Сбросить сдвиг", SET_BUTTON, &btn_tco_st_reset_pos, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    if (btn_tco_st_tp_center) {
        btn_tco_st_tp_center = false;
        g_tco_st_tp_center_req = true;
    }
    if (btn_tco_st_reset_pos) {
        btn_tco_st_reset_pos = false;
        opt_tco_st_offset_x = 0.0f;
        opt_tco_st_offset_y = 0.0f;
        opt_tco_st_offset_z = 0.0f;
        opt_tco_st_rot_y    = 0.0f;
    }
    s_sets_tco_spb[0] = { "Авто-замена Свалки (JUNK)", SET_BOOL, &opt_tco_spb_auto_junk, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_tco_spb[1] = { "Коллизии Питера", SET_BOOL, &opt_tco_spb_colliders, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_tco_spb[2] = { "Телепорт на спавн Питера", SET_BUTTON, &btn_tco_spb_tp_center, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_tco_spb[3] = { "Сдвиг X", SET_SLIDER, NULL, &opt_tco_spb_offset_x, NULL, 0, NULL, -200.0f, 200.0f, 1.0f, NULL };
    s_sets_tco_spb[4] = { "Высота Y", SET_SLIDER, NULL, &opt_tco_spb_offset_y, NULL, 0, NULL, -30.0f, 30.0f, 0.5f, NULL };
    s_sets_tco_spb[5] = { "Сдвиг Z", SET_SLIDER, NULL, &opt_tco_spb_offset_z, NULL, 0, NULL, -200.0f, 200.0f, 1.0f, NULL };
    s_sets_tco_spb[6] = { "Поворот Y", SET_SLIDER, NULL, &opt_tco_spb_rot_y, NULL, 0, NULL, -180.0f, 180.0f, 1.0f, NULL };
    s_sets_tco_spb[7] = { "Сбросить сдвиг", SET_BUTTON, &btn_tco_spb_reset_pos, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_obj_deleter[0] = { "Защита машин (не удалять авто)", SET_BOOL, &opt_obj_deleter_protect_cars, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_obj_deleter[1] = { "Дистанция луча (м)", SET_SLIDER, NULL, &opt_obj_deleter_range, NULL, 0, NULL, 30.0f, 600.0f, 10.0f, NULL };
    s_sets_obj_deleter[2] = { "Вернуть последний (Undo)", SET_BUTTON, &btn_obj_deleter_undo, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_obj_deleter[3] = { "Восстановить все объекты", SET_BUTTON, &btn_obj_deleter_restore_all, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    if (btn_obj_deleter_undo) {
        btn_obj_deleter_undo = false;
        g_obj_deleter_undo_req.store(true, std::memory_order_release);
    }
    if (btn_obj_deleter_restore_all) {
        btn_obj_deleter_restore_all = false;
        g_obj_deleter_restore_all_req.store(true, std::memory_order_release);
    }
    if (btn_tco_spb_tp_center) {
        btn_tco_spb_tp_center = false;
        g_tco_spb_tp_center_req = true;
    }
    if (btn_tco_spb_reset_pos) {
        btn_tco_spb_reset_pos = false;
        opt_tco_spb_offset_x = 0.0f;
        opt_tco_spb_offset_y = 0.0f;
        opt_tco_spb_offset_z = 0.0f;
        opt_tco_spb_rot_y    = 0.0f;
    }
    s_sets_garage_trees[0] = { "Зимнее освещение и свет ёлки", SET_BOOL, &opt_garage_winter_lights, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_garage_trees[1] = { "Плавное мерцание гирлянд", SET_BOOL, &opt_garage_winter_twinkle, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_garage_trees[2] = { "Падающие снежинки в гараже", SET_BOOL, &opt_garage_winter_snow, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_wl_3d_snow[0] = { "3D Сугробы на берегах", SET_BOOL, &opt_wl_3d_snow_drifts, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_wl_3d_snow[1] = { "Заснеженные 3D ёлки", SET_BOOL, &opt_wl_3d_snow_trees, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_wl_3d_snow[2] = { "Коллизия сугробов", SET_BOOL, &opt_wl_3d_snow_colliders, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_rro_wst[0] = { "Ёлка, арки, гирлянды, снеговики", SET_BOOL, &opt_rro_wst_deco, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_rro_wst[1] = { "Примёрзшая дорога и иней трибун", SET_BOOL, &opt_rro_wst_textures, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_rro_wst[2] = { "Мерцание гирлянд", SET_BOOL, &opt_rro_wst_twinkle, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_rro_wgr[0] = { "Ёлка, Дед Мороз, арки и снеговики", SET_BOOL, &opt_rro_wgr_deco, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_rro_wgr[1] = { "Детальные 3D сугробы, лёд и сосульки", SET_BOOL, &opt_rro_wgr_snow_ice, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_rro_wgr[2] = { "Снег на дорогах, крышах и деревьях", SET_BOOL, &opt_rro_wgr_textures, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_rro_wgr[3] = { "Мерцание гирлянд и посоха", SET_BOOL, &opt_rro_wgr_twinkle, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_rro_ogr[0] = { "83 сугроба и старая 24м ёлка", SET_BOOL, &opt_rro_ogr_deco, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_rro_ogr[1] = { "Коллизия сугробов и ёлки", SET_BOOL, &opt_rro_ogr_colliders, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_rro_ogr[2] = { "Оригинальные старые зимние текстуры", SET_BOOL, &opt_rro_ogr_textures, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    if (btn_kb_chat_spam) {
        btn_kb_chat_spam = false;
        openAndroidKeyboard(KB_TARGET_CHAT_SPAM, opt_chat_spam_text, "Текст спамера в чат", 0);
    }
    if (btn_kb_clan_title) {
        btn_kb_clan_title = false;
        openAndroidKeyboard(KB_TARGET_CLAN_TITLE, opt_fake_clan_title, "Название клана", 0);
    }
    s_sets_chat_spammer[0] = { "\xEF\x84\x9C Написать текст (Клавиатура)", SET_BUTTON, &btn_kb_chat_spam, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_chat_spammer[1] = { "Цветной текст [BB]", SET_BOOL, &opt_chat_spam_rainbow, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_chat_spammer[2] = { "Обход анти-дубля", SET_BOOL, &opt_chat_spam_anti_dup, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_chat_spammer[3] = { "Вставить текст из буфера", SET_BUTTON, &btn_paste_chat_spam, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_chat_spammer[4] = { "Отправить 1 раз", SET_BUTTON, &btn_send_chat_once, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_drone[0] = { "Скорость полёта (м/с)", SET_SLIDER, NULL, &opt_drone_speed, NULL, 0, NULL, 8.0f, 100.0f, 1.0f, NULL };
    s_sets_drone[1] = { "Масштаб БПЛА", SET_SLIDER, NULL, &opt_drone_scale, NULL, 0, NULL, 0.20f, 1.00f, 0.05f, NULL };
    s_sets_drone[2] = { "Прицел FLIR (От 1-го лица)", SET_BOOL, &opt_drone_fpv, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_drone[3] = { "Респавн БПЛА рядом", SET_BUTTON, &btn_drone_respawn, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_football_ball[0] = { "Джойстик + камера сейчас", SET_BOOL, &opt_ball_ctrl_active, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_football_ball[1] = { "Скорость мяча (м/с)", SET_SLIDER, NULL, &opt_ball_speed, NULL, 0, NULL, 10.0f, 65.0f, 1.0f, NULL };
    s_sets_football_ball[2] = { "Размер PiP-камеры", SET_SLIDER, NULL, &opt_ball_pip_scale, NULL, 0, NULL, 0.70f, 1.50f, 0.05f, NULL };
    s_sets_football_ball[3] = { "Удерживать владение мячом", SET_BOOL, &opt_ball_hold_owner, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_football_ball[4] = { "Сбросить позиции HUD мяча", SET_BUTTON, &btn_reset_ball_hud, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_ad_gazelle[0] = { "Притягивать всех лицом", SET_BOOL, &opt_ad_gazelle_attract, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_ad_gazelle[1] = { "Моя камера на Газель", SET_BOOL, &opt_ad_gazelle_my_cam, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_ad_gazelle[2] = { "Авто-пиар в чат (5с)", SET_BOOL, &opt_ad_gazelle_chat, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_ad_gazelle[3] = { "Притянуть всех сейчас!", SET_BUTTON, &btn_ad_gazelle_pull_now, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_custom_prefab[0] = { "Выбрать авто", SET_TYPE, NULL, NULL, &custom_prefab_idx, 38, all_cars_names_static, 0, 0, 0, NULL };
    s_sets_block_spawn[0]   = { "Задержка спама (сек)", SET_SLIDER, NULL, &opt_block_spawn_rate, NULL, 0, NULL, 0.1f, 5.0f, 0.1f, NULL };
    s_sets_car_spawn[0]     = { "Задержка спавна (мс)", SET_SLIDER, NULL, &opt_car_spawn_rate_ms, NULL, 0, NULL, 50.0f, 3000.0f, 50.0f, NULL };
    s_sets_belaz_spawn[0]   = { "Задержка спама (сек)", SET_SLIDER, NULL, &opt_belaz_spawn_rate, NULL, 0, NULL, 0.5f, 10.0f, 0.5f, NULL };
    s_sets_room_max[0]      = { "Макс. игроков (1-199)", SET_SLIDER, NULL, &opt_room_custom_max_players, NULL, 0, NULL, 1.0f, 199.0f, 1.0f, NULL };
    s_sets_room_max[1]      = { "Применить сейчас в комнате", SET_BUTTON, &btn_room_apply_max_players, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    refreshSkinNamesList();
    s_sets_skin_list[0]     = { "Список скинов", SET_TYPE, NULL, NULL, &selected_skin_idx, g_skin_names_count, g_skin_names_ptrs, 0, 0, 0, NULL };
    s_sets_skin_list[1]     = { "Диско-Скин (Авто по сети)", SET_BOOL, &opt_disco_skin, NULL, NULL, 0, NULL, 0, 0, 0, NULL };

    coin_player_count = 0;
    std::vector<std::pair<int, std::string>> sorted_players;
    {
        std::lock_guard<std::recursive_mutex> lock(g_playersMutex);
        for (auto& [id, p] : g_players) {
            if (p.isLocal) continue;
            std::string t = p.nick.empty() ? ("ID: " + std::to_string(p.viewId)) : p.nick;
            if (p.isMaster) t += " [АДМИН]";
            if (!p.carName.empty()) t += " (" + p.carName + ")";
            sorted_players.push_back({ p.viewId, t });
        }
    }
    std::sort(sorted_players.begin(), sorted_players.end(), [](const auto& a, const auto& b) {
        return a.first < b.first;
    });

    for (const auto& sp : sorted_players) {
        if (coin_player_count >= MAX_COIN_PLAYERS) break;
        int ci = coin_player_count;
        coin_player_buf[ci] = sp.second;
        coin_player_names[ci] = coin_player_buf[ci].c_str();
        coin_player_viewids[ci] = sp.first;
        coin_player_count++;
    }

    if (coin_player_count == 0) {
        coin_player_buf[0] = "Нет других игроков";
        coin_player_names[0] = coin_player_buf[0].c_str();
        coin_player_viewids[0] = -1;
        coin_player_count = 1;
        selected_coin_player = 0;
        s_last_selected_viewid = -1;
    } else {
        if (s_last_selected_viewid != -1) {
            int foundIdx = -1;
            for (int i = 0; i < coin_player_count; i++) {
                if (coin_player_viewids[i] == s_last_selected_viewid) {
                    foundIdx = i;
                    break;
                }
            }
            if (foundIdx != -1) {
                selected_coin_player = foundIdx;
            } else {
                if (selected_coin_player < 0 || selected_coin_player >= coin_player_count)
                    selected_coin_player = 0;
                s_last_selected_viewid = coin_player_viewids[selected_coin_player];
            }
        } else {
            if (selected_coin_player < 0 || selected_coin_player >= coin_player_count)
                selected_coin_player = 0;
            s_last_selected_viewid = coin_player_viewids[selected_coin_player];
        }
    }
    if (selected_coin_player >= 0 && selected_coin_player < coin_player_count) {
        s_last_selected_viewid = coin_player_viewids[selected_coin_player];
    }

    s_sets_coin[0] = { "Выбор игрока", SET_TYPE, NULL, NULL, &selected_coin_player, coin_player_count, coin_player_names, 0, 0, 0, NULL };
    s_sets_coin[1] = { "Заспавнить монетку", SET_BUTTON, &btn_spawn_coin_for_player, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_coin[2] = { "ТП игрока к монете", SET_BUTTON, &btn_tp_player_to_coin, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_anti_coin[0] = { "Спасти других игроков", SET_BOOL, &opt_coin_repel_others, NULL, NULL, 0, NULL, 0, 0, 0, NULL };

    if (btn_spawn_coin_for_player) {
        btn_spawn_coin_for_player = false;
        actSpawnCoinForPlayer();
    }
    if (btn_tp_player_to_coin) {
        btn_tp_player_to_coin = false;
        actTeleportPlayerToCoin();
    }

    if (btn_toggle_ram) {
        btn_toggle_ram = false;
        opt_ram_active = !opt_ram_active;
        if (opt_ram_active) opt_phantom_ram_active = false;
    }
    if (!opt_ram_card_enabled) {
        opt_ram_active = false;
    }
    if (btn_toggle_phantom_ram) {
        btn_toggle_phantom_ram = false;
        if (isProPlusAuthorized()) {
            opt_phantom_ram_active = !opt_phantom_ram_active;
            if (opt_phantom_ram_active) opt_ram_active = false;
        } else {
            opt_phantom_ram_active = false;
        }
    }
    if (!opt_phantom_ram_card_enabled || !isProPlusAuthorized()) {
        opt_phantom_ram_active = false;
    }

    std::vector<std::pair<int, std::pair<std::string, std::string>>> sorted_ram_players;
    {
        std::lock_guard<std::recursive_mutex> lock(g_playersMutex);
        for (const auto& [id, p] : g_players) {
            if (p.isLocal || p.isMine) continue;
            std::string t = p.nick.empty() ? ("ID: " + std::to_string(p.viewId)) : p.nick;
            sorted_ram_players.push_back({ p.viewId, { t, p.carName } });
        }
    }
    std::sort(sorted_ram_players.begin(), sorted_ram_players.end(), [](const auto& a, const auto& b) {
        return a.first < b.first;
    });

    ram_player_count = 0;
    for (const auto& sp : sorted_ram_players) {
        if (ram_player_count >= 16) break;
        int ri = ram_player_count;
        std::string t = sp.second.first;
        if (!sp.second.second.empty()) t += " (" + sp.second.second + ")";
        ram_player_buf[ri] = t;
        ram_player_names[ri] = ram_player_buf[ri].c_str();
        ram_player_viewids[ri] = sp.first;
        ram_player_count++;
    }

    if (ram_player_count == 0) {
        ram_player_buf[0] = "Нет целей";
        ram_player_names[0] = ram_player_buf[0].c_str();
        ram_player_viewids[0] = -1;
        ram_player_count = 1;
        selected_ram_player = 0;
        s_last_selected_ram_viewid = -1;
        opt_ram_active = false;
        opt_phantom_ram_active = false;
    } else {
        if (s_last_selected_ram_viewid != -1) {
            int foundIdx = -1;
            for (int i = 0; i < ram_player_count; i++) {
                if (ram_player_viewids[i] == s_last_selected_ram_viewid) {
                    foundIdx = i;
                    break;
                }
            }
            if (foundIdx != -1) {
                selected_ram_player = foundIdx;
            } else {
                if (selected_ram_player < 0 || selected_ram_player >= ram_player_count)
                    selected_ram_player = 0;
                s_last_selected_ram_viewid = ram_player_viewids[selected_ram_player];
            }
        } else {
            if (selected_ram_player < 0 || selected_ram_player >= ram_player_count)
                selected_ram_player = 0;
            s_last_selected_ram_viewid = ram_player_viewids[selected_ram_player];
        }
    }
    if (selected_ram_player >= 0 && selected_ram_player < ram_player_count) {
        s_last_selected_ram_viewid = ram_player_viewids[selected_ram_player];
    }

    s_sets_ram[0] = { "Выбор цели", SET_TYPE, NULL, NULL, &selected_ram_player, ram_player_count, ram_player_names, 0, 0, 0, NULL };
    s_sets_ram[1] = { "Камера жертвы", SET_BOOL, &opt_ram_spectate, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_ram[2] = { (opt_ram_active ? "⏹ Остановить атаку Белазов" : "▶ Начать атаку Белазов"), SET_BUTTON, &btn_toggle_ram, NULL, NULL, 0, NULL, 0, 0, 0, NULL };

    s_sets_phantom_ram[0] = { "Выбор цели", SET_TYPE, NULL, NULL, &selected_ram_player, ram_player_count, ram_player_names, 0, 0, 0, NULL };
    s_sets_phantom_ram[1] = { "Машина-таран", SET_TYPE, NULL, NULL, &opt_phantom_ram_car_idx, 9, phantom_ram_car_names, 0, 0, 0, NULL };
    s_sets_phantom_ram[2] = { "Скорость (км/ч)", SET_SLIDER, NULL, &opt_phantom_ram_speed, NULL, 0, NULL, 150.0f, 700.0f, 25.0f, NULL };
    s_sets_phantom_ram[3] = { "Камера цели (PiP 3-е лицо)", SET_BOOL, &opt_phantom_ram_spectate, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_phantom_ram[4] = { (opt_phantom_ram_active ? "⏹ Остановить таран" : "▶ Запустить таран"), SET_BUTTON, &btn_toggle_phantom_ram, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    const bool can_tire_puncture = auth_guard::isProAuthorized() || isProPlusAuthorized();
    if (btn_tire_puncture_target) { btn_tire_puncture_target = false; if (can_tire_puncture) triggerTirePunctureTarget(); }
    if (btn_tire_puncture_all)    { btn_tire_puncture_all = false;    if (can_tire_puncture) triggerTirePunctureAll(); }
    if (btn_tire_puncture_fix)    { btn_tire_puncture_fix = false;    if (can_tire_puncture) triggerTirePunctureFixTarget(); }
    s_sets_tire_puncture[0] = { "Выбор игрока", SET_TYPE, NULL, NULL, &selected_ram_player, ram_player_count, ram_player_names, 0, 0, 0, NULL };
    s_sets_tire_puncture[1] = { "Длительность (сек)", SET_SLIDER, NULL, &opt_tire_puncture_sec, NULL, 0, NULL, 5.0f, 120.0f, 5.0f, NULL };
    s_sets_tire_puncture[2] = { "Проколоть шины цели", SET_BUTTON, &btn_tire_puncture_target, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_tire_puncture[3] = { "Проколоть шины ВСЕМ", SET_BUTTON, &btn_tire_puncture_all, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_tire_puncture[4] = { "Починить шины цели (0с)", SET_BUTTON, &btn_tire_puncture_fix, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_telekinesis[0] = { "Сила броска (Свайп)", SET_SLIDER, NULL, &opt_tk_throw_power, NULL, 0, NULL, 0.3f, 3.0f, 0.1f, NULL };
    s_sets_telekinesis[1] = { "Сквозь стены (Noclip)", SET_BOOL, &opt_tk_noclip, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_telekinesis[2] = { "Авто-возврат прав", SET_BOOL, &opt_tk_auto_release, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_telekinesis[3] = { "Камера цели (PiP 3-е лицо)", SET_BOOL, &opt_tk_pip_cam, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_telekinesis[4] = { "Отпустить цель сейчас", SET_BUTTON, &btn_tk_release, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    if (btn_tk_release) {
        btn_tk_release = false;
        telekinesis::g_releaseRequested.store(true);
    }

    s_sets_circle[0] = { "Диаметр круга (м)", SET_SLIDER, NULL, &opt_circle_diameter, NULL, 0, NULL, 12.0f, 80.0f, 1.0f, NULL };
    s_sets_circle[1] = { "Поставить круг подо мной", SET_BUTTON, &btn_circle_set_here, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_circle[2] = { (opt_circle_active ? "⏹ Остановить хоровод" : "▶ Запустить хоровод (35 км/ч)"), SET_BUTTON, &btn_circle_toggle, NULL, NULL, 0, NULL, 0, 0, 0, NULL };

    if (btn_circle_set_here) {
        btn_circle_set_here = false;
        opt_circle_center = carpos;
        opt_circle_center_set = true;
    }
    if (btn_circle_toggle) {
        btn_circle_toggle = false;
        if (!opt_circle_active) {
            if (!opt_circle_center_set) {
                opt_circle_center = carpos;
                opt_circle_center_set = true;
            }
            opt_circle_need_stop_restore = false;
            opt_circle_active = true;
        } else {
            opt_circle_active = false;
            opt_circle_need_stop_restore = true;
        }
    }

    int car_count = fill_car_list();
    if (car_count > 0) {
        s_sets_car_list[0] = { "Просмотр всех авто", SET_TYPE, NULL, NULL, &selected_catalog_car_idx, car_count, all_cars_names, 0, 0, 0, NULL };
    }

    s_sets_unlock_cars[0] = { "Выбрать текущее авто", SET_BUTTON, &btn_garage_select, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_unlock_cars[1] = { "Открыть прокачку авто", SET_BUTTON, &btn_garage_pump, NULL, NULL, 0, NULL, 0, 0, 0, NULL };

    if (btn_garage_select) {
        btn_garage_select = false;
        actSelectCar();
    }
    if (btn_garage_pump) {
        btn_garage_pump = false;
        actOpenPumpMainMenu();
    }

    if (music_mod::g_picker_list_dirty.exchange(false)) {
        refreshMp3PickerUi(true, false);
    }
    if (g_mp3_ui_labels.empty()) {
        g_mp3_ui_labels.push_back(!opt_custom_music_name.empty() ? opt_custom_music_name : "Пусто (выбери)");
        g_mp3_ui_ptrs.clear();
        g_mp3_ui_ptrs.push_back(g_mp3_ui_labels[0].c_str());
        g_mp3_ui_idx = 0;
    }
    s_sets_custom_music[0] = { "Какой трек заменить", SET_TYPE, NULL, NULL, &opt_custom_music_slot, 5, custom_music_slot_names, 0, 0, 0, NULL };
    s_sets_custom_music[1] = { "Выбрать MP3 (Проводник)", SET_BUTTON, &btn_mp3_explorer, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_custom_music[2] = { "Сохранённые песни", SET_TYPE, NULL, NULL, &g_mp3_ui_idx, (int)g_mp3_ui_ptrs.size(), g_mp3_ui_ptrs.data(), 0, 0, 0, NULL };
    s_sets_custom_music[3] = { "Громкость песни", SET_SLIDER, NULL, &opt_custom_music_volume, NULL, 0, NULL, 0.0f, 1.5f, 0.05f, NULL };
    s_sets_custom_music[4] = { "Яндекс Музыка (Плеер)", SET_BUTTON, &btn_open_yandex_music, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_custom_music[5] = { "VK Музыка (Плеер)", SET_BUTTON, &btn_open_vk_music, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    vk_music::g_on_start_playback = []() { yandex_music::stop(); };
    if (btn_open_yandex_music) {
        btn_open_yandex_music = false;
        vk_music::g_open = false;
        yandex_music::g_open = true;
    }
    if (btn_open_vk_music) {
        btn_open_vk_music = false;
        yandex_music::g_open = false;
        vk_music::g_open = true;
    }

    if (btn_mp3_explorer) {
        btn_mp3_explorer = false;
        music_mod::openSystemMp3Picker();
    }

    s_sets_manual_gb[0]  = { "Двигать КПП и сцепление", SET_BUTTON, &btn_manual_edit_pos_open, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_manual_gb[1]  = { "Вид коробки", SET_TYPE, NULL, NULL, &opt_manual_ui_style, 2, manual_ui_style_names, 0, 0, 0, NULL };
    s_sets_manual_gb[2]  = { "Режим сцепления", SET_TYPE, NULL, NULL, &opt_manual_clutch_mode, 2, manual_clutch_mode_names, 0, 0, 0, NULL };
    s_sets_manual_gb[3]  = { "Режим педали", SET_TYPE, NULL, NULL, &opt_clutch_input_mode, 2, clutch_input_mode_names, 0, 0, 0, NULL };
    s_sets_manual_gb[4]  = { "Точка схватывания", SET_SLIDER, NULL, &opt_clutch_bite_point, NULL, 0, NULL, 0.15f, 0.85f, 0.05f, NULL };
    s_sets_manual_gb[5]  = { "Резкость схватывания", SET_SLIDER, NULL, &opt_clutch_sharpness, NULL, 0, NULL, 0.50f, 3.00f, 0.10f, NULL };
    s_sets_manual_gb[6]  = { "Скорость возврата педали", SET_SLIDER, NULL, &opt_clutch_release_speed, NULL, 0, NULL, 2.0f, 20.0f, 0.5f, NULL };
    s_sets_manual_gb[7]  = { "Порог выжима для КПП", SET_SLIDER, NULL, &opt_clutch_shift_threshold, NULL, 0, NULL, 0.25f, 0.90f, 0.05f, NULL };
    s_sets_manual_gb[8]  = { "Расположение на экране", SET_TYPE, NULL, NULL, &opt_manual_layout_preset, 2, manual_layout_preset_names, 0, 0, 0, NULL };
    s_sets_manual_gb[9]  = { "Размер КПП и педали", SET_SLIDER, NULL, &opt_manual_ui_scale, NULL, 0, NULL, 0.70f, 1.40f, 0.05f, NULL };
    s_sets_manual_gb[10] = { "Прозрачность под UI", SET_SLIDER, NULL, &opt_manual_ui_opacity, NULL, 0, NULL, 0.40f, 1.00f, 0.05f, NULL };
    s_sets_manual_gb[11] = { "Сбросить позиции КПП", SET_BUTTON, &btn_manual_reset_pos, NULL, NULL, 0, NULL, 0, 0, 0, NULL };
    s_sets_drive_swap[0] = { "Тип привода", SET_TYPE, NULL, NULL, &opt_drive_swap_type, 3, drive_swap_type_names, 0, 0, 0, NULL };

    if (btn_manual_edit_pos_open) {
        btn_manual_edit_pos_open = false;
        opt_manual_gearbox = true;
        opt_manual_edit_pos = true;
        visible = false;
        saveConfig();
    }
}

static std::string pos_str_buf;
static std::string ticket_str_buf;
static std::string entity_str_buf;
static std::string player_name_buf[16];
static std::string player_desc_buf[16];
static Vector3 player_pos_buf[16];
static int player_viewid_buf[16];

static bool confirm_pop = false;
static const char* confirm_title = nullptr;
static void (*confirm_action_fn)() = nullptr;
static int confirm_open_frame = 0;

static void confirm_open(const char* title, void (*action)()) {
    confirm_pop = true;
    confirm_title = title;
    confirm_action_fn = action;
    confirm_open_frame = ImGui::GetFrameCount();
}

static void confirmCrashRoom() { if (auth_guard::isProAuthorized()) confirm_open("Краш комнаты", actCrashRoom); }
static void confirmKickAll() { if (auth_guard::isProAuthorized()) confirm_open("Кикнуть ВСЕХ", actKickAll); }
static void confirmTpAll() { if (auth_guard::isProAuthorized()) confirm_open("ТП всех к себе", teleportAllPlayersToMe); }
static void actTossAllUp10() { if (auth_guard::isProAuthorized()) tossAllPlayersUp10(); }
static void confirmJailAll() { if (auth_guard::isProAuthorized()) confirm_open("Посадить ВСЕХ в тюрьму", jailAllPlayers); }
static void toggleFreezeAll() {
    if (auth_guard::isProAuthorized()) {
        opt_freeze_all = true;
        freezeAllPlayers(true);
    }
}

static void actExitPro() {
    auth_guard::clearSession();
    auth_guard::setFreeMode();
    g_pro_status_msg = "Ожидание ввода ключа...";
    saveConfig();
}

static void actOpenKeyInput() {
    g_show_key_dialog = true;
    g_show_version_dialog = false;
    visible = false;
}

static void actBuyKeyTg() {
    copyToClipboard(OBF_STR("@matveu_zov"), OBF_STR("Telegram для покупки ключа"));
    g_show_key_dialog = true;
    g_show_version_dialog = false;
    visible = false;
}

static void actBuyProPlusTg() {
    copyToClipboard(OBF_STR("@matveu_zov"), OBF_STR("Telegram для покупки PRO+"));
    openTelegramChatWithText("Привет, хочу купить PRO+ подписку для модов");
}

static void actRoomCopyName() {
    std::lock_guard<std::mutex> lock(g_roomInfoMutex);
    if (g_roomInfo.inRoom && !g_roomInfo.name.empty()) {
        copyToClipboard(g_roomInfo.name, "Название комнаты");
    }
}

static void actRoomCopyPassword() {
    std::lock_guard<std::mutex> lock(g_roomInfoMutex);
    if (g_roomInfo.inRoom && !g_roomInfo.password.empty()) {
        copyToClipboard(g_roomInfo.password, "Пароль комнаты");
    }
}

static void actRoomToggleVisible() {
    std::lock_guard<std::mutex> lock(g_roomInfoMutex);
    if (g_roomInfo.inRoom) {
        g_room_cmd_set_visible.store(g_roomInfo.isVisible ? 0 : 1, std::memory_order_release);
    }
}

static void actRoomToggleOpen() {
    std::lock_guard<std::mutex> lock(g_roomInfoMutex);
    if (g_roomInfo.inRoom) {
        g_room_cmd_set_open.store(g_roomInfo.isOpen ? 0 : 1, std::memory_order_release);
    }
}

static void actCopyHWID() {

}

static void actRestoreNormalAccount() {
    restoreOriginalAccount();
}

static void actUnlinkDevice() {
    unlinkDeviceFromCurrentPlayFabAccount();
    restoreOriginalAccount();
}

static void actOpenTokenManager() {
    g_show_token_dialog = true;
    g_show_version_dialog = false;
    g_show_key_dialog = false;
    menu::visible = false;
}

static void actGoToSessionTab() {
    set_tab(9);
}

static void actSlot1Toggle() {
    if (g_token_slots[0].token.empty()) {
        saveCurrentToSlot(0);
    } else {
        loginWithCustomToken(g_token_slots[0].token, g_token_slots[0].playfabId, 0);
    }
}

static void actSlot2Toggle() {
    if (g_token_slots[1].token.empty()) {
        saveCurrentToSlot(1);
    } else {
        loginWithCustomToken(g_token_slots[1].token, g_token_slots[1].playfabId, 1);
    }
}

static void actSlot3Toggle() {
    if (g_token_slots[2].token.empty()) {
        saveCurrentToSlot(2);
    } else {
        loginWithCustomToken(g_token_slots[2].token, g_token_slots[2].playfabId, 2);
    }
}

static void actClearSlot1() { clearTokenSlot(0); }
static void actClearSlot2() { clearTokenSlot(1); }
static void actClearSlot3() { clearTokenSlot(2); }

static void actQuickPasteLogin() {
    std::string clip = getClipboardText();
    if (!clip.empty()) {
        loginWithCustomToken(clip);
    }
}

static void openVersionDialog() {
    g_show_version_dialog = true;
    g_show_key_dialog = false;
}

static std::string stripNguiTags(const std::string& text);

static void appendEspVisualCells(cell* c, int& n) {
    c[n++] = {
        "Улучшенная графика",
        opt_ultra_graphics
            ? "ВКЛ: HDR + Мягкий Bloom + Цветокор + PBR асфальт + Тени"
            : "Включить в 1 клик: HDR, Bloom, цветокор, PBR асфальт и лак авто",
        &opt_ultra_graphics,
        NULL, 0, NULL, fa::magic
    };
    static std::string s_esp_desc;
    if (opt_esp_enabled) {
        s_esp_desc = std::string("ВКЛ: 3D боксы на авто") + (opt_esp_lines ? " | Линии" : "");
    } else {
        s_esp_desc = "Только 3D боксы на машины";
    }
    c[n++] = { "3D ESP (Боксы)", s_esp_desc.c_str(), &opt_esp_enabled, s_sets_esp, 6, NULL, fa::eye };
}

static int build_free_subtab_cells(cell* c, int sub_idx) {
    int n = 0;
    if (sub_idx == 0) {

        static std::string s_drift_mult_desc;
        s_drift_mult_desc = opt_drift_multiplier ? ("Умножение очков: " + std::string(drift_mult_names[opt_drift_mult_idx < 6 ? opt_drift_mult_idx : 1])) : "Выключено (Сток начисление)";

        static std::string s_drift_combo_desc;
        s_drift_combo_desc = opt_drift_never_drop_combo ? ("Комбо x" + std::to_string(opt_drift_combo_val) + " зафиксировано, очки и время не сгорают") : "Выключено (Сток таймер)";

        static std::string s_drift_angle_desc;
        s_drift_angle_desc = opt_drift_angle_assist ? ("Удержание заноса: " + std::to_string((int)opt_drift_assist_angle) + "° (Anti-Spin)") : "Выключено";

        static std::string s_drift_phys_desc;
        s_drift_phys_desc = opt_drift_physics ? ("100% зацеп передка + " + std::string(drift_slip_names[opt_drift_slip_idx < 3 ? opt_drift_slip_idx : 1])) : "Стандартное сцепление шин";

        c[n++] = { "Множитель очков дрифта", s_drift_mult_desc.c_str(), &opt_drift_multiplier, s_sets_drift_mult, 1, NULL, fa::bolt };
        c[n++] = { "Защита комбо (Never Drop)", s_drift_combo_desc.c_str(), &opt_drift_never_drop_combo, s_sets_drift_combo, 1, NULL, fa::shield };
        c[n++] = { "Ассистент угла (Anti-Spin)", s_drift_angle_desc.c_str(), &opt_drift_angle_assist, s_sets_drift_angle, 1, NULL, fa::compass };
        c[n++] = { "Дрифт-физика для всех авто", s_drift_phys_desc.c_str(), &opt_drift_physics, s_sets_drift_slip, 2, NULL, fa::road };
        c[n++] = { "Фарм наград 1v1 (Фейк 6 мест)", (opt_fake_max_players_6 ? "ВКЛ: CloudScript начислит фулл награду как за 6 чел" : "ВЫКЛ: Обычное количество мест в комнате"), &opt_fake_max_players_6, NULL, 0, NULL, fa::magic };
    } else if (sub_idx == 1) {

        c[n++] = { "Проход сквозь стены", (opt_noclip_ignore_layers ? "Игнорирование коллизий слоев (Сквозь дома и заборы)" : "Обычные коллизии"), &opt_noclip_ignore_layers, NULL, 0, NULL, fa::ghost };
        c[n++] = { "Рывок сквозь стену", "Телепортирует на 10 метров вперед по направлению", NULL, NULL, 0, actNoclipStepCall, fa::forward };
        c[n++] = { "3D Маркеры точек", (opt_tp_markers ? "Подсветка слотов в мире" : "Маркеры скрыты"), &opt_tp_markers, NULL, 0, NULL, fa::map_marker };
        c[n++] = { "Сохранить слот 1", "Записать точку 1", NULL, NULL, 0, saveSlot1, fa::save };
        c[n++] = { "ТП в слот 1", (hasSavedPos[0] ? "Телепорт в слот 1" : "Точка 1 не сохранена"), NULL, NULL, 0, tpSlot1, fa::road };
        c[n++] = { "Сохранить слот 2", "Записать точку 2", NULL, NULL, 0, saveSlot2, fa::save };
        c[n++] = { "ТП в слот 2", (hasSavedPos[1] ? "Телепорт в слот 2" : "Точка 2 не сохранена"), NULL, NULL, 0, tpSlot2, fa::road };
        c[n++] = { "Сохранить слот 3", "Записать точку 3", NULL, NULL, 0, saveSlot3, fa::save };
        c[n++] = { "ТП в слот 3", (hasSavedPos[2] ? "Телепорт в слот 3" : "Точка 3 не сохранена"), NULL, NULL, 0, tpSlot3, fa::road };
        c[n++] = { "Сохранить слот 4", "Записать точку 4", NULL, NULL, 0, saveSlot4, fa::save };
        c[n++] = { "ТП в слот 4", (hasSavedPos[3] ? "Телепорт в слот 4" : "Точка 4 не сохранена"), NULL, NULL, 0, tpSlot4, fa::road };
    } else if (sub_idx == 2) {

        c[n++] = { "Ракета 500 км/ч", (opt_rocket_speed_300 ? "500 км/ч + Вечный газ в пол" : "Обычная скорость"), &opt_rocket_speed_300, NULL, 0, NULL, fa::bolt };
        c[n++] = { "Бесконечное турбо", (opt_infinite_turbo ? "ВКЛ: Турбо активно в лобби и в заезде" : "Обычное турбо"), &opt_infinite_turbo, NULL, 0, NULL, fa::bolt };
        c[n++] = { "Механическая КПП (5-ступ + N)", (opt_manual_gearbox ? (opt_manual_clutch_mode == 0 ? "ВКЛ: 5-ступ + N + R (Со сцеплением)" : "ВКЛ: 5-ступ + N + R (Полуавтомат)") : "Ручная коробка + педаль сцепления под UI игры"), &opt_manual_gearbox, s_sets_manual_gb, 12, NULL, fa::tachometer };
    c[n++] = { "Свап привода", getDriveSwapDesc(), &opt_drive_swap, s_sets_drive_swap, 1, NULL, fa::cogs };
        c[n++] = { "Быстрые передачи", (opt_instant_shift ? "Переключение 0.01с" : "Обычное переключение"), &opt_instant_shift, NULL, 0, NULL, fa::tachometer };
        c[n++] = { "Машина-Призрак (Невидимка)", (opt_ghost_car ? "Полный стелс: кузов, колеса, тень и ник скрыты" : "Обычная видимость авто"), &opt_ghost_car, NULL, 0, NULL, fa::ghost };
        c[n++] = { "Полёт бога", (opt_god_flight ? "ВКЛ: Джойстик + Высота (UI управления скрыт)" : "Свободный полёт на авто (джойстик, высота, скорость)"), &opt_god_flight, s_sets_god_flight, 3, NULL, fa::bolt };
        c[n++] = { "Гравитационный Паук", (opt_spider_magnet ? (opt_spider_auto_climb ? "ВКЛ: Авто-заезд на стены + камера" : "ВКЛ: Прижим к стенам и потолку") : "ВЫКЛ (Езда по стенам и потолку - раскрой настройки)"), &opt_spider_magnet, s_sets_spider, 4, NULL, fa::magnet };
        c[n++] = { "Размер машины", (opt_car_scale ? "Масштаб изменен" : "Обычный размер"), &opt_car_scale, s_sets_car_scale, 1, NULL, fa::expand };
        c[n++] = { "Стенс / Развал и Вылет", (opt_stance_enabled ? "Стенс активен (Синхронизация в сети)" : "Заводская геометрия подвески"), &opt_stance_enabled, s_sets_stance, 5, NULL, fa::car };
        c[n++] = { "Подбросить машину (Fling)", "Подбросить вверх", NULL, s_sets_fling, 1, actFling, fa::arrow_up };
        if (isProPlusAuthorized() || auth_guard::isProAuthorized()) {
            c[n++] = { "Скример (FNAF Pig Demon)", getScreamerCardSubtext(), NULL, NULL, 0, actTriggerScreamer, fa::ghost };
        } else {
            c[n++] = { "Скример (FNAF Pig Demon) 🔒", OBF_STR("Только для PRO / PRO+ • Купить у @matveu_zov"), NULL, NULL, 0, actBuyKeyTg, fa::lock };
        }
        if (btn_paste_chat_spam) {
            btn_paste_chat_spam = false;
            std::string clip = getClipboardText();
            if (!clip.empty()) opt_chat_spam_text = clip;
        }
        if (btn_send_chat_once) {
            btn_send_chat_once = false;
            triggerChatSendOnce();
        }
        static std::string chat_spam_desc_mod;
        chat_spam_desc_mod = (opt_chat_spammer ? "СПАМ ВКЛ (МАКС. СКОРОСТЬ): " : "Текст: ") + opt_chat_spam_text;
        c[n++] = { "Быстрый спамер в чат", chat_spam_desc_mod.c_str(), &opt_chat_spammer, s_sets_chat_spammer, 5, NULL, fa::bolt };
        c[n++] = { "Военный БПЛА MQ-9 (Дрон)", formatEpakSubtext(EPAK_MQ9, opt_drone_enabled, "MQ-9 Reaper активен: джойстик на экране", "Ударный БПЛА с ракетами Hellfire и FLIR"), &opt_drone_enabled, s_sets_drone, 4, NULL, fa::compass };
        c[n++] = { "Футбол: Управление мячом", (opt_ball_hud_visible ? (opt_ball_ctrl_active ? "ВКЛ: Джойстик и 3-е лицо мяча активны" : "Кнопка на HUD в Футболе (не мешает рулю)") : "Кнопка на HUD скрыта"), &opt_ball_hud_visible, s_sets_football_ball, 5, NULL, fa::gamepad };
        c[n++] = { "Рекламная Газель @ElementMOD", (opt_ad_gazelle ? "ВКЛ: Газель @ElementMOD в мире + пиар" : "Сетевая Газель + притягивание камер игроков"), &opt_ad_gazelle, s_sets_ad_gazelle, 4, NULL, fa::car };
        static std::string ds4_car_desc;
        if (opt_ds4_enabled) {
            ds4_car_desc = (g_ds4.connected ? ("[OK] " + g_ds4.deviceName + " | ") : "Ожидание BT | ") + std::string("R2-Газ L2-Торм Буст+10 Ручник");
        } else {
            ds4_car_desc = "Управление с геймпада выключено";
        }
        c[n++] = { "Геймпад DualShock 4 (BT)", ds4_car_desc.c_str(), &opt_ds4_enabled, s_sets_ds4, 3, NULL, fa::gamepad };
        c[n++] = { "Клоны машин", (autoCloneEnabled ? (clone_mode == 1 ? "Спам машинами" : "Одиночная машина") : "Спавн клонов выключен"), &autoCloneEnabled, s_sets_clone, 3, NULL, fa::car };
        c[n++] = { "Удалить все объекты", getDestroyAllSpawnedDesc(), NULL, NULL, 0, actDestroyAllSpawned, fa::trash };
    } else if (sub_idx == 3) {

        appendEspVisualCells(c, n);
        static std::string view_dist_buf;
        view_dist_buf = std::to_string((int)opt_view_distance) + "м (Дальность)";
        c[n++] = { "Чамсы (Chams)", (chamsint > 0 ? Chams[chamsint] : "Подсветка игроков"), NULL, s_sets_chams, 5, NULL, fa::eye };
        c[n++] = { "RGB-неон на ходу", (opt_neon_custom ? (opt_neon_rainbow ? "Радуга (RGB) + синхронизация" : "Свой цвет + синхронизация") : "Обычный неон"), &opt_neon_custom, s_sets_neon, 3, NULL, fa::bolt };
        c[n++] = { "Черное небо", (opt_black_sky ? "Космический темный фон" : "Стандартное небо"), &opt_black_sky, NULL, 0, NULL, fa::eye };
        c[n++] = { "Угол обзора (FOV)", (opt_custom_fov ? "FOV изменен" : "Обычная камера"), &opt_custom_fov, s_sets_fov, 1, NULL, fa::camera };
        c[n++] = { "Вид от 1-го лица (Салон)", (opt_fpv_view ? "ВКЛ: Камера в салоне за рулём" : "Вид снаружи (из глаз водителя)"), &opt_fpv_view, s_sets_fpv, 5, NULL, fa::camera };
        c[n++] = { "Дистанция видимости", (opt_custom_view_distance ? view_dist_buf.c_str() : "Стандартная дальность"), &opt_custom_view_distance, s_sets_view_distance, 1, NULL, fa::camera };
        c[n++] = { "Неоновый шлейф (Трейл)", (opt_motion_trail ? trail_color_names[opt_trail_color_mode >= 0 && opt_trail_color_mode < 6 ? opt_trail_color_mode : 0] : "Выключен"), &opt_motion_trail, s_sets_trail, 2, NULL, fa::car };
        c[n++] = { "Фиолетовая Аура (Infinity)", (opt_purple_aura ? "Огненная 3D аура + свет вокруг авто" : "Выключена"), &opt_purple_aura, s_sets_aura, 1, NULL, fa::bolt };
        c[n++] = { "Премиум Шейдер кузова", (opt_gold_led_body ? body_shader_style_names[(opt_body_shader_style >= 0 && opt_body_shader_style < 6) ? opt_body_shader_style : 0] : "Хром, Хамелеон, Кованый Карбон, Соты (PBR днём и ночью)"), &opt_gold_led_body, s_sets_gold_led, 5, NULL, fa::magic };
        c[n++] = { "Трон Пол (Только пол)", (opt_tron_floor_vfx ? "ВКЛ: Неоновая сетка + волна строго на полу" : "Обычный пол карты"), &opt_tron_floor_vfx, s_sets_tron_floor, 1, NULL, fa::road };
        c[n++] = { "Снегопад 3D (FrozenLake)", (opt_snow_fall ? "3D снег на всех картах и в меню" : "Снегопад выключен"), &opt_snow_fall, s_sets_snow_fall, 3, NULL, fa::magic };
        c[n++] = { "Снежный Колизей (Зима)", (opt_snow_colosseum ? (opt_snow_ice_drift ? "Зима + Гололёд (Дрифт)" : "Заснеженная арена") : "Обычная арена"), &opt_snow_colosseum, s_sets_snow_colosseum, 2, NULL, fa::magic };
        c[n++] = { "Зимний гараж (Новогодний)", formatEpakSubtext(EPAK_WINTER_GARAGE, opt_garage_trees, "ВКЛ: Мороз -5°C, задутый снег, ёлка, гирлянды, свет", "Морозное -5°C обновление гаража: иней, снег от калитки, ёлка, гирлянды, снег"), &opt_garage_trees, s_sets_garage_trees, 3, NULL, fa::magic };
    } else if (sub_idx == 4) {

        appendModCarCells(c, n);
    }
    c[n++] = { OBF_STR("Активировать PRO"), OBF_STR("Разблокировать админку, скинченджер и спавн | @matveu_zov"), NULL, NULL, 0, actOpenKeyInput, fa::crown };
    return n;
}

static void appendProfileSubscriptionCells(cell* c, int& n, bool is_pro) {
    static std::string pro_status_str;
    static std::string pro_time_left_str;
    static std::string pro_key_str;
    static std::string hwid_str;

    if (is_pro) {
        bool is_pp = isProPlusAuthorized();
        bool is_lt = auth_guard::isLifetimePlan();
        int days_l = auth_guard::getDaysLeft();
        pro_status_str = is_pp ? (is_lt ? OBF_STR("[PRO+] Lifetime навсегда") : OBF_STR("[PRO+] Подписка активна"))
                               : (is_lt ? OBF_STR("[PRO] Lifetime навсегда") : OBF_STR("[PRO] Подписка активна"));
        pro_time_left_str = is_lt ? OBF_STR("Навсегда (Бессрочно)") : (std::to_string(days_l) + OBF_STR(" дн. осталось"));
    } else {
        pro_status_str = "Бесплатная версия (Free)";
        pro_time_left_str = OBF_STR("Подписка не активна");
    }

    pro_key_str = auth_guard::hasProKey() ? auth_guard::getProKeyMasked() : std::string(OBF_STR("Ключ не введён"));
    hwid_str = getDeviceHWID();

    c[n++] = { "Статус подписки", pro_status_str.c_str(), NULL, NULL, 0, NULL, fa::shield };
    c[n++] = { "Срок действия ключа", pro_time_left_str.c_str(), NULL, NULL, 0, NULL, fa::clock };
    c[n++] = { "Текущий ключ", pro_key_str.c_str(), NULL, NULL, 0, NULL, fa::key };
    c[n++] = { OBF_STR("Ваш HWID"), hwid_str.c_str(), NULL, NULL, 0, NULL, fa::shield };
    if (opt_has_custom_login_token) {
        c[n++] = { "Вход по токену: [АКТИВЕН]", "Нажмите для возврата на обычный аккаунт", NULL, NULL, 0, actRestoreNormalAccount, fa::refresh };
    }
    c[n++] = { OBF_STR("Вставить PRO ключ"), OBF_STR("Активировать или сменить ключ"), NULL, NULL, 0, actOpenKeyInput, fa::key };
    if (is_pro) {
        c[n++] = { "Выйти из PRO", "Перейти на бесплатную версию", NULL, NULL, 0, actExitPro, fa::user_times };
    }
}

static int build_cells_modern(cell* c) {
    int n = 0;
    bool is_pro = auth_guard::isProAuthorized();

    static bool s_pro_defaults_set_modern = false;
    if (is_pro && !s_pro_defaults_set_modern) {
        s_pro_defaults_set_modern = true;
        opt_anti_ban = true;
        opt_anti_kick = true;
        if (!opt_spoof_playfab_id) {
            opt_spoofed_playfab_id = generateRandomPlayFabId();
            opt_spoof_playfab_id = true;
            saveConfig();
        }
    }

    if (tab == 0) {
        if (!is_pro) {
            return build_free_subtab_cells(c, sub);
        }

        if (g_playFabAuthCtx == 0) g_playFabAuthCtx = getPlayFabAuthCtx();
        c[n++] = { "Статус входа", (g_playFabAuthCtx != 0 ? "Связь с сервером: [OK]" : "Ожидание подключения..."), NULL, NULL, 0, NULL, fa::user };
        static std::string pf_id_desc;
        if (opt_spoof_playfab_id && !opt_spoofed_playfab_id.empty()) {
            pf_id_desc = "Спуфер активен: " + opt_spoofed_playfab_id;
        } else {
            pf_id_desc = "Спуфер выключен (Реальный ID)";
        }
        c[n++] = { "Спуфер ID Игрока", pf_id_desc.c_str(), &opt_spoof_playfab_id, s_sets_spoof_id, 4, NULL, fa::shield };
        c[n++] = { "Анти-бан (Защита)", (opt_anti_ban ? "Блокировка репортов и банов активна" : "Защита выключена"), &opt_anti_ban, NULL, 0, NULL, fa::shield };
        c[n++] = { "Анти-кик (Защита)", (opt_anti_kick ? "Защита от кика активна" : "Защита выключена"), &opt_anti_kick, NULL, 0, NULL, fa::shield };
        c[n++] = { "Анти-монетомет", (opt_coin_anti_tp ? (opt_coin_repel_others ? "Защита активна • Отталкивание чужих авто ВКЛ" : "Защитный куб вокруг монеты активен") : "Защита от принудительного ТП к монете"), &opt_coin_anti_tp, s_sets_anti_coin, 1, NULL, fa::shield };
        c[n++] = { "Всегда верный пароль румы", (opt_bypass_room_password ? "Любой пароль подходит для входа в комнату" : "Обычная проверка пароля"), &opt_bypass_room_password, NULL, 0, NULL, fa::key };
        c[n++] = { "Показать токен", (showTokens ? "Токен открыт" : "Показать токен аккаунта"), &showTokens, NULL, 0, NULL, fa::key };
        if (showTokens && g_playFabAuthCtx != 0) {
            uintptr_t pTicket = 0;
            KittyMemory::memRead(&pTicket, reinterpret_cast<void*>(g_playFabAuthCtx + 0x18), sizeof(uintptr_t));
            std::string ticket = readMonoString_menu(pTicket);
            ticket_str_buf = ticket.empty() ? "Токен не найден" : ticket;
            c[n++] = { "Токен аккаунта", ticket_str_buf.c_str(), NULL, NULL, 0, NULL, fa::shield };
            c[n++] = { "Скопировать токен", "Нажми для копирования", NULL, NULL, 0, copyAccountToken, fa::copy };
        }

        static std::string s_acc_link_desc;
        if (opt_has_custom_login_token) {
            s_acc_link_desc = "Токен активен | Нажми для управления сессиями";
        } else {
            s_acc_link_desc = "Родной профиль | Нажми для перехода к слотам";
        }
        c[n++] = { "Вкладка «Сессия»", s_acc_link_desc.c_str(), NULL, NULL, 0, actGoToSessionTab, fa::key };
        if (opt_has_custom_login_token) {
            c[n++] = { "Вернуться на свой аккаунт", "Сбросить чужой токен и вернуть профиль телефона", NULL, NULL, 0, actRestoreNormalAccount, fa::refresh };
        }
    } else if (tab == 1) {

        char buf[128];
        snprintf(buf, sizeof(buf), "X: %.1f | Y: %.1f | Z: %.1f", carpos.x, carpos.y, carpos.z);
        pos_str_buf = buf;
        c[n++] = { "3D Маркеры точек", (opt_tp_markers ? "Подсветка слотов в мире" : "Маркеры скрыты"), &opt_tp_markers, NULL, 0, NULL, fa::map_marker };
        c[n++] = { "Координаты", pos_str_buf.c_str(), NULL, NULL, 0, NULL, fa::location };
        c[n++] = { "Сохранить слот 1", "Записать точку 1", NULL, NULL, 0, saveSlot1, fa::save };
        c[n++] = { "ТП в слот 1", (hasSavedPos[0] ? "Телепорт в слот 1" : "Точка 1 не сохранена"), NULL, NULL, 0, tpSlot1, fa::road };
        c[n++] = { "Сохранить слот 2", "Записать точку 2", NULL, NULL, 0, saveSlot2, fa::save };
        c[n++] = { "ТП в слот 2", (hasSavedPos[1] ? "Телепорт в слот 2" : "Точка 2 не сохранена"), NULL, NULL, 0, tpSlot2, fa::road };
        c[n++] = { "Сохранить слот 3", "Записать точку 3", NULL, NULL, 0, saveSlot3, fa::save };
        c[n++] = { "ТП в слот 3", (hasSavedPos[2] ? "Телепорт в слот 3" : "Точка 3 не сохранена"), NULL, NULL, 0, tpSlot3, fa::road };
        c[n++] = { "Сохранить слот 4", "Записать точку 4", NULL, NULL, 0, saveSlot4, fa::save };
        c[n++] = { "ТП в слот 4", (hasSavedPos[3] ? "Телепорт в слот 4" : "Точка 4 не сохранена"), NULL, NULL, 0, tpSlot4, fa::road };
    } else if (tab == 2) {

        {
            static std::string current_skin_desc_buf;
            std::string curInfo = getCurrentSkinInfo();
            if (g_skin_current_car_id < 0 && curInfo == "Не в игре") {
                current_skin_desc_buf = "Войдите в гараж";
            } else {
                current_skin_desc_buf = curInfo + " | " + std::string(g_skin_names_ptrs[(selected_skin_idx >= 0 && selected_skin_idx < g_skin_names_count) ? selected_skin_idx : 0]);
            }
            c[n++] = { "Скинченджер (В игре)", current_skin_desc_buf.c_str(), NULL, s_sets_skin_list, 2, actApplySelectedSkin, fa::palette };
        }
        if (is_pro) {
            c[n++] = { "Разблокировать все авто", (opt_unlock_all_cars ? "Все 37 авто открыты для выбора и прокачки!" : "Обычный гараж"), &opt_unlock_all_cars, s_sets_unlock_pump, 1, NULL, fa::unlock };
            c[n++] = { "Бесплатные скины (Рынок)", (opt_free_market_skins ? "Любой скин с рынка берётся бесплатно" : "Обычная покупка скинов"), &opt_free_market_skins, NULL, 0, NULL, fa::palette };
            c[n++] = { "Трение колес", (opt_wheel_friction ? "Сцепление изменено" : "Обычное сцепление"), &opt_wheel_friction, s_sets_wheel_friction, 2, NULL, fa::car };
            c[n++] = { "Заварка дифференциала", (opt_diff_lock ? "Заварен (100%)" : "Обычный дифференциал"), &opt_diff_lock, NULL, 0, NULL, fa::lock };
        } else {
            c[n++] = { "Разблокировать все авто 🔒", OBF_STR("Купи ключ у @matveu_zov для разблокировки"), NULL, NULL, 0, actBuyKeyTg, fa::lock };
            c[n++] = { "Трение колес 🔒", OBF_STR("Купи ключ у @matveu_zov для разблокировки"), NULL, NULL, 0, actBuyKeyTg, fa::lock };
            c[n++] = { "Заварка дифференциала 🔒", OBF_STR("Купи ключ у @matveu_zov для разблокировки"), NULL, NULL, 0, actBuyKeyTg, fa::lock };
        }
        c[n++] = { "Проход сквозь стены", (opt_noclip_ignore_layers ? "Игнорирование коллизий слоев (Сквозь дома и заборы)" : "Обычные коллизии"), &opt_noclip_ignore_layers, NULL, 0, NULL, fa::ghost };
        c[n++] = { "Рывок сквозь стену", "Телепортирует на 10 метров вперед по направлению", NULL, NULL, 0, actNoclipStepCall, fa::forward };
        c[n++] = { "Подбросить машину (Fling)", "Подбросить вверх", NULL, s_sets_fling, 1, actFling, fa::arrow_up };
        if (isProPlusAuthorized() || auth_guard::isProAuthorized()) {
            c[n++] = { "Скример (FNAF Pig Demon)", getScreamerCardSubtext(), NULL, NULL, 0, actTriggerScreamer, fa::ghost };
        } else {
            c[n++] = { "Скример (FNAF Pig Demon) 🔒", OBF_STR("Только для PRO / PRO+ • Купить у @matveu_zov"), NULL, NULL, 0, actBuyKeyTg, fa::lock };
        }
        if (btn_paste_chat_spam) {
            btn_paste_chat_spam = false;
            std::string clip = getClipboardText();
            if (!clip.empty()) opt_chat_spam_text = clip;
        }
        if (btn_send_chat_once) {
            btn_send_chat_once = false;
            triggerChatSendOnce();
        }
        static std::string chat_spam_desc_mod;
        chat_spam_desc_mod = (opt_chat_spammer ? "СПАМ ВКЛ (МАКС. СКОРОСТЬ): " : "Текст: ") + opt_chat_spam_text;
        c[n++] = { "Быстрый спамер в чат", chat_spam_desc_mod.c_str(), &opt_chat_spammer, s_sets_chat_spammer, 5, NULL, fa::bolt };
        c[n++] = { "Ракета 500 км/ч", (opt_rocket_speed_300 ? "500 км/ч + Вечный газ в пол" : "Обычная скорость"), &opt_rocket_speed_300, NULL, 0, NULL, fa::bolt };
        c[n++] = { "Бесконечное турбо", (opt_infinite_turbo ? "ВКЛ: Турбо активно в лобби и в заезде" : "Обычное турбо"), &opt_infinite_turbo, NULL, 0, NULL, fa::bolt };
        c[n++] = { "Механическая КПП (5-ступ + N)", (opt_manual_gearbox ? (opt_manual_clutch_mode == 0 ? "ВКЛ: 5-ступ + N + R (Со сцеплением)" : "ВКЛ: 5-ступ + N + R (Полуавтомат)") : "Ручная коробка + педаль сцепления под UI игры"), &opt_manual_gearbox, s_sets_manual_gb, 12, NULL, fa::tachometer };
    c[n++] = { "Свап привода", getDriveSwapDesc(), &opt_drive_swap, s_sets_drive_swap, 1, NULL, fa::cogs };
        c[n++] = { "Быстрые передачи", (opt_instant_shift ? "Переключение 0.01с" : "Обычное переключение"), &opt_instant_shift, NULL, 0, NULL, fa::tachometer };
        c[n++] = { "Машина-Призрак (Невидимка)", (opt_ghost_car ? "Полный стелс: кузов, колеса, тень и ник скрыты" : "Обычная видимость авто"), &opt_ghost_car, NULL, 0, NULL, fa::ghost };
        c[n++] = { "Полёт бога", (opt_god_flight ? "ВКЛ: Джойстик + Высота (UI управления скрыт)" : "Свободный полёт на авто (джойстик, высота, скорость)"), &opt_god_flight, s_sets_god_flight, 3, NULL, fa::bolt };
        c[n++] = { "Гравитационный Паук", (opt_spider_magnet ? (opt_spider_auto_climb ? "ВКЛ: Авто-заезд на стены + камера" : "ВКЛ: Прижим к стенам и потолку") : "ВЫКЛ (Езда по стенам и потолку - раскрой настройки)"), &opt_spider_magnet, s_sets_spider, 4, NULL, fa::magnet };
        c[n++] = { "Размер машины", (opt_car_scale ? "Масштаб изменен" : "Обычный размер"), &opt_car_scale, s_sets_car_scale, 1, NULL, fa::expand };
        c[n++] = { "Стенс / Развал и Вылет", (opt_stance_enabled ? "Стенс активен (Синхронизация в сети)" : "Заводская геометрия подвески"), &opt_stance_enabled, s_sets_stance, 5, NULL, fa::car };
    } else if (tab == 3) {

        static std::string s_drift_mult_desc;
        s_drift_mult_desc = opt_drift_multiplier ? ("Умножение очков: " + std::string(drift_mult_names[opt_drift_mult_idx < 6 ? opt_drift_mult_idx : 1])) : "Выключено (Сток начисление)";

        static std::string s_drift_combo_desc;
        s_drift_combo_desc = opt_drift_never_drop_combo ? ("Комбо x" + std::to_string(opt_drift_combo_val) + " зафиксировано, очки и время не сгорают") : "Выключено (Сток таймер)";

        static std::string s_drift_angle_desc;
        s_drift_angle_desc = opt_drift_angle_assist ? ("Удержание заноса: " + std::to_string((int)opt_drift_assist_angle) + "° (Anti-Spin)") : "Выключено";

        static std::string s_drift_phys_desc;
        s_drift_phys_desc = opt_drift_physics ? ("100% зацеп передка + " + std::string(drift_slip_names[opt_drift_slip_idx < 3 ? opt_drift_slip_idx : 1])) : "Стандартное сцепление шин";

        c[n++] = { "Множитель очков дрифта", s_drift_mult_desc.c_str(), &opt_drift_multiplier, s_sets_drift_mult, 1, NULL, fa::bolt };
        c[n++] = { "Защита комбо (Never Drop)", s_drift_combo_desc.c_str(), &opt_drift_never_drop_combo, s_sets_drift_combo, 1, NULL, fa::shield };
        c[n++] = { "Ассистент угла (Anti-Spin)", s_drift_angle_desc.c_str(), &opt_drift_angle_assist, s_sets_drift_angle, 1, NULL, fa::compass };
        c[n++] = { "Дрифт-физика для всех авто", s_drift_phys_desc.c_str(), &opt_drift_physics, s_sets_drift_slip, 2, NULL, fa::road };
    } else if (tab == 4) {

        appendEspVisualCells(c, n);
        static std::string view_dist_buf;
        view_dist_buf = std::to_string((int)opt_view_distance) + "м (Дальность)";
        c[n++] = { "Чамсы (Chams)", (chamsint > 0 ? Chams[chamsint] : "Подсветка игроков"), NULL, s_sets_chams, 5, NULL, fa::eye };
        c[n++] = { "RGB-неон на ходу", (opt_neon_custom ? (opt_neon_rainbow ? "Радуга (RGB) + синхронизация" : "Свой цвет + синхронизация") : "Обычный неон"), &opt_neon_custom, s_sets_neon, 3, NULL, fa::bolt };
        c[n++] = { "Черное небо", (opt_black_sky ? "Космический темный фон" : "Стандартное небо"), &opt_black_sky, NULL, 0, NULL, fa::eye };
        c[n++] = { "Угол обзора (FOV)", (opt_custom_fov ? "FOV изменен" : "Обычная камера"), &opt_custom_fov, s_sets_fov, 1, NULL, fa::camera };
        c[n++] = { "Вид от 1-го лица (Салон)", (opt_fpv_view ? "ВКЛ: Камера в салоне за рулём" : "Вид снаружи (из глаз водителя)"), &opt_fpv_view, s_sets_fpv, 5, NULL, fa::camera };
        c[n++] = { "Дистанция видимости", (opt_custom_view_distance ? view_dist_buf.c_str() : "Стандартная дальность"), &opt_custom_view_distance, s_sets_view_distance, 1, NULL, fa::camera };
        c[n++] = { "Неоновый шлейф (Трейл)", (opt_motion_trail ? trail_color_names[opt_trail_color_mode >= 0 && opt_trail_color_mode < 6 ? opt_trail_color_mode : 0] : "Выключен"), &opt_motion_trail, s_sets_trail, 2, NULL, fa::car };
        c[n++] = { "Фиолетовая Аура (Infinity)", (opt_purple_aura ? "Огненная 3D аура + свет вокруг авто" : "Выключена"), &opt_purple_aura, s_sets_aura, 1, NULL, fa::bolt };
        c[n++] = { "Премиум Шейдер кузова", (opt_gold_led_body ? body_shader_style_names[(opt_body_shader_style >= 0 && opt_body_shader_style < 6) ? opt_body_shader_style : 0] : "Хром, Хамелеон, Кованый Карбон, Соты (PBR днём и ночью)"), &opt_gold_led_body, s_sets_gold_led, 5, NULL, fa::magic };
        c[n++] = { "Трон Пол (Только пол)", (opt_tron_floor_vfx ? "ВКЛ: Неоновая сетка + волна строго на полу" : "Обычный пол карты"), &opt_tron_floor_vfx, s_sets_tron_floor, 1, NULL, fa::road };
        c[n++] = { "Снегопад 3D (FrozenLake)", (opt_snow_fall ? "3D снег на всех картах и в меню" : "Снегопад выключен"), &opt_snow_fall, s_sets_snow_fall, 3, NULL, fa::magic };
        c[n++] = { "Снежный Колизей (Зима)", (opt_snow_colosseum ? (opt_snow_ice_drift ? "Зима + Гололёд (Дрифт)" : "Заснеженная арена") : "Обычная арена"), &opt_snow_colosseum, s_sets_snow_colosseum, 2, NULL, fa::magic };
        c[n++] = { "Зимний гараж (Новогодний)", formatEpakSubtext(EPAK_WINTER_GARAGE, opt_garage_trees, "ВКЛ: Мороз -5°C, задутый снег, ёлка, гирлянды, свет", "Морозное -5°C обновление гаража: иней, снег от калитки, ёлка, гирлянды, снег"), &opt_garage_trees, s_sets_garage_trees, 3, NULL, fa::magic };
    } else if (tab == 5) {

        if (!is_pro) {
            c[n++] = { "[PRO] Вкладка «Объекты» закрыта", OBF_STR("Купи ключ в тг @matveu_zov для разблокировки"), NULL, NULL, 0, actBuyKeyTg, fa::lock };
            c[n++] = { OBF_STR("Купить PRO ключ"), OBF_STR("149 руб (7д) • 250 руб (мес) • 450 руб (навсегда) | @matveu_zov"), NULL, NULL, 0, actBuyKeyTg, fa::key };
            c[n++] = { OBF_STR("Ввести имеющийся ключ"), OBF_STR("Активировать PRO подписку"), NULL, NULL, 0, actOpenKeyInput, fa::shield };
        } else {
            static std::string b_info, z_info, p_info, coin_info, ramp_info;
            static std::string s_prop_desc_m, s_belaz_desc_m, s_block_desc_m, s_ramp_desc_m;
            b_info = "Создано: " + std::to_string(g_spawned_blocks_count.load()) + " шт.";
            z_info = "Создано: " + std::to_string(g_spawned_belaz_count.load()) + " шт.";
            p_info = "Создано: " + std::to_string(g_spawned_props_count.load()) + " шт.";
            coin_info = "Создано: " + std::to_string(g_spawned_coins_count.load()) + " шт.";
            ramp_info = "Создано: " + std::to_string(g_spawned_ramps_count.load()) + " шт.";
            s_belaz_desc_m = "Сетевой самосвал | " + z_info;
            s_block_desc_m = "Бетонный блок 3.5м сзади | " + b_info;
            s_ramp_desc_m  = "Вогнутая рампа с физикой 5м перед авто | " + ramp_info;

            static std::string s_obj_del_desc_m;
            int delC = g_obj_deleter_deleted_count.load(std::memory_order_relaxed);
            s_obj_del_desc_m = opt_obj_deleter
                ? ("ВКЛ: нажми 2 раза по любому объекту | Удалено: " + std::to_string(delC))
                : "2 тапа по любому объекту (даже без коллизии) -> удаление с Undo";
            c[n++] = { "Удаление объектов карты (2 тапа)", s_obj_del_desc_m.c_str(), &opt_obj_deleter, s_sets_obj_deleter, 4, NULL, fa::trash };

            if (opt_fun_mode == 0) {
                s_prop_desc_m = std::string(interactive_props_names[opt_selected_prop_idx >= 0 && opt_selected_prop_idx < 9 ? opt_selected_prop_idx : 0]) + " | " + p_info;
                c[n++] = { "Сброс выбранного объекта", s_prop_desc_m.c_str(), NULL, s_sets_interactive_props, 1, actSpawnSelectedProp, fa::cube };
            } else {
                s_prop_desc_m = opt_auto_spawn_prop
                    ? ("Спам активен (" + std::string(interactive_props_names[opt_selected_prop_idx >= 0 && opt_selected_prop_idx < 9 ? opt_selected_prop_idx : 0]) + ") | " + p_info)
                    : ("Тумблер выключен | " + p_info);
                c[n++] = { "Авто-спам объектов (Выбор)", s_prop_desc_m.c_str(), &opt_auto_spawn_prop, s_sets_interactive_props, 2, actSpawnSelectedProp, fa::cube };
            }

            c[n++] = { "Спавн префаба из каталога", all_cars_names_static[custom_prefab_idx < 38 ? custom_prefab_idx : 0], NULL, s_sets_custom_prefab, 1, actSpawnCatalogPrefab, fa::sync };
            c[n++] = { "Управление монетой (Freeplay)", coin_info.c_str(), NULL, s_sets_coin, 3, nullptr, fa::crown };
            c[n++] = { "Трамплин Skill Test (+5м)", s_ramp_desc_m.c_str(), NULL, NULL, 0, actSpawnSkillRamp, fa::arrow_up };
            c[n++] = { "Спавн БелАЗа (Гигант)", s_belaz_desc_m.c_str(), NULL, NULL, 0, actSpawnBelaz, fa::tachometer };
            c[n++] = { "Спавн Фургона", "Пасхальный фургон со Свалки", NULL, NULL, 0, actSpawnBBRV, fa::car };
            c[n++] = { "Спавн Блока (Баррикада)", s_block_desc_m.c_str(), NULL, NULL, 0, actSpawnBlockPrefab, fa::cube };
            c[n++] = { "Спавн Фигуры (Писюн)", "3 блока в ряд + 3 блока вверх перед машиной", NULL, NULL, 0, actSpawnBlockDick, fa::cube };
            c[n++] = { "Спавн Ящика (CarBox)", "Деревянный ящик позади", NULL, NULL, 0, actSpawnCarBox, fa::cube };
            c[n++] = { "Грузовой прицеп (Trailer)", "Длинный сетевой прицеп фуры", NULL, NULL, 0, actSpawnTrailer, fa::car };
            c[n++] = { "Удалить все объекты", getDestroyAllSpawnedDesc(), NULL, NULL, 0, actDestroyAllSpawned, fa::trash };
            c[n++] = { "Сбросить счётчики", "Обнулить статистику заспавненных объектов", NULL, NULL, 0, actResetSpawnCounters, fa::refresh };
        }
    } else if (tab == 6) {

        if (btn_paste_rub) {
            btn_paste_rub = false;
            if (auth_guard::isProAuthorized()) {
                openAndroidKeyboard(KB_TARGET_FAKE_RUB, opt_fake_rub, "Рубли (RU)", 4);
            }
        }
        if (btn_paste_gm) {
            btn_paste_gm = false;
            if (auth_guard::isProAuthorized()) {
                openAndroidKeyboard(KB_TARGET_FAKE_GM, opt_fake_gm, "Поршни (GM)", 4);
            }
        }
        if (btn_paste_fr) {
            btn_paste_fr = false;
            if (auth_guard::isProAuthorized()) {
                openAndroidKeyboard(KB_TARGET_FAKE_FR, opt_fake_fr, "Очки (FR)", 4);
            }
        }
        static std::string fake_money_desc;
        if (auth_guard::isProAuthorized()) {
            fake_money_desc = opt_fake_money ? ("RU: " + opt_fake_rub + " | GM: " + opt_fake_gm + " | FR: " + opt_fake_fr) : "Обычный баланс";
            c[n++] = { "Fake Money (PRO: Свои цифры)", fake_money_desc.c_str(), &opt_fake_money, s_sets_fake_money, 3, NULL, fa::magic };
        } else {
            fake_money_desc = opt_fake_money ? "RU: 999.999.999 | GM: 999.999.999 | FR: 500 (PRO: свои цифры)" : "Обычный баланс (PRO: свои цифры)";
            c[n++] = { "Fake Money (Бесплатно)", fake_money_desc.c_str(), &opt_fake_money, NULL, 0, NULL, fa::magic };
        }

        if (btn_paste_clan_tag) {
            btn_paste_clan_tag = false;
            openAndroidKeyboard(KB_TARGET_CLAN_TAG, opt_fake_clan_tag, "Тег клана (без скобок)", 0);
        }
        if (btn_fetch_real_clan) {
            btn_fetch_real_clan = false;
            g_trigger_fetch_clan_info.store(true);
        }
        if (btn_open_fake_clan) {
            btn_open_fake_clan = false;
            g_trigger_open_fake_clan.store(true);
        }
        if (btn_close_clan_menu) {
            btn_close_clan_menu = false;
            actCloseFakeClan();
        }
        static bool s_last_opt_fake_clan = false;
        if (s_last_opt_fake_clan && !opt_fake_clan) {
            actCloseFakeClan();
        }
        s_last_opt_fake_clan = opt_fake_clan;

        static std::string fake_clan_desc;
        std::string colorCode = getClanColorTag((int)opt_fake_clan_level);
        fake_clan_desc = opt_fake_clan ? (colorCode + "[" + opt_fake_clan_tag + "][-] " + opt_fake_clan_title + " | Ур: " + std::to_string((int)opt_fake_clan_level) + (opt_fake_clan_admin ? " | [Лидер]" : " | Участник")) : "Обычный режим";
        c[n++] = { "FAKE КЛАН", fake_clan_desc.c_str(), &opt_fake_clan, s_sets_fake_clan, 7, actOpenFakeClan, fa::shield };

        if (is_pro) {
            static std::string nick_status_desc_mod;
            nick_status_desc_mod = opt_spoof_nickname ? ("ВКЛ: " + getFormattedNickname(opt_custom_nickname)) : ("ВЫКЛ: " + getFormattedNickname(opt_custom_nickname));
            c[n++] = { "Сменить Ник (Photon)", nick_status_desc_mod.c_str(), &opt_spoof_nickname, s_sets_nick, 8, NULL, fa::user };
            static std::string nick_cur_desc_mod;
            nick_cur_desc_mod = "Текущий: " + opt_custom_nickname;
            c[n++] = { "Написать свой ник", nick_cur_desc_mod.c_str(), NULL, NULL, 0, actTypeCustomNick, fa::keyboard };
            c[n++] = { "Сбросить ник на дефолт", "ТГ ElementMOD", NULL, NULL, 0, actResetDefaultNick, fa::refresh };
        } else {
            c[n++] = { "Сменить Ник 🔒", OBF_STR("Купи ключ у @matveu_zov для разблокировки"), NULL, NULL, 0, actBuyKeyTg, fa::lock };
        }
    } else if (tab == 7) {

        c[n++] = { "Фарм наград 1v1 (Фейк 6 мест)", (opt_fake_max_players_6 ? "ВКЛ: CloudScript начислит фулл награду как за 6 чел" : "ВЫКЛ: Обычное количество мест в комнате"), &opt_fake_max_players_6, NULL, 0, NULL, fa::magic };
        if (!is_pro) {
            c[n++] = { "[PRO] Вкладка «Игроки» закрыта", OBF_STR("Купи ключ в тг @matveu_zov для разблокировки"), NULL, NULL, 0, actBuyKeyTg, fa::lock };
            c[n++] = { OBF_STR("Купить PRO ключ"), OBF_STR("149 руб (7д) • 250 руб (мес) • 450 руб (навсегда) | @matveu_zov"), NULL, NULL, 0, actBuyKeyTg, fa::key };
            c[n++] = { OBF_STR("Ввести имеющийся ключ"), OBF_STR("Активировать PRO подписку"), NULL, NULL, 0, actOpenKeyInput, fa::shield };
        } else {
            c[n++] = { "Анти-бан", (opt_anti_ban ? "Блокировка репортов и банов активна" : "Защита выключена"), &opt_anti_ban, NULL, 0, NULL, fa::shield };
            c[n++] = { "Анти-кик", (opt_anti_kick ? "Защита от кика активна" : "Защита выключена"), &opt_anti_kick, NULL, 0, NULL, fa::shield };
            c[n++] = { "Анти-монетомет", (opt_coin_anti_tp ? (opt_coin_repel_others ? "Защита активна • Отталкивание чужих авто ВКЛ" : "Защитный куб вокруг монеты активен") : "Защита от принудительного ТП к монете"), &opt_coin_anti_tp, s_sets_anti_coin, 1, NULL, fa::shield };
            c[n++] = { "Всегда верный пароль румы", (opt_bypass_room_password ? "Любой пароль подходит для входа в комнату" : "Обычная проверка пароля"), &opt_bypass_room_password, NULL, 0, NULL, fa::key };
            c[n++] = { "Стать админом", (opt_force_master ? "Мастер принудительно у вас" : "Авто-захват мастера"), &opt_force_master, NULL, 0, NULL, fa::shield };
            c[n++] = { "Украсть Корону", "Телепорт к коронованному", NULL, NULL, 0, actCrown, fa::crown };
            c[n++] = { "Вечная Корона", (opt_eternal_crown ? "Корона навечно зафиксирована за вами" : "Авто-удержание короны"), &opt_eternal_crown, NULL, 0, NULL, fa::crown };
            int finish_cd = getFinishMatchCooldownSec();
            static std::string finish_crown_desc_mod;
            static std::string finish_bomb_desc_mod;
            finish_crown_desc_mod = (finish_cd > 0) ? ("Кулдаун: доступно через " + formatCooldownMMSS(finish_cd)) : "Досрочно завершить матч Корона";
            finish_bomb_desc_mod  = (finish_cd > 0) ? ("Кулдаун: доступно через " + formatCooldownMMSS(finish_cd)) : "Досрочно завершить матч Бомба";
            c[n++] = { "Финиш матча (Корона)", finish_crown_desc_mod.c_str(), NULL, NULL, 0, actFinishCrownMatch, fa::crown, false, finish_cd };
            c[n++] = { "Анти-Бомба", (opt_anti_bomb ? "Иммунитет к бомбе и мгновенный сброс" : "Защита от передачи бомбы"), &opt_anti_bomb, NULL, 0, NULL, fa::shield };
            c[n++] = { "Финиш матча (Бомба)", finish_bomb_desc_mod.c_str(), NULL, NULL, 0, actFinishBombMatch, fa::bomb, false, finish_cd };
            c[n++] = { "Телекинез игроков", (opt_telekinesis ? "ВКЛ: 2x тап по авто -> хватай саму машину, 2 вниз=удар, крути=переворот" : "Хватай и швыряй машины игроков пальцем как в Kick the Buddy"), &opt_telekinesis, s_sets_telekinesis, 5, NULL, fa::magic };
            if (isProPlusAuthorized()) {
                c[n++] = { "Таран игроков (500 км/ч)", (opt_phantom_ram_active ? (opt_phantom_ram_spectate ? "Таран сзади! (PiP-камера)" : "Таран сзади активен!") : (opt_phantom_ram_card_enabled ? "Цель выбрана | Нажми запустить" : "Спавн авто сзади на 500 км/ч без Белазов")), &opt_phantom_ram_card_enabled, s_sets_phantom_ram, 5, NULL, fa::car };
            } else {
                c[n++] = { OBF_STR("Таран игроков (500 км/ч) 🔒"), OBF_STR("Нужен PRO+ • Авто-таран сзади + камера жертвы | @matveu_zov"), NULL, NULL, 0, actBuyProPlusTg, fa::lock };
            }
        c[n++] = { "Атака Белазов", (opt_ram_active ? (opt_ram_spectate ? "Атака Белазов! (Камера жертвы)" : "Идет атака Белазов!") : (opt_ram_card_enabled ? "Цель выбрана | Нажми старт" : "Нажми, чтобы развернуть")), &opt_ram_card_enabled, s_sets_ram, 3, NULL, fa::forward };
            c[n++] = { "Хоровод по кругу (35 км/ч)", (opt_circle_active ? "Круг активен • 35 км/ч (хитбоксы без столкновений)" : (opt_circle_expanded ? "Превью круга в 3D • Настрой диаметр и запусти" : "Нажми «Развернуть» для настройки и 3D-превью")), &opt_circle_expanded, s_sets_circle, 3, NULL, fa::users, true };
            if (g_in_crown_mode.load(std::memory_order_relaxed)) {
                c[n++] = { "Прокол шин (Заблокировано)", "Выйди из режима Корона - там прокол шин отключён", NULL, NULL, 0, NULL, fa::lock };
            } else {
                static std::string s_tp_desc_mod;
                const char* curTpTgt = (selected_ram_player >= 0 && selected_ram_player < ram_player_count && ram_player_names[selected_ram_player])
                    ? ram_player_names[selected_ram_player] : "Нет целей";
                s_tp_desc_mod = std::string("Цель: ") + curTpTgt + " | " + std::to_string((int)lroundf(opt_tire_puncture_sec)) + "с | " + g_tire_puncture_status;
                c[n++] = { "Прокол шин (Игроки)", s_tp_desc_mod.c_str(), NULL, s_sets_tire_puncture, 5, NULL, fa::bolt };
            }
            c[n++] = { "Посадить ВСЕХ в тюрьму", "Окружить машины всех игроков блоками", NULL, NULL, 0, confirmJailAll, fa::lock };
            c[n++] = { "Заморозить ВСЕХ", "Намертво остановить машины всех игроков (без блоков)", NULL, NULL, 0, toggleFreezeAll, fa::lock };
            c[n++] = { "Краш комнаты", "Выбить всех игроков из игры", NULL, NULL, 0, confirmCrashRoom, fa::bomb };
            c[n++] = { "Кикнуть ВСЕХ", "Очистить комнату", NULL, NULL, 0, confirmKickAll, fa::user_times };
            c[n++] = { "ТП всех к себе", "Сетевой ТП всех машин к вам (с возвратом ников)", NULL, NULL, 0, confirmTpAll, fa::users };
            c[n++] = { "Подбросить ВСЕХ (+10 Y)", "Резко подкинуть машины всех игроков на +10м вверх", NULL, NULL, 0, actTossAllUp10, fa::arrow_up };

            std::lock_guard<std::recursive_mutex> lock(g_playersMutex);
            int idx = 0;
            for (auto& [id, p] : g_players) {
                if (idx >= 16) break;
                player_pos_buf[idx] = p.pos;
                player_viewid_buf[idx] = p.viewId;

                std::string title = p.isLocal ? "[ВЫ] " : "";
                if (p.nick.empty()) {
                    title += "Игрок ID: " + std::to_string(p.viewId);
                } else {
                    title += p.nick;
                    if (p.nick.find('[') != std::string::npos) title += "[/b][/i][/u][/s]";
                }
                if (p.isMaster) title += " [АДМИН]";
                if (isPlayerFrozen(p.viewId)) title += " [СТОП]";
                if (isPlayerHijacked(p.viewId)) title += " [УГНАН]";
                if (!p.carName.empty()) {
                    title += " | " + p.carName;
                }
                player_name_buf[idx] = title;

                char buf[256];
                if (!p.carName.empty()) {
                    snprintf(buf, sizeof(buf), "Авто: %s | ID: %s | ViewID: %d",
                             p.carName.c_str(),
                             p.playFabId.empty() ? "Нет" : p.playFabId.c_str(),
                             p.viewId);
                } else {
                    std::string cleanNick = p.nick.empty() ? "Нет" : stripNguiTags(p.nick);
                    snprintf(buf, sizeof(buf), "Nick: %s | ID: %s | ViewID: %d",
                             cleanNick.c_str(),
                             p.playFabId.empty() ? "Неизвестен" : p.playFabId.c_str(),
                             p.viewId);
                }
                player_desc_buf[idx] = buf;

                int p_idx = idx;

                bool isFrz = isPlayerFrozen(p.viewId);
                bool isHjk = isPlayerHijacked(p.viewId);
                s_sets_player_actions[idx][0] = { "Телепорт к нему", SET_BUTTON, &player_tp_trigger[idx], NULL, NULL, 0, NULL, 0, 0, 0, NULL };
                s_sets_player_actions[idx][1] = { "Катапульта Белазом", SET_BUTTON, &player_launch_trigger[idx], NULL, NULL, 0, NULL, 0, 0, 0, NULL };
                s_sets_player_actions[idx][2] = { "Тюрьма (блоки)", SET_BUTTON, &player_jail_trigger[idx], NULL, NULL, 0, NULL, 0, 0, 0, NULL };
                s_sets_player_actions[idx][3] = { isFrz ? "Разморозить" : "Заморозить (Намертво)", SET_BUTTON, &player_freeze_trigger[idx], NULL, NULL, 0, NULL, 0, 0, 0, NULL };
                s_sets_player_actions[idx][4] = { isHjk ? "Вернуться в свою тачку" : "Угнать тачку (Вселиться)", SET_BUTTON, &player_hijack_trigger[idx], NULL, NULL, 0, NULL, 0, 0, 0, NULL };
                s_sets_player_actions[idx][5] = { "Кикнуть игрока", SET_BUTTON, &player_kick_trigger[idx], NULL, NULL, 0, NULL, 0, 0, 0, NULL };
                s_sets_player_actions[idx][6] = { "Стать админом", SET_BOOL, &opt_force_master, NULL, NULL, 0, NULL, 0, 0, 0, NULL };

                if (player_tp_trigger[p_idx]) {
                    player_tp_trigger[p_idx] = false;
                    teleportTo(player_pos_buf[p_idx]);
                }
                if (player_launch_trigger[p_idx]) {
                    player_launch_trigger[p_idx] = false;
                    launchPlayerIntoSpace(player_pos_buf[p_idx], player_viewid_buf[p_idx]);
                }
                if (player_jail_trigger[p_idx]) {
                    player_jail_trigger[p_idx] = false;
                    jailPlayerAtPos(player_pos_buf[p_idx], player_viewid_buf[p_idx]);
                }
                if (player_freeze_trigger[p_idx]) {
                    player_freeze_trigger[p_idx] = false;
                    int targetViewId = player_viewid_buf[p_idx];
                    bool currentlyFrozen = isPlayerFrozen(targetViewId);
                    freezePlayer(targetViewId, !currentlyFrozen);
                }
                if (player_hijack_trigger[p_idx]) {
                    player_hijack_trigger[p_idx] = false;
                    int targetViewId = player_viewid_buf[p_idx];
                    bool currentlyHijacked = isPlayerHijacked(targetViewId);
                    hijackPlayer(targetViewId, !currentlyHijacked);
                }
                if (player_kick_trigger[p_idx]) {
                    player_kick_trigger[p_idx] = false;
                    kickPlayer(player_viewid_buf[p_idx]);
                }

                uint8_t mb = (p.hasElementMod && !p.isLocal) ? (p.hasElementProPlus ? 3 : (p.hasElementPro ? 2 : 1)) : 0;
                c[n++] = { player_name_buf[idx].c_str(), player_desc_buf[idx].c_str(), &player_expanded[idx], s_sets_player_actions[idx], 7, NULL, fa::user, false, 0, mb };
                idx++;
            }
        }
    } else if (tab == 8) {

        c[n++] = { "Проход сквозь стены", (opt_noclip_ignore_layers ? "Игнорирование коллизий слоев (Сквозь дома и заборы)" : "Обычные коллизии"), &opt_noclip_ignore_layers, NULL, 0, NULL, fa::ghost };
        c[n++] = { "Рывок сквозь стену", "Телепортирует на 10 метров вперед по направлению", NULL, NULL, 0, actNoclipStepCall, fa::forward };
        c[n++] = { "Подбросить машину (Fling)", "Подбросить вверх", NULL, s_sets_fling, 1, actFling, fa::arrow_up };
        if (isProPlusAuthorized() || auth_guard::isProAuthorized()) {
            c[n++] = { "Скример (FNAF Pig Demon)", getScreamerCardSubtext(), NULL, NULL, 0, actTriggerScreamer, fa::ghost };
        } else {
            c[n++] = { "Скример (FNAF Pig Demon) 🔒", OBF_STR("Только для PRO / PRO+ • Купить у @matveu_zov"), NULL, NULL, 0, actBuyKeyTg, fa::lock };
        }
        if (btn_paste_chat_spam) {
            btn_paste_chat_spam = false;
            std::string clip = getClipboardText();
            if (!clip.empty()) opt_chat_spam_text = clip;
        }
        if (btn_send_chat_once) {
            btn_send_chat_once = false;
            triggerChatSendOnce();
        }
        static std::string chat_spam_desc_mod;
        chat_spam_desc_mod = (opt_chat_spammer ? "СПАМ ВКЛ (МАКС. СКОРОСТЬ): " : "Текст: ") + opt_chat_spam_text;
        c[n++] = { "Быстрый спамер в чат", chat_spam_desc_mod.c_str(), &opt_chat_spammer, s_sets_chat_spammer, 5, NULL, fa::bolt };
        c[n++] = { "Военный БПЛА MQ-9 (Дрон)", formatEpakSubtext(EPAK_MQ9, opt_drone_enabled, "MQ-9 Reaper активен: джойстик на экране", "Ударный БПЛА с ракетами Hellfire и FLIR"), &opt_drone_enabled, s_sets_drone, 4, NULL, fa::compass };
        c[n++] = { "Футбол: Управление мячом", (opt_ball_hud_visible ? (opt_ball_ctrl_active ? "ВКЛ: Джойстик и 3-е лицо мяча активны" : "Кнопка на HUD в Футболе (не мешает рулю)") : "Кнопка на HUD скрыта"), &opt_ball_hud_visible, s_sets_football_ball, 5, NULL, fa::gamepad };
        c[n++] = { "Рекламная Газель @ElementMOD", (opt_ad_gazelle ? "ВКЛ: Газель @ElementMOD в мире + пиар" : "Сетевая Газель + притягивание камер игроков"), &opt_ad_gazelle, s_sets_ad_gazelle, 4, NULL, fa::car };
        if (!is_pro) {
            c[n++] = { "[PRO] Спавн клонов и Speedhack закрыты", OBF_STR("Купи ключ в тг @matveu_zov для разблокировки"), NULL, NULL, 0, actBuyKeyTg, fa::lock };
            c[n++] = { OBF_STR("Купить PRO ключ"), OBF_STR("149 руб (7д) • 250 руб (мес) • 450 руб (навсегда) | @matveu_zov"), NULL, NULL, 0, actBuyKeyTg, fa::key };
            c[n++] = { OBF_STR("Ввести имеющийся ключ"), OBF_STR("Активировать PRO подписку"), NULL, NULL, 0, actOpenKeyInput, fa::shield };
        } else {
            static std::string c_info;
            c_info = "Создано: " + std::to_string(g_spawned_cars_count.load()) + " шт.";

            c[n++] = { "Speedhack", (opt_speedhack ? "Ускорение времени активно" : "Обычная скорость"), &opt_speedhack, s_sets_speedhack, 1, NULL, fa::tachometer };
            c[n++] = { "Клоны машин", (autoCloneEnabled ? (clone_mode == 1 ? "Спам машинами" : "Одиночная машина") : "Спавн клонов выключен"), &autoCloneEnabled, s_sets_clone, 3, NULL, fa::car };

            static std::string s_clone_desc_m;
            if (opt_fun_mode == 0) {
                s_clone_desc_m = "Спавн 1 авто позади (5.5м) | " + c_info;
                c[n++] = { "Спавн своей машины (Клон)", s_clone_desc_m.c_str(), NULL, NULL, 0, actSpawnMyCar, fa::car };
            } else {
                s_clone_desc_m = opt_auto_spawn_car
                    ? ("Спам активен (" + std::to_string((int)opt_car_spawn_rate_ms) + "мс) | " + c_info)
                    : ("Тумблер выключен | " + c_info);
                c[n++] = { "Авто-спам клонов авто", s_clone_desc_m.c_str(), &opt_auto_spawn_car, s_sets_car_spawn, 1, actSpawnMyCar, fa::car };
            }

            {
                cell& pickCarMod = c[n++];
                pickCarMod = { "Выбрать авто", (opt_custom_prefab_override ? all_cars_names_static[custom_prefab_idx < 38 ? custom_prefab_idx : 0] : "Обычный спавн (нажми на фото для выбора)"), &opt_custom_prefab_override, s_sets_custom_prefab, 1, NULL, fa::car };
                pickCarMod.prefab_photo_st = &s_sets_custom_prefab[0];
            }
            c[n++] = { "Сохранить префаб авто", (g_hasSavedCar ? "Префаб сохранен в память" : "Записать авто со всеми винилами"), NULL, NULL, 0, actSaveCarPrefab, fa::save };
            c[n++] = { "Заспавнить авто (+5м)", "Спавнит точную копию в 5м перед капотом", NULL, NULL, 0, actSpawnCarPrefabAhead, fa::car };
            c[n++] = { "Удалить все объекты", getDestroyAllSpawnedDesc(), NULL, NULL, 0, actDestroyAllSpawned, fa::trash };
            c[n++] = { "Сбросить счётчики", "Обнулить статистику заспавненных объектов", NULL, NULL, 0, actResetSpawnCounters, fa::refresh };
        }
    } else if (tab == 9) {

        {
            static std::string s_pv_desc_m;
            s_pv_desc_m = "Стекло " + std::to_string((int)opt_podval_panel) + "% / Фон " + std::to_string((int)opt_podval_backdrop) + "% / WM " + std::to_string((int)opt_watermark_alpha) + "%";
            cell& pvCell = c[n++];
            pvCell = { "Внешний вид", s_pv_desc_m.c_str(), NULL, s_sets_podval_ui, 6, NULL, fa::palette };
            pvCell.always_open = true;
        }
        c[n++] = { "Telegram", OBF_STR("@matveu_zov"), NULL, NULL, 0, actOpenPodvalTg, fa::bolt };
        c[n++] = { "Раскладка меню", menu_layout_names[opt_menu_layout == 1 ? 1 : 0], NULL, s_sets_layout, 1, NULL, fa::sliders_h };
        c[n++] = { "Быстрые HUD Бинды", (opt_hud_binds ? "Отображаются на экране (Перетаскиваемые)" : "Выключены"), &opt_hud_binds, s_sets_hud_binds, 8, NULL, fa::sliders_h };
        c[n++] = { "Пинг в Watermark", (opt_watermark_ping ? "Показывается рядом с FPS" : "Скрыт"), &opt_watermark_ping, NULL, 0, NULL, fa::tachometer };
        static std::string ds4_set_desc;
        if (opt_ds4_enabled) {
            ds4_set_desc = (g_ds4.connected ? ("[OK] Подключен: " + g_ds4.deviceName) : "Ожидание Bluetooth...") + std::string(" | Раскладка Symbols (B)");
        } else {
            ds4_set_desc = "Выключен";
        }
        c[n++] = { "Геймпад DualShock 4 (BT)", ds4_set_desc.c_str(), &opt_ds4_enabled, s_sets_ds4, 3, NULL, fa::gamepad };
        c[n++] = { "Режим в Приколюхах", (opt_fun_mode == 1 ? "Тумблеры (Авто-спам)" : "Кнопки (Одиночный)"), NULL, s_sets_fun_mode, 1, NULL, fa::sliders_h };
        {
            static char s_belaz_y_desc_m[32];
            float by_m = (fabsf(opt_belaz_catapult_y) < 0.05f) ? 0.0f : opt_belaz_catapult_y;
            snprintf(s_belaz_y_desc_m, sizeof(s_belaz_y_desc_m), "%.1f Y", by_m);
            c[n++] = { "Высота катапульты Белазом", s_belaz_y_desc_m, NULL, s_sets_belaz_y, 1, NULL, fa::arrow_up };
        }
        c[n++] = { "Скрыть созданные авто (Локально)", (opt_hide_spawned_cars_locally ? "ВКЛ (Скрыты у себя, видны другим)" : "ВЫКЛ (Видны всем)"), &opt_hide_spawned_cars_locally, NULL, 0, NULL, fa::eye_slash };
        appendProfileSubscriptionCells(c, n, is_pro);
    } else if (tab == 10) {

        static std::string s_sess_mode;
        static std::string myPfid;
        myPfid = opt_has_custom_login_token ?
            (!opt_custom_login_playfab_id.empty() ? opt_custom_login_playfab_id : getLocalPlayerPlayFabId()) :
            getLocalPlayerPlayFabId();
        if (myPfid.empty()) myPfid = "Не определён";

        if (opt_has_custom_login_token) {
            s_sess_mode = (g_active_token_slot >= 0 ? ("Слот " + std::to_string(g_active_token_slot + 1) + " («" + g_token_slots[g_active_token_slot].name + "»)") : "Кастомный токен");
        } else {
            s_sess_mode = "Родной профиль телефона";
        }

        c[n++] = { "Режим сессии", s_sess_mode.c_str(), NULL, NULL, 0, NULL, fa::user };
        c[n++] = { "ID Игрока", myPfid.c_str(), NULL, NULL, 0, NULL, fa::shield };
        c[n++] = { "Связь с сервером", (g_playFabAuthCtx != 0 ? "Подключено (В сети)" : "Ожидание подключения..."), NULL, NULL, 0, NULL, fa::user };

        if (opt_has_custom_login_token) {
            c[n++] = { "Вернуться на свой аккаунт", "Сбросить токен и вернуть профиль телефона", NULL, NULL, 0, actRestoreNormalAccount, fa::refresh };
        }
        c[n++] = { "Менеджер токенов (Окно)", "Открыть визуальное окно управления", NULL, NULL, 0, actOpenTokenManager, fa::key };
        c[n++] = { "Быстрый вход из буфера", "Вставить токен из буфера и войти", NULL, NULL, 0, actQuickPasteLogin, fa::copy };

        static std::string s_s1_desc, s_s2_desc, s_s3_desc;
        s_s1_desc = g_token_slots[0].token.empty() ? "Пусто | Нажми для записи текущего" : (g_active_token_slot == 0 ? "[АКТИВЕН] " + g_token_slots[0].name : g_token_slots[0].name + " | Нажми для входа");
        s_s2_desc = g_token_slots[1].token.empty() ? "Пусто | Нажми для записи текущего" : (g_active_token_slot == 1 ? "[АКТИВЕН] " + g_token_slots[1].name : g_token_slots[1].name + " | Нажми для входа");
        s_s3_desc = g_token_slots[2].token.empty() ? "Пусто | Нажми для записи текущего" : (g_active_token_slot == 2 ? "[АКТИВЕН] " + g_token_slots[2].name : g_token_slots[2].name + " | Нажми для входа");

        c[n++] = { "Слот 1: Аккаунт", s_s1_desc.c_str(), NULL, NULL, 0, actSlot1Toggle, fa::user };
        if (!g_token_slots[0].token.empty()) {
            c[n++] = { "Очистить Слот 1", "Удалить сохранённый токен", NULL, NULL, 0, actClearSlot1, fa::trash };
        }

        c[n++] = { "Слот 2: Аккаунт", s_s2_desc.c_str(), NULL, NULL, 0, actSlot2Toggle, fa::user };
        if (!g_token_slots[1].token.empty()) {
            c[n++] = { "Очистить Слот 2", "Удалить сохранённый токен", NULL, NULL, 0, actClearSlot2, fa::trash };
        }

        c[n++] = { "Слот 3: Аккаунт", s_s3_desc.c_str(), NULL, NULL, 0, actSlot3Toggle, fa::user };
        if (!g_token_slots[2].token.empty()) {
            c[n++] = { "Очистить Слот 3", "Удалить сохранённый токен", NULL, NULL, 0, actClearSlot3, fa::trash };
        }

        c[n++] = { "Показать токен", (showTokens ? "Токен открыт" : "Показать токен аккаунта"), &showTokens, NULL, 0, NULL, fa::key };
        if (showTokens && g_playFabAuthCtx != 0) {
            uintptr_t pTicket = 0;
            KittyMemory::memRead(&pTicket, reinterpret_cast<void*>(g_playFabAuthCtx + 0x18), sizeof(uintptr_t));
            std::string ticket = readMonoString_menu(pTicket);
            ticket_str_buf = ticket.empty() ? "Токен не найден" : ticket;
            c[n++] = { "Токен аккаунта", ticket_str_buf.c_str(), NULL, NULL, 0, NULL, fa::shield };
            c[n++] = { "Скопировать токен", "Нажми для копирования", NULL, NULL, 0, copyAccountToken, fa::copy };
        }
    } else if (tab == 11) {

        appendModCarCells(c, n);
    } else if (tab == 12) {

        appendRoomTabCells(c, n);
    }
    return n;
}

static int build_cells(cell* c) {
    fill_sets();
    if (opt_menu_layout == 1) return build_cells_modern(c);
    int n = 0;
    bool is_pro = auth_guard::isProAuthorized();

    static bool s_pro_defaults_set_classic = false;
    if (is_pro && !s_pro_defaults_set_classic) {
        s_pro_defaults_set_classic = true;
        opt_anti_ban = true;
        opt_anti_kick = true;
        if (!opt_spoof_playfab_id) {
            opt_spoofed_playfab_id = generateRandomPlayFabId();
            opt_spoof_playfab_id = true;
            saveConfig();
        }
    }

    if (tab == 0) {
        if (!is_pro) {
            return build_free_subtab_cells(c, sub);
        }

        if (g_playFabAuthCtx == 0) g_playFabAuthCtx = getPlayFabAuthCtx();
        c[n++] = { "Статус входа", (g_playFabAuthCtx != 0 ? "Связь с сервером: [OK]" : "Ожидание подключения..."), NULL, NULL, 0, NULL, fa::user };
        static std::string pf_id_desc;
        if (opt_spoof_playfab_id && !opt_spoofed_playfab_id.empty()) {
            pf_id_desc = "Спуфер активен: " + opt_spoofed_playfab_id;
        } else {
            pf_id_desc = "Спуфер выключен (Реальный ID)";
        }
        c[n++] = { "Спуфер ID Игрока", pf_id_desc.c_str(), &opt_spoof_playfab_id, s_sets_spoof_id, 4, NULL, fa::shield };
        c[n++] = { "Анти-бан (Защита)", (opt_anti_ban ? "Блокировка репортов и банов активна" : "Защита выключена"), &opt_anti_ban, NULL, 0, NULL, fa::shield };
        c[n++] = { "Анти-кик (Защита)", (opt_anti_kick ? "Защита от кика активна" : "Защита выключена"), &opt_anti_kick, NULL, 0, NULL, fa::shield };
        c[n++] = { "Анти-монетомет", (opt_coin_anti_tp ? (opt_coin_repel_others ? "Защита активна • Отталкивание чужих авто ВКЛ" : "Защитный куб вокруг монеты активен") : "Защита от принудительного ТП к монете"), &opt_coin_anti_tp, s_sets_anti_coin, 1, NULL, fa::shield };
        c[n++] = { "Всегда верный пароль румы", (opt_bypass_room_password ? "Любой пароль подходит для входа в комнату" : "Обычная проверка пароля"), &opt_bypass_room_password, NULL, 0, NULL, fa::key };

        c[n++] = { "Показать токен", (showTokens ? "Токен открыт" : "Показать токен аккаунта"), &showTokens, NULL, 0, NULL, fa::key };
        if (showTokens && g_playFabAuthCtx != 0) {
            uintptr_t pTicket = 0;
            KittyMemory::memRead(&pTicket, reinterpret_cast<void*>(g_playFabAuthCtx + 0x18), sizeof(uintptr_t));
            std::string ticket = readMonoString_menu(pTicket);
            ticket_str_buf = ticket.empty() ? "Токен не найден" : ticket;
            c[n++] = { "Токен аккаунта", ticket_str_buf.c_str(), NULL, NULL, 0, NULL, fa::shield };
            c[n++] = { "Скопировать токен", "Нажми для копирования", NULL, NULL, 0, copyAccountToken, fa::copy };
        }

        static std::string s_acc_link_desc;
        if (opt_has_custom_login_token) {
            s_acc_link_desc = "Токен активен | Нажми для управления сессиями";
        } else {
            s_acc_link_desc = "Родной профиль | Нажми для перехода к слотам";
        }
        c[n++] = { "Вкладка «Сессия»", s_acc_link_desc.c_str(), NULL, NULL, 0, actGoToSessionTab, fa::key };
        if (opt_has_custom_login_token) {
            c[n++] = { "Вернуться на свой аккаунт", "Сбросить чужой токен и вернуть профиль телефона", NULL, NULL, 0, actRestoreNormalAccount, fa::refresh };
        }
    } else if (tab == 1) {
        char buf[128];
        snprintf(buf, sizeof(buf), "X: %.1f | Y: %.1f | Z: %.1f", carpos.x, carpos.y, carpos.z);
        pos_str_buf = buf;
        c[n++] = { "3D Маркеры точек", (opt_tp_markers ? "Подсветка слотов в мире" : "Маркеры скрыты"), &opt_tp_markers, NULL, 0, NULL, fa::map_marker };
        c[n++] = { "Координаты", pos_str_buf.c_str(), NULL, NULL, 0, NULL, fa::location };
        c[n++] = { "Сохранить слот 1", "Записать точку 1", NULL, NULL, 0, saveSlot1, fa::save };
        c[n++] = { "ТП в слот 1", (hasSavedPos[0] ? "Телепорт в слот 1" : "Точка 1 не сохранена"), NULL, NULL, 0, tpSlot1, fa::road };
        c[n++] = { "Сохранить слот 2", "Записать точку 2", NULL, NULL, 0, saveSlot2, fa::save };
        c[n++] = { "ТП в слот 2", (hasSavedPos[1] ? "Телепорт в слот 2" : "Точка 2 не сохранена"), NULL, NULL, 0, tpSlot2, fa::road };
        c[n++] = { "Сохранить слот 3", "Записать точку 3", NULL, NULL, 0, saveSlot3, fa::save };
        c[n++] = { "ТП в слот 3", (hasSavedPos[2] ? "Телепорт в слот 3" : "Точка 3 не сохранена"), NULL, NULL, 0, tpSlot3, fa::road };
        c[n++] = { "Сохранить слот 4", "Записать точку 4", NULL, NULL, 0, saveSlot4, fa::save };
        c[n++] = { "ТП в слот 4", (hasSavedPos[3] ? "Телепорт в слот 4" : "Точка 4 не сохранена"), NULL, NULL, 0, tpSlot4, fa::road };
    } else if (tab == 2) {

        {
            static std::string current_skin_desc_buf;
            std::string curInfo = getCurrentSkinInfo();
            if (g_skin_current_car_id < 0 && curInfo == "Не в игре") {
                current_skin_desc_buf = "Войдите в гараж";
            } else {
                current_skin_desc_buf = curInfo + " | " + std::string(g_skin_names_ptrs[(selected_skin_idx >= 0 && selected_skin_idx < g_skin_names_count) ? selected_skin_idx : 0]);
            }
            c[n++] = { "Скинченджер (В игре)", current_skin_desc_buf.c_str(), NULL, s_sets_skin_list, 2, actApplySelectedSkin, fa::palette };
        }

        if (is_pro) {
            c[n++] = { "Разблокировать все авто", (opt_unlock_all_cars ? "Все 37 авто открыты для выбора и прокачки!" : "Обычный гараж"), &opt_unlock_all_cars, s_sets_unlock_pump, 1, NULL, fa::unlock };
            c[n++] = { "Бесплатные скины (Рынок)", (opt_free_market_skins ? "Любой скин с рынка берётся бесплатно" : "Обычная покупка скинов"), &opt_free_market_skins, NULL, 0, NULL, fa::palette };
        } else {
            c[n++] = { "Разблокировать все авто 🔒", OBF_STR("Купи ключ у @matveu_zov для разблокировки"), NULL, NULL, 0, actBuyKeyTg, fa::lock };
        }

        static std::string ds4_car_desc;
        if (opt_ds4_enabled) {
            ds4_car_desc = (g_ds4.connected ? ("[OK] " + g_ds4.deviceName + " | ") : "Ожидание BT | ") + std::string("R2-Газ L2-Торм Буст+10 Ручник");
        } else {
            ds4_car_desc = "Управление с геймпада выключено";
        }
        c[n++] = { "Геймпад DualShock 4 (BT)", ds4_car_desc.c_str(), &opt_ds4_enabled, s_sets_ds4, 3, NULL, fa::gamepad };
        c[n++] = { "Клоны машин", (autoCloneEnabled ? (clone_mode == 1 ? "Спам машинами" : "Одиночная машина") : "Спавн клонов выключен"), &autoCloneEnabled, s_sets_clone, 3, NULL, fa::car };
        c[n++] = { "Удалить все объекты", getDestroyAllSpawnedDesc(), NULL, NULL, 0, actDestroyAllSpawned, fa::trash };
        c[n++] = { "Размер машины", (opt_car_scale ? "Масштаб изменен" : "Обычный размер"), &opt_car_scale, s_sets_car_scale, 1, NULL, fa::expand };
        c[n++] = { "Стенс / Развал и Вылет", (opt_stance_enabled ? "Стенс активен (Синхронизация в сети)" : "Заводская геометрия подвески"), &opt_stance_enabled, s_sets_stance, 5, NULL, fa::car };
        c[n++] = { "Угол обзора (FOV)", (opt_custom_fov ? "FOV изменен" : "Обычная камера"), &opt_custom_fov, s_sets_fov, 1, NULL, fa::camera };
        c[n++] = { "Вид от 1-го лица (Салон)", (opt_fpv_view ? "ВКЛ: Камера в салоне за рулём" : "Вид снаружи (из глаз водителя)"), &opt_fpv_view, s_sets_fpv, 5, NULL, fa::camera };

        if (is_pro) {
            c[n++] = { "Трение колес", (opt_wheel_friction ? "Сцепление изменено" : "Обычное сцепление"), &opt_wheel_friction, s_sets_wheel_friction, 2, NULL, fa::car };
        } else {
            c[n++] = { "Трение колес 🔒", OBF_STR("Купи ключ у @matveu_zov для разблокировки"), NULL, NULL, 0, actBuyKeyTg, fa::lock };
        }

        if (is_pro) {
            c[n++] = { "Заварка дифференциала", (opt_diff_lock ? "Заварен (100%)" : "Обычный дифференциал"), &opt_diff_lock, NULL, 0, NULL, fa::lock };
        } else {
            c[n++] = { "Заварка дифференциала 🔒", OBF_STR("Купи ключ у @matveu_zov для разблокировки"), NULL, NULL, 0, actBuyKeyTg, fa::lock };
        }

        c[n++] = { "Ракета 500 км/ч", (opt_rocket_speed_300 ? "500 км/ч + Вечный газ в пол" : "Обычная скорость"), &opt_rocket_speed_300, NULL, 0, NULL, fa::bolt };
        c[n++] = { "Бесконечное турбо", (opt_infinite_turbo ? "ВКЛ: Турбо активно в лобби и в заезде" : "Обычное турбо"), &opt_infinite_turbo, NULL, 0, NULL, fa::bolt };
        c[n++] = { "Телекинез игроков", (opt_telekinesis ? "ВКЛ: 2x тап по авто -> хватай саму машину, 2 вниз=удар, крути=переворот" : "Хватай и швыряй машины игроков пальцем как в Kick the Buddy"), &opt_telekinesis, s_sets_telekinesis, 5, NULL, fa::magic };
        if (isProPlusAuthorized()) {
            c[n++] = { "Таран игроков (500 км/ч)", (opt_phantom_ram_active ? (opt_phantom_ram_spectate ? "Таран сзади! (PiP-камера)" : "Таран сзади активен!") : (opt_phantom_ram_card_enabled ? "Цель выбрана | Нажми запустить" : "Спавн авто сзади на 500 км/ч без Белазов")), &opt_phantom_ram_card_enabled, s_sets_phantom_ram, 5, NULL, fa::car };
        } else {
            c[n++] = { OBF_STR("Таран игроков (500 км/ч) 🔒"), OBF_STR("Нужен PRO+ • Авто-таран сзади + камера жертвы | @matveu_zov"), NULL, NULL, 0, actBuyProPlusTg, fa::lock };
        }
        c[n++] = { "Атака Белазов", (opt_ram_active ? (opt_ram_spectate ? "Атака Белазов! (Камера жертвы)" : "Идет атака Белазов!") : (opt_ram_card_enabled ? "Цель выбрана | Нажми старт" : "Нажми, чтобы развернуть")), &opt_ram_card_enabled, s_sets_ram, 3, NULL, fa::forward };
        c[n++] = { "Механическая КПП (5-ступ + N)", (opt_manual_gearbox ? (opt_manual_clutch_mode == 0 ? "ВКЛ: 5-ступ + N + R (Со сцеплением)" : "ВКЛ: 5-ступ + N + R (Полуавтомат)") : "Ручная коробка + педаль сцепления под UI игры"), &opt_manual_gearbox, s_sets_manual_gb, 12, NULL, fa::tachometer };
    c[n++] = { "Свап привода", getDriveSwapDesc(), &opt_drive_swap, s_sets_drive_swap, 1, NULL, fa::cogs };
        c[n++] = { "Быстрые передачи", (opt_instant_shift ? "Переключение 0.01с" : "Обычное переключение"), &opt_instant_shift, NULL, 0, NULL, fa::tachometer };
        {
            cell& pickCarCls = c[n++];
            pickCarCls = { "Выбрать авто", (opt_custom_prefab_override ? all_cars_names_static[custom_prefab_idx < 38 ? custom_prefab_idx : 0] : "Обычный спавн (нажми на фото для выбора)"), &opt_custom_prefab_override, s_sets_custom_prefab, 1, NULL, fa::car };
            pickCarCls.prefab_photo_st = &s_sets_custom_prefab[0];
        }
        c[n++] = { "Сохранить префаб авто", (g_hasSavedCar ? "Префаб сохранен в память" : "Записать авто со всеми винилами"), NULL, NULL, 0, actSaveCarPrefab, fa::save };
        c[n++] = { "Заспавнить авто (+5м)", "Спавнит точную копию в 5м перед капотом", NULL, NULL, 0, actSpawnCarPrefabAhead, fa::car };
        c[n++] = { "Машина-Призрак (Невидимка)", (opt_ghost_car ? "Полный стелс: кузов, колеса, тень и ник скрыты" : "Обычная видимость авто"), &opt_ghost_car, NULL, 0, NULL, fa::ghost };
        c[n++] = { "Полёт бога", (opt_god_flight ? "ВКЛ: Джойстик + Высота (UI управления скрыт)" : "Свободный полёт на авто (джойстик, высота, скорость)"), &opt_god_flight, s_sets_god_flight, 3, NULL, fa::bolt };
        c[n++] = { "Гравитационный Паук", (opt_spider_magnet ? (opt_spider_auto_climb ? "ВКЛ: Авто-заезд на стены + камера" : "ВКЛ: Прижим к стенам и потолку") : "ВЫКЛ (Езда по стенам и потолку - раскрой настройки)"), &opt_spider_magnet, s_sets_spider, 4, NULL, fa::magnet };

        if (is_pro) {
            c[n++] = { "Speedhack", (opt_speedhack ? "Ускорение времени активно" : "Обычная скорость"), &opt_speedhack, s_sets_speedhack, 1, NULL, fa::tachometer };
        } else {
            c[n++] = { "Speedhack 🔒", OBF_STR("Купи ключ у @matveu_zov для разблокировки"), NULL, NULL, 0, actBuyKeyTg, fa::lock };
        }

        c[n++] = { "Подбросить машину", "Подбросить вверх", NULL, s_sets_fling, 1, actFling, fa::arrow_up };

        c[n++] = { "Проход сквозь стены", (opt_noclip_ignore_layers ? "Игнорирование коллизий слоев (Сквозь дома и заборы)" : "Обычные коллизии"), &opt_noclip_ignore_layers, NULL, 0, NULL, fa::ghost };
        c[n++] = { "Рывок сквозь стену", "Телепортирует на 10 метров вперед по направлению", NULL, NULL, 0, actNoclipStepCall, fa::forward };
    } else if (tab == 3) {

        static std::string s_drift_mult_desc;
        s_drift_mult_desc = opt_drift_multiplier ? ("Умножение очков: " + std::string(drift_mult_names[opt_drift_mult_idx < 6 ? opt_drift_mult_idx : 1])) : "Выключено (Сток начисление)";

        static std::string s_drift_combo_desc;
        s_drift_combo_desc = opt_drift_never_drop_combo ? ("Комбо x" + std::to_string(opt_drift_combo_val) + " зафиксировано, очки и время не сгорают") : "Выключено (Сток таймер)";

        static std::string s_drift_angle_desc;
        s_drift_angle_desc = opt_drift_angle_assist ? ("Удержание заноса: " + std::to_string((int)opt_drift_assist_angle) + "° (Anti-Spin)") : "Выключено";

        static std::string s_drift_phys_desc;
        s_drift_phys_desc = opt_drift_physics ? ("100% зацеп передка + " + std::string(drift_slip_names[opt_drift_slip_idx < 3 ? opt_drift_slip_idx : 1])) : "Стандартное сцепление шин";

        c[n++] = { "Множитель очков дрифта", s_drift_mult_desc.c_str(), &opt_drift_multiplier, s_sets_drift_mult, 1, NULL, fa::bolt };
        c[n++] = { "Защита комбо (Never Drop)", s_drift_combo_desc.c_str(), &opt_drift_never_drop_combo, s_sets_drift_combo, 1, NULL, fa::shield };
        c[n++] = { "Ассистент угла (Anti-Spin)", s_drift_angle_desc.c_str(), &opt_drift_angle_assist, s_sets_drift_angle, 1, NULL, fa::compass };
        c[n++] = { "Дрифт-физика для всех авто", s_drift_phys_desc.c_str(), &opt_drift_physics, s_sets_drift_slip, 2, NULL, fa::road };
    } else if (tab == 4) {
        appendEspVisualCells(c, n);
        static std::string view_dist_buf;
        view_dist_buf = std::to_string((int)opt_view_distance) + "м (Дальность)";
        c[n++] = { "Чамсы (Chams)", (chamsint > 0 ? Chams[chamsint] : "Подсветка игроков"), NULL, s_sets_chams, 5, NULL, fa::eye };
        c[n++] = { "RGB-неон на ходу", (opt_neon_custom ? (opt_neon_rainbow ? "Радуга (RGB) + синхронизация" : "Свой цвет + синхронизация") : "Обычный неон"), &opt_neon_custom, s_sets_neon, 3, NULL, fa::bolt };
        c[n++] = { "Черное небо", (opt_black_sky ? "Космический темный фон" : "Стандартное небо"), &opt_black_sky, NULL, 0, NULL, fa::eye };
        c[n++] = { "Вид от 1-го лица (Салон)", (opt_fpv_view ? "ВКЛ: Камера в салоне за рулём" : "Вид снаружи (из глаз водителя)"), &opt_fpv_view, s_sets_fpv, 5, NULL, fa::camera };
        c[n++] = { "Дистанция видимости", (opt_custom_view_distance ? view_dist_buf.c_str() : "Стандартная дальность"), &opt_custom_view_distance, s_sets_view_distance, 1, NULL, fa::camera };
        c[n++] = { "Неоновый шлейф (Трейл)", (opt_motion_trail ? trail_color_names[opt_trail_color_mode >= 0 && opt_trail_color_mode < 6 ? opt_trail_color_mode : 0] : "Выключен"), &opt_motion_trail, s_sets_trail, 2, NULL, fa::car };
        c[n++] = { "Фиолетовая Аура (Infinity)", (opt_purple_aura ? "Огненная 3D аура + свет вокруг авто" : "Выключена"), &opt_purple_aura, s_sets_aura, 1, NULL, fa::bolt };
        c[n++] = { "Премиум Шейдер кузова", (opt_gold_led_body ? body_shader_style_names[(opt_body_shader_style >= 0 && opt_body_shader_style < 6) ? opt_body_shader_style : 0] : "Хром, Хамелеон, Кованый Карбон, Соты (PBR днём и ночью)"), &opt_gold_led_body, s_sets_gold_led, 5, NULL, fa::magic };
        c[n++] = { "Трон Пол (Только пол)", (opt_tron_floor_vfx ? "ВКЛ: Неоновая сетка + волна строго на полу" : "Обычный пол карты"), &opt_tron_floor_vfx, s_sets_tron_floor, 1, NULL, fa::road };
        c[n++] = { "Снегопад 3D (FrozenLake)", (opt_snow_fall ? "3D снег на всех картах и в меню" : "Снегопад выключен"), &opt_snow_fall, s_sets_snow_fall, 3, NULL, fa::magic };
        c[n++] = { "Снежный Колизей (Зима)", (opt_snow_colosseum ? (opt_snow_ice_drift ? "Зима + Гололёд (Дрифт)" : "Заснеженная арена") : "Обычная арена"), &opt_snow_colosseum, s_sets_snow_colosseum, 2, NULL, fa::magic };
        c[n++] = { "Зимний гараж (Новогодний)", formatEpakSubtext(EPAK_WINTER_GARAGE, opt_garage_trees, "ВКЛ: Мороз -5°C, задутый снег, ёлка, гирлянды, свет", "Морозное -5°C обновление гаража: иней, снег от калитки, ёлка, гирлянды, снег"), &opt_garage_trees, s_sets_garage_trees, 3, NULL, fa::magic };
    } else if (tab == 5) {
        if (!is_pro) {
            c[n++] = { "[PRO] Вкладка «Объекты» закрыта", OBF_STR("Купи ключ в тг @matveu_zov для разблокировки"), NULL, NULL, 0, actBuyKeyTg, fa::lock };
            c[n++] = { OBF_STR("Купить PRO ключ"), OBF_STR("149 руб (7д) • 250 руб (мес) • 450 руб (навсегда) | @matveu_zov"), NULL, NULL, 0, actBuyKeyTg, fa::key };
            c[n++] = { OBF_STR("Ввести имеющийся ключ"), OBF_STR("Активировать PRO подписку"), NULL, NULL, 0, actOpenKeyInput, fa::shield };
        } else {
            static std::string b_info, z_info, p_info, coin_info, ramp_info;
            b_info = "Создано: " + std::to_string(g_spawned_blocks_count.load()) + " шт.";
            z_info = "Создано: " + std::to_string(g_spawned_belaz_count.load()) + " шт.";
            p_info = "Создано: " + std::to_string(g_spawned_props_count.load()) + " шт.";
            coin_info = "Создано: " + std::to_string(g_spawned_coins_count.load()) + " шт.";
            ramp_info = "Создано: " + std::to_string(g_spawned_ramps_count.load()) + " шт.";

            static std::string s_prop_desc_c, s_belaz_desc_c, s_block_desc_c, s_ramp_desc_c;
            s_belaz_desc_c = "Сетевой самосвал | " + z_info;
            s_block_desc_c = "Бетонный блок 3.5м сзади | " + b_info;
            s_ramp_desc_c  = "Вогнутая рампа с физикой 5м перед авто | " + ramp_info;
            static std::string s_obj_del_desc_c;
            int delCc = g_obj_deleter_deleted_count.load(std::memory_order_relaxed);
            s_obj_del_desc_c = opt_obj_deleter
                ? ("ВКЛ: нажми 2 раза по любому объекту | Удалено: " + std::to_string(delCc))
                : "2 тапа по любому объекту (даже без коллизии) -> удаление с Undo";
            c[n++] = { "Удаление объектов карты (2 тапа)", s_obj_del_desc_c.c_str(), &opt_obj_deleter, s_sets_obj_deleter, 4, NULL, fa::trash };

            if (opt_fun_mode == 0) {
                s_prop_desc_c = std::string(interactive_props_names[opt_selected_prop_idx >= 0 && opt_selected_prop_idx < 9 ? opt_selected_prop_idx : 0]) + " | " + p_info;
                c[n++] = { "Сброс выбранного объекта", s_prop_desc_c.c_str(), NULL, s_sets_interactive_props, 1, actSpawnSelectedProp, fa::cube };
            } else {
                s_prop_desc_c = opt_auto_spawn_prop
                    ? ("Спам активен (" + std::string(interactive_props_names[opt_selected_prop_idx >= 0 && opt_selected_prop_idx < 9 ? opt_selected_prop_idx : 0]) + ") | " + p_info)
                    : ("Тумблер выключен | " + p_info);
                c[n++] = { "Авто-спам объектов (Выбор)", s_prop_desc_c.c_str(), &opt_auto_spawn_prop, s_sets_interactive_props, 2, actSpawnSelectedProp, fa::cube };
            }

            c[n++] = { "Спавн префаба из каталога", all_cars_names_static[custom_prefab_idx < 38 ? custom_prefab_idx : 0], NULL, s_sets_custom_prefab, 1, actSpawnCatalogPrefab, fa::sync };
            c[n++] = { "Управление монетой (Freeplay)", coin_info.c_str(), NULL, s_sets_coin, 3, nullptr, fa::crown };
            c[n++] = { "Трамплин Skill Test (+5м)", s_ramp_desc_c.c_str(), NULL, NULL, 0, actSpawnSkillRamp, fa::arrow_up };
            c[n++] = { "Спавн БелАЗа (Гигант)", s_belaz_desc_c.c_str(), NULL, NULL, 0, actSpawnBelaz, fa::tachometer };
            c[n++] = { "Спавн Фургона", "Пасхальный фургон со Свалки", NULL, NULL, 0, actSpawnBBRV, fa::car };
            c[n++] = { "Спавн Блока (Баррикада)", s_block_desc_c.c_str(), NULL, NULL, 0, actSpawnBlockPrefab, fa::cube };
            c[n++] = { "Спавн Фигуры (Писюн)", "3 блока в ряд + 3 блока вверх перед машиной", NULL, NULL, 0, actSpawnBlockDick, fa::cube };
            c[n++] = { "Спавн Ящика (CarBox)", "Деревянный ящик позади", NULL, NULL, 0, actSpawnCarBox, fa::cube };
            c[n++] = { "Грузовой прицеп (Trailer)", "Длинный сетевой прицеп фуры", NULL, NULL, 0, actSpawnTrailer, fa::car };

            c[n++] = { "Удалить все объекты", getDestroyAllSpawnedDesc(), NULL, NULL, 0, actDestroyAllSpawned, fa::trash };
            c[n++] = { "Сбросить счётчики", "Обнулить статистику заспавненных объектов", NULL, NULL, 0, actResetSpawnCounters, fa::refresh };
        }
    } else if (tab == 6) {
        if (btn_paste_rub) {
            btn_paste_rub = false;
            if (auth_guard::isProAuthorized()) {
                openAndroidKeyboard(KB_TARGET_FAKE_RUB, opt_fake_rub, "Рубли (RU)", 4);
            }
        }
        if (btn_paste_gm) {
            btn_paste_gm = false;
            if (auth_guard::isProAuthorized()) {
                openAndroidKeyboard(KB_TARGET_FAKE_GM, opt_fake_gm, "Поршни (GM)", 4);
            }
        }
        if (btn_paste_fr) {
            btn_paste_fr = false;
            if (auth_guard::isProAuthorized()) {
                openAndroidKeyboard(KB_TARGET_FAKE_FR, opt_fake_fr, "Очки (FR)", 4);
            }
        }
        static std::string fake_money_desc;
        if (auth_guard::isProAuthorized()) {
            fake_money_desc = opt_fake_money ? ("RU: " + opt_fake_rub + " | GM: " + opt_fake_gm + " | FR: " + opt_fake_fr) : "Обычный баланс";
            c[n++] = { "Fake Money (PRO: Свои цифры)", fake_money_desc.c_str(), &opt_fake_money, s_sets_fake_money, 3, NULL, fa::magic };
        } else {
            fake_money_desc = opt_fake_money ? "RU: 999.999.999 | GM: 999.999.999 | FR: 500 (PRO: свои цифры)" : "Обычный баланс (PRO: свои цифры)";
            c[n++] = { "Fake Money (Бесплатно)", fake_money_desc.c_str(), &opt_fake_money, NULL, 0, NULL, fa::magic };
        }

        if (btn_paste_clan_tag) {
            btn_paste_clan_tag = false;
            openAndroidKeyboard(KB_TARGET_CLAN_TAG, opt_fake_clan_tag, "Тег клана (без скобок)", 0);
        }
        if (btn_fetch_real_clan) {
            btn_fetch_real_clan = false;
            g_trigger_fetch_clan_info.store(true);
        }
        if (btn_open_fake_clan) {
            btn_open_fake_clan = false;
            g_trigger_open_fake_clan.store(true);
        }
        if (btn_close_clan_menu) {
            btn_close_clan_menu = false;
            actCloseFakeClan();
        }
        static bool s_last_opt_fake_clan = false;
        if (s_last_opt_fake_clan && !opt_fake_clan) {
            actCloseFakeClan();
        }
        s_last_opt_fake_clan = opt_fake_clan;

        static std::string fake_clan_desc;
        std::string colorCode = getClanColorTag((int)opt_fake_clan_level);
        fake_clan_desc = opt_fake_clan ? (colorCode + "[" + opt_fake_clan_tag + "][-] " + opt_fake_clan_title + " | Ур: " + std::to_string((int)opt_fake_clan_level) + (opt_fake_clan_admin ? " | [Лидер]" : " | Участник")) : "Обычный режим";
        c[n++] = { "FAKE КЛАН", fake_clan_desc.c_str(), &opt_fake_clan, s_sets_fake_clan, 7, actOpenFakeClan, fa::shield };
        c[n++] = { "Фарм наград 1v1 (Фейк 6 мест)", (opt_fake_max_players_6 ? "ВКЛ: CloudScript начислит фулл награду как за 6 чел" : "ВЫКЛ: Обычное количество мест в комнате"), &opt_fake_max_players_6, NULL, 0, NULL, fa::magic };
        if (!is_pro) {
            c[n++] = { "[PRO] Остальные «Приколюхи» закрыты", OBF_STR("Купи ключ в тг @matveu_zov для разблокировки"), NULL, NULL, 0, actBuyKeyTg, fa::lock };
            c[n++] = { OBF_STR("Купить PRO ключ"), OBF_STR("149 руб (7д) • 250 руб (мес) • 450 руб (навсегда) | @matveu_zov"), NULL, NULL, 0, actBuyKeyTg, fa::key };
            c[n++] = { OBF_STR("Ввести имеющийся ключ"), OBF_STR("Активировать PRO подписку"), NULL, NULL, 0, actOpenKeyInput, fa::shield };
        } else {
            static std::string c_info;
            c_info = "Создано: " + std::to_string(g_spawned_cars_count.load()) + " шт.";

            c[n++] = { "Украсть Корону", "Телепорт к коронованному", NULL, NULL, 0, actCrown, fa::crown };
            c[n++] = { "Вечная Корона", (opt_eternal_crown ? "Корона навечно зафиксирована за вами" : "Авто-удержание короны"), &opt_eternal_crown, NULL, 0, NULL, fa::crown };
            int finish_cd = getFinishMatchCooldownSec();
            static std::string finish_crown_desc_cls;
            static std::string finish_bomb_desc_cls;
            finish_crown_desc_cls = (finish_cd > 0) ? ("Кулдаун: доступно через " + formatCooldownMMSS(finish_cd)) : "Досрочно завершить матч Корона";
            finish_bomb_desc_cls  = (finish_cd > 0) ? ("Кулдаун: доступно через " + formatCooldownMMSS(finish_cd)) : "Досрочно завершить матч Бомба";
            c[n++] = { "Финиш матча (Корона)", finish_crown_desc_cls.c_str(), NULL, NULL, 0, actFinishCrownMatch, fa::crown, false, finish_cd };
            c[n++] = { "Анти-Бомба", (opt_anti_bomb ? "Иммунитет к бомбе и мгновенный сброс" : "Защита от передачи бомбы"), &opt_anti_bomb, NULL, 0, NULL, fa::shield };
            c[n++] = { "Финиш матча (Бомба)", finish_bomb_desc_cls.c_str(), NULL, NULL, 0, actFinishBombMatch, fa::bomb, false, finish_cd };
            static std::string nick_status_desc_cls;
            nick_status_desc_cls = opt_spoof_nickname ? ("ВКЛ: " + getFormattedNickname(opt_custom_nickname)) : ("ВЫКЛ: " + getFormattedNickname(opt_custom_nickname));
            c[n++] = { "Сменить Ник (Photon)", nick_status_desc_cls.c_str(), &opt_spoof_nickname, s_sets_nick, 8, NULL, fa::user };
            static std::string nick_cur_desc_cls;
            nick_cur_desc_cls = "Текущий: " + opt_custom_nickname;
            c[n++] = { "Написать свой ник", nick_cur_desc_cls.c_str(), NULL, NULL, 0, actTypeCustomNick, fa::keyboard };
            c[n++] = { "Сбросить ник на дефолт", "ТГ ElementMOD", NULL, NULL, 0, actResetDefaultNick, fa::refresh };

            static std::string s_clone_desc_c;
            if (opt_fun_mode == 0) {
                s_clone_desc_c = "Спавн 1 авто позади (5.5м) | " + c_info;
                c[n++] = { "Спавн своей машины (Клон)", s_clone_desc_c.c_str(), NULL, NULL, 0, actSpawnMyCar, fa::car };
            } else {
                s_clone_desc_c = opt_auto_spawn_car
                    ? ("Спам активен (" + std::to_string((int)opt_car_spawn_rate_ms) + "мс) | " + c_info)
                    : ("Тумблер выключен | " + c_info);
                c[n++] = { "Авто-спам клонов авто", s_clone_desc_c.c_str(), &opt_auto_spawn_car, s_sets_car_spawn, 1, actSpawnMyCar, fa::car };
            }

            c[n++] = { "Подбросить машину (Fling)", "Подбросить вверх", NULL, s_sets_fling, 1, actFling, fa::arrow_up };
        if (isProPlusAuthorized() || auth_guard::isProAuthorized()) {
            c[n++] = { "Скример (FNAF Pig Demon)", getScreamerCardSubtext(), NULL, NULL, 0, actTriggerScreamer, fa::ghost };
        } else {
            c[n++] = { "Скример (FNAF Pig Demon) 🔒", OBF_STR("Только для PRO / PRO+ • Купить у @matveu_zov"), NULL, NULL, 0, actBuyKeyTg, fa::lock };
        }
            if (btn_paste_chat_spam) {
                btn_paste_chat_spam = false;
                std::string clip = getClipboardText();
                if (!clip.empty()) opt_chat_spam_text = clip;
            }
            if (btn_send_chat_once) {
                btn_send_chat_once = false;
                triggerChatSendOnce();
            }
            static std::string chat_spam_desc_cls;
            chat_spam_desc_cls = (opt_chat_spammer ? "СПАМ ВКЛ (МАКС. СКОРОСТЬ): " : "Текст: ") + opt_chat_spam_text;
            c[n++] = { "Быстрый спамер в чат", chat_spam_desc_cls.c_str(), &opt_chat_spammer, s_sets_chat_spammer, 5, NULL, fa::bolt };
            c[n++] = { "Военный БПЛА MQ-9 (Дрон)", formatEpakSubtext(EPAK_MQ9, opt_drone_enabled, "MQ-9 Reaper активен: джойстик на экране", "Ударный БПЛА с ракетами Hellfire и FLIR"), &opt_drone_enabled, s_sets_drone, 4, NULL, fa::compass };
        c[n++] = { "Футбол: Управление мячом", (opt_ball_hud_visible ? (opt_ball_ctrl_active ? "ВКЛ: Джойстик и 3-е лицо мяча активны" : "Кнопка на HUD в Футболе (не мешает рулю)") : "Кнопка на HUD скрыта"), &opt_ball_hud_visible, s_sets_football_ball, 5, NULL, fa::gamepad };
            c[n++] = { "Рекламная Газель @ElementMOD", (opt_ad_gazelle ? "ВКЛ: Газель @ElementMOD в мире + пиар" : "Сетевая Газель + притягивание камер игроков"), &opt_ad_gazelle, s_sets_ad_gazelle, 4, NULL, fa::car };
            c[n++] = { "Speedhack", (opt_speedhack ? "Ускорение времени активно" : "Обычная скорость"), &opt_speedhack, s_sets_speedhack, 1, NULL, fa::tachometer };
            c[n++] = { "Проход сквозь стены", (opt_noclip_ignore_layers ? "Игнорирование коллизий слоев" : "Обычные коллизии"), &opt_noclip_ignore_layers, NULL, 0, NULL, fa::ghost };
            c[n++] = { "Рывок сквозь стену", "Рывок 10 метров вперед", NULL, NULL, 0, actNoclipStepCall, fa::forward };
            c[n++] = { "Удалить все объекты", getDestroyAllSpawnedDesc(), NULL, NULL, 0, actDestroyAllSpawned, fa::trash };
            c[n++] = { "Сбросить счётчики", "Обнулить статистику заспавненных объектов", NULL, NULL, 0, actResetSpawnCounters, fa::refresh };
        }
    } else if (tab == 7) {
        if (!is_pro) {
            c[n++] = { "[PRO] Вкладка «Игроки» закрыта", OBF_STR("Купи ключ в тг @matveu_zov для разблокировки"), NULL, NULL, 0, actBuyKeyTg, fa::lock };
            c[n++] = { OBF_STR("Купить PRO ключ"), OBF_STR("149 руб (7д) • 250 руб (мес) • 450 руб (навсегда) | @matveu_zov"), NULL, NULL, 0, actBuyKeyTg, fa::key };
            c[n++] = { OBF_STR("Ввести имеющийся ключ"), OBF_STR("Активировать PRO подписку"), NULL, NULL, 0, actOpenKeyInput, fa::shield };
        } else {
            c[n++] = { "Анти-бан", (opt_anti_ban ? "Блокировка репортов и банов активна" : "Защита выключена"), &opt_anti_ban, NULL, 0, NULL, fa::shield };
            c[n++] = { "Анти-кик", (opt_anti_kick ? "Защита от кика активна" : "Защита выключена"), &opt_anti_kick, NULL, 0, NULL, fa::shield };
            c[n++] = { "Анти-монетомет", (opt_coin_anti_tp ? (opt_coin_repel_others ? "Защита активна • Отталкивание чужих авто ВКЛ" : "Защитный куб вокруг монеты активен") : "Защита от принудительного ТП к монете"), &opt_coin_anti_tp, s_sets_anti_coin, 1, NULL, fa::shield };
            c[n++] = { "Всегда верный пароль румы", (opt_bypass_room_password ? "Любой пароль подходит для входа в комнату" : "Обычная проверка пароля"), &opt_bypass_room_password, NULL, 0, NULL, fa::key };
            c[n++] = { "Посадить ВСЕХ в тюрьму", "Окружить машины всех игроков блоками", NULL, NULL, 0, confirmJailAll, fa::lock };
            c[n++] = { "Заморозить ВСЕХ", "Намертво остановить машины всех игроков (без блоков)", NULL, NULL, 0, toggleFreezeAll, fa::lock };
            c[n++] = { "Краш комнаты", "Выбить всех игроков из игры", NULL, NULL, 0, confirmCrashRoom, fa::bomb };
            c[n++] = { "Кикнуть ВСЕХ", "Очистить комнату", NULL, NULL, 0, confirmKickAll, fa::user_times };
            c[n++] = { "ТП всех к себе", "Сетевой ТП всех машин к вам (с возвратом ников)", NULL, NULL, 0, confirmTpAll, fa::users };
            c[n++] = { "Подбросить ВСЕХ (+10 Y)", "Резко подкинуть машины всех игроков на +10м вверх", NULL, NULL, 0, actTossAllUp10, fa::arrow_up };
            c[n++] = { "Стать админом", (opt_force_master ? "Мастер принудительно у вас" : "Авто-захват мастера"), &opt_force_master, NULL, 0, NULL, fa::shield };
            c[n++] = { "Хоровод по кругу (35 км/ч)", (opt_circle_active ? "Круг активен • 35 км/ч (хитбоксы без столкновений)" : (opt_circle_expanded ? "Превью круга в 3D • Настрой диаметр и запусти" : "Нажми «Развернуть» для настройки и 3D-превью")), &opt_circle_expanded, s_sets_circle, 3, NULL, fa::users, true };
            if (g_in_crown_mode.load(std::memory_order_relaxed)) {
                c[n++] = { "Прокол шин (Заблокировано)", "Выйди из режима Корона - там прокол шин отключён", NULL, NULL, 0, NULL, fa::lock };
            } else {
                static std::string s_tp_desc_cls;
                const char* curTpTgt = (selected_ram_player >= 0 && selected_ram_player < ram_player_count && ram_player_names[selected_ram_player])
                    ? ram_player_names[selected_ram_player] : "Нет целей";
                s_tp_desc_cls = std::string("Цель: ") + curTpTgt + " | " + std::to_string((int)lroundf(opt_tire_puncture_sec)) + "с | " + g_tire_puncture_status;
                c[n++] = { "Прокол шин (Игроки)", s_tp_desc_cls.c_str(), NULL, s_sets_tire_puncture, 5, NULL, fa::bolt };
            }

            std::lock_guard<std::recursive_mutex> lock(g_playersMutex);
            int idx = 0;
            for (auto& [id, p] : g_players) {
                if (idx >= 16) break;
                player_pos_buf[idx] = p.pos;
                player_viewid_buf[idx] = p.viewId;

                std::string title = p.isLocal ? "[ВЫ] " : "";
                if (p.nick.empty()) {
                    title += "Игрок ID: " + std::to_string(p.viewId);
                } else {
                    title += p.nick;
                    if (p.nick.find('[') != std::string::npos) title += "[/b][/i][/u][/s]";
                }
                if (p.isMaster) title += " [АДМИН]";
                if (isPlayerFrozen(p.viewId)) title += " [СТОП]";
                if (isPlayerHijacked(p.viewId)) title += " [УГНАН]";
                if (!p.carName.empty()) {
                    title += " | " + p.carName;
                }
                player_name_buf[idx] = title;

                char buf[256];
                if (!p.carName.empty()) {
                    snprintf(buf, sizeof(buf), "Авто: %s | ID: %s | ViewID: %d",
                             p.carName.c_str(),
                             p.playFabId.empty() ? "Нет" : p.playFabId.c_str(),
                             p.viewId);
                } else {
                    std::string cleanNick = p.nick.empty() ? "Нет" : stripNguiTags(p.nick);
                    snprintf(buf, sizeof(buf), "Nick: %s | ID: %s | ViewID: %d",
                             cleanNick.c_str(),
                             p.playFabId.empty() ? "Неизвестен" : p.playFabId.c_str(),
                             p.viewId);
                }
                player_desc_buf[idx] = buf;

                int p_idx = idx;

                bool isFrz = isPlayerFrozen(p.viewId);
                bool isHjk = isPlayerHijacked(p.viewId);
                s_sets_player_actions[idx][0] = { "Телепорт к нему", SET_BUTTON, &player_tp_trigger[idx], NULL, NULL, 0, NULL, 0, 0, 0, NULL };
                s_sets_player_actions[idx][1] = { "Катапульта Белазом", SET_BUTTON, &player_launch_trigger[idx], NULL, NULL, 0, NULL, 0, 0, 0, NULL };
                s_sets_player_actions[idx][2] = { "Тюрьма (блоки)", SET_BUTTON, &player_jail_trigger[idx], NULL, NULL, 0, NULL, 0, 0, 0, NULL };
                s_sets_player_actions[idx][3] = { isFrz ? "Разморозить" : "Заморозить (Намертво)", SET_BUTTON, &player_freeze_trigger[idx], NULL, NULL, 0, NULL, 0, 0, 0, NULL };
                s_sets_player_actions[idx][4] = { isHjk ? "Вернуться в свою тачку" : "Угнать тачку (Вселиться)", SET_BUTTON, &player_hijack_trigger[idx], NULL, NULL, 0, NULL, 0, 0, 0, NULL };
                s_sets_player_actions[idx][5] = { "Кикнуть игрока", SET_BUTTON, &player_kick_trigger[idx], NULL, NULL, 0, NULL, 0, 0, 0, NULL };
                s_sets_player_actions[idx][6] = { "Стать админом", SET_BOOL, &opt_force_master, NULL, NULL, 0, NULL, 0, 0, 0, NULL };

                if (player_tp_trigger[p_idx]) {
                    player_tp_trigger[p_idx] = false;
                    teleportTo(player_pos_buf[p_idx]);
                }
                if (player_launch_trigger[p_idx]) {
                    player_launch_trigger[p_idx] = false;
                    launchPlayerIntoSpace(player_pos_buf[p_idx], player_viewid_buf[p_idx]);
                }
                if (player_jail_trigger[p_idx]) {
                    player_jail_trigger[p_idx] = false;
                    jailPlayerAtPos(player_pos_buf[p_idx], player_viewid_buf[p_idx]);
                }
                if (player_freeze_trigger[p_idx]) {
                    player_freeze_trigger[p_idx] = false;
                    int targetViewId = player_viewid_buf[p_idx];
                    bool currentlyFrozen = isPlayerFrozen(targetViewId);
                    freezePlayer(targetViewId, !currentlyFrozen);
                }
                if (player_hijack_trigger[p_idx]) {
                    player_hijack_trigger[p_idx] = false;
                    int targetViewId = player_viewid_buf[p_idx];
                    bool currentlyHijacked = isPlayerHijacked(targetViewId);
                    hijackPlayer(targetViewId, !currentlyHijacked);
                }
                if (player_kick_trigger[p_idx]) {
                    player_kick_trigger[p_idx] = false;
                    kickPlayer(player_viewid_buf[p_idx]);
                }

                uint8_t mb = (p.hasElementMod && !p.isLocal) ? (p.hasElementProPlus ? 3 : (p.hasElementPro ? 2 : 1)) : 0;
                c[n++] = { player_name_buf[idx].c_str(), player_desc_buf[idx].c_str(), &player_expanded[idx], s_sets_player_actions[idx], 7, NULL, fa::user, false, 0, mb };
                idx++;
            }
        }
    } else if (tab == 8) {
        static std::string ds4_set_desc;
        if (opt_ds4_enabled) {
            ds4_set_desc = (g_ds4.connected ? ("[OK] Подключен: " + g_ds4.deviceName) : "Ожидание Bluetooth...") + std::string(" | Раскладка Symbols (B)");
        } else {
            ds4_set_desc = "Выключен";
        }
        {
            static std::string s_pv_desc_c;
            s_pv_desc_c = "Стекло " + std::to_string((int)opt_podval_panel) + "% / Фон " + std::to_string((int)opt_podval_backdrop) + "% / WM " + std::to_string((int)opt_watermark_alpha) + "%";
            cell& pvCell = c[n++];
            pvCell = { "Внешний вид", s_pv_desc_c.c_str(), NULL, s_sets_podval_ui, 6, NULL, fa::palette };
            pvCell.always_open = true;
        }
        c[n++] = { "Telegram", OBF_STR("@matveu_zov"), NULL, NULL, 0, actOpenPodvalTg, fa::bolt };
        c[n++] = { "Раскладка меню", menu_layout_names[opt_menu_layout == 1 ? 1 : 0], NULL, s_sets_layout, 1, NULL, fa::sliders_h };
        c[n++] = { "Быстрые HUD Бинды", (opt_hud_binds ? "Отображаются на экране (Перетаскиваемые)" : "Выключены"), &opt_hud_binds, s_sets_hud_binds, 8, NULL, fa::sliders_h };
        c[n++] = { "Пинг в Watermark", (opt_watermark_ping ? "Показывается рядом с FPS" : "Скрыт"), &opt_watermark_ping, NULL, 0, NULL, fa::tachometer };
        c[n++] = { "Геймпад DualShock 4 (BT)", ds4_set_desc.c_str(), &opt_ds4_enabled, s_sets_ds4, 3, NULL, fa::gamepad };
        c[n++] = { "Режим в Приколюхах", (opt_fun_mode == 1 ? "Тумблеры (Авто-спам)" : "Кнопки (Одиночный)"), NULL, s_sets_fun_mode, 1, NULL, fa::sliders_h };
        {
            static char s_belaz_y_desc_c[32];
            float by_c = (fabsf(opt_belaz_catapult_y) < 0.05f) ? 0.0f : opt_belaz_catapult_y;
            snprintf(s_belaz_y_desc_c, sizeof(s_belaz_y_desc_c), "%.1f Y", by_c);
            c[n++] = { "Высота катапульты Белазом", s_belaz_y_desc_c, NULL, s_sets_belaz_y, 1, NULL, fa::arrow_up };
        }
        c[n++] = { "Скрыть созданные авто (Локально)", (opt_hide_spawned_cars_locally ? "ВКЛ (Скрыты у себя, видны другим)" : "ВЫКЛ (Видны всем)"), &opt_hide_spawned_cars_locally, NULL, 0, NULL, fa::eye_slash };
        c[n++] = { OBF_STR("Управление PRO"), (is_pro ? (isProPlusAuthorized() ? OBF_STR("Подписка активна [PRO+]") : OBF_STR("Подписка активна [PRO]")) : OBF_STR("Ввести / Сменить ключ")), NULL, NULL, 0, actOpenKeyInput, fa::key };
    } else if (tab == 9) {
        appendProfileSubscriptionCells(c, n, is_pro);
    } else if (tab == 10) {

        static std::string s_sess_mode;
        static std::string myPfid;
        myPfid = opt_has_custom_login_token ?
            (!opt_custom_login_playfab_id.empty() ? opt_custom_login_playfab_id : getLocalPlayerPlayFabId()) :
            getLocalPlayerPlayFabId();
        if (myPfid.empty()) myPfid = "Не определён";

        if (opt_has_custom_login_token) {
            s_sess_mode = (g_active_token_slot >= 0 ? ("Слот " + std::to_string(g_active_token_slot + 1) + " («" + g_token_slots[g_active_token_slot].name + "»)") : "Кастомный токен");
        } else {
            s_sess_mode = "Родной профиль телефона";
        }

        c[n++] = { "Режим сессии", s_sess_mode.c_str(), NULL, NULL, 0, NULL, fa::user };
        c[n++] = { "ID Игрока", myPfid.c_str(), NULL, NULL, 0, NULL, fa::shield };
        c[n++] = { "Связь с сервером", (g_playFabAuthCtx != 0 ? "Подключено (В сети)" : "Ожидание подключения..."), NULL, NULL, 0, NULL, fa::user };

        if (opt_has_custom_login_token) {
            c[n++] = { "Вернуться на свой аккаунт", "Сбросить токен и вернуть профиль телефона", NULL, NULL, 0, actRestoreNormalAccount, fa::refresh };
        }
        c[n++] = { "Менеджер токенов (Окно)", "Открыть визуальное окно управления", NULL, NULL, 0, actOpenTokenManager, fa::key };
        c[n++] = { "Быстрый вход из буфера", "Вставить токен из буфера и войти", NULL, NULL, 0, actQuickPasteLogin, fa::copy };

        static std::string s_s1_desc, s_s2_desc, s_s3_desc;
        s_s1_desc = g_token_slots[0].token.empty() ? "Пусто | Нажми для записи текущего" : (g_active_token_slot == 0 ? "[АКТИВЕН] " + g_token_slots[0].name : g_token_slots[0].name + " | Нажми для входа");
        s_s2_desc = g_token_slots[1].token.empty() ? "Пусто | Нажми для записи текущего" : (g_active_token_slot == 1 ? "[АКТИВЕН] " + g_token_slots[1].name : g_token_slots[1].name + " | Нажми для входа");
        s_s3_desc = g_token_slots[2].token.empty() ? "Пусто | Нажми для записи текущего" : (g_active_token_slot == 2 ? "[АКТИВЕН] " + g_token_slots[2].name : g_token_slots[2].name + " | Нажми для входа");

        c[n++] = { "Слот 1: Аккаунт", s_s1_desc.c_str(), NULL, NULL, 0, actSlot1Toggle, fa::user };
        if (!g_token_slots[0].token.empty()) {
            c[n++] = { "Очистить Слот 1", "Удалить сохранённый токен", NULL, NULL, 0, actClearSlot1, fa::trash };
        }

        c[n++] = { "Слот 2: Аккаунт", s_s2_desc.c_str(), NULL, NULL, 0, actSlot2Toggle, fa::user };
        if (!g_token_slots[1].token.empty()) {
            c[n++] = { "Очистить Слот 2", "Удалить сохранённый токен", NULL, NULL, 0, actClearSlot2, fa::trash };
        }

        c[n++] = { "Слот 3: Аккаунт", s_s3_desc.c_str(), NULL, NULL, 0, actSlot3Toggle, fa::user };
        if (!g_token_slots[2].token.empty()) {
            c[n++] = { "Очистить Слот 3", "Удалить сохранённый токен", NULL, NULL, 0, actClearSlot3, fa::trash };
        }

        c[n++] = { "Показать токен", (showTokens ? "Токен открыт" : "Показать токен аккаунта"), &showTokens, NULL, 0, NULL, fa::key };
        if (showTokens && g_playFabAuthCtx != 0) {
            uintptr_t pTicket = 0;
            KittyMemory::memRead(&pTicket, reinterpret_cast<void*>(g_playFabAuthCtx + 0x18), sizeof(uintptr_t));
            std::string ticket = readMonoString_menu(pTicket);
            ticket_str_buf = ticket.empty() ? "Токен не найден" : ticket;
            c[n++] = { "Токен аккаунта", ticket_str_buf.c_str(), NULL, NULL, 0, NULL, fa::shield };
            c[n++] = { "Скопировать токен", "Нажми для копирования", NULL, NULL, 0, copyAccountToken, fa::copy };
        }
    } else if (tab == 11) {

        appendModCarCells(c, n);
    } else if (tab == 12) {

        appendRoomTabCells(c, n);
    }

    return n;
}

static bool inside(float x, float y, float x0, float y0, float x1, float y1) {
    return x >= x0 && x <= x1 && y >= y0 && y <= y1;
}

static int matchNguiTag(const char* s, bool& bold, bool& italic, bool& underline, bool& strike) {
    if (!s || s[0] != '[') return 0;
    const char* close = strchr(s + 1, ']');
    if (!close) return 0;
    int innerLen = (int)(close - (s + 1));
    if (innerLen <= 0 || innerLen > 64) return 0;

    auto eqCI = [](const char* a, const char* b, int len) -> bool {
        for (int i = 0; i < len; i++) {
            char ca = (a[i] >= 'A' && a[i] <= 'Z') ? (char)(a[i] + 32) : a[i];
            char cb = (b[i] >= 'A' && b[i] <= 'Z') ? (char)(b[i] + 32) : b[i];
            if (ca != cb) return false;
        }
        return b[len] == '\0';
    };

    const char* p = s + 1;
    if (innerLen == 1) {
        char c = (*p >= 'A' && *p <= 'Z') ? (char)(*p + 32) : *p;
        if (c == 'b') { bold = true; return 3; }
        if (c == 'i') { italic = true; return 3; }
        if (c == 'u') { underline = true; return 3; }
        if (c == 's') { strike = true; return 3; }
        if (c == 'c' || c == '-') { return 3; }
        return 0;
    }
    if (innerLen == 2 && p[0] == '/') {
        char c = (p[1] >= 'A' && p[1] <= 'Z') ? (char)(p[1] + 32) : p[1];
        if (c == 'b') { bold = false; return 4; }
        if (c == 'i') { italic = false; return 4; }
        if (c == 'u') { underline = false; return 4; }
        if (c == 's') { strike = false; return 4; }
        if (c == 'c') { return 4; }
        return 0;
    }
    if (innerLen == 3 && eqCI(p, "sup", 3)) return 5;
    if (innerLen == 3 && eqCI(p, "sub", 3)) return 5;
    if (innerLen == 4 && eqCI(p, "/sup", 4)) return 6;
    if (innerLen == 4 && eqCI(p, "/sub", 4)) return 6;
    if (innerLen == 4 && eqCI(p, "/url", 4)) return 6;
    if (innerLen > 4 && eqCI(p, "url=", 4)) return innerLen + 2;

    if (innerLen == 6 || innerLen == 8) {
        bool isHex = true;
        for (int i = 0; i < innerLen; i++) {
            char c = p[i];
            if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F'))) {
                isHex = false;
                break;
            }
        }
        if (isHex) return innerLen + 2;
    }
    return 0;
}

static std::string stripNguiTags(const std::string& text) {
    if (text.find('[') == std::string::npos) return text;
    std::string out;
    out.reserve(text.size());
    bool b = false, it = false, u = false, st = false;
    const char* s = text.c_str();
    size_t i = 0, len = text.size();
    while (i < len) {
        if (s[i] == '[') {
            int skip = matchNguiTag(s + i, b, it, u, st);
            if (skip > 0) {
                i += (size_t)skip;
                continue;
            }
        }
        out.push_back(s[i++]);
    }
    return out;
}

static ImVec2 calcFormattedNguiTextSize(ImFont* font, float font_size, const char* text) {
    if (!font || !text) return ImVec2(0.f, font_size);
    if (!strchr(text, '[')) {
        return font->CalcTextSizeA(font_size, FLT_MAX, 0.f, text);
    }
    std::string clean = stripNguiTags(text);
    return font->CalcTextSizeA(font_size, FLT_MAX, 0.f, clean.c_str());
}

static void drawFormattedNguiText(ImDrawList* dl, ImFont* font, float font_size, ImVec2 pos, ImU32 col, const char* text, float sc) {
    if (!dl || !font || !text || !*text) return;
    if (!strchr(text, '[')) {
        dl->AddText(font, font_size, pos, col, text);
        return;
    }

    bool bold = false, italic = false, underline = false, strike = false;
    float cur_x = pos.x;
    const char* p = text;

    while (*p) {
        const char* seg_start = p;
        bool seg_b = bold, seg_i = italic, seg_u = underline, seg_s = strike;
        while (*p) {
            if (*p == '[') {
                bool nb = bold, ni = italic, nu = underline, ns = strike;
                int skip = matchNguiTag(p, nb, ni, nu, ns);
                if (skip > 0) {
                    break;
                }
            }
            p++;
        }

        if (p > seg_start) {
            ImVec2 seg_sz = font->CalcTextSizeA(font_size, FLT_MAX, 0.f, seg_start, p);
            int vtx_start = dl->VtxBuffer.Size;
            dl->AddText(font, font_size, ImVec2(cur_x, pos.y), col, seg_start, p);
            if (seg_b) {
                float bold_off = (0.95f * sc > 0.7f) ? (0.95f * sc) : 0.7f;
                dl->AddText(font, font_size, ImVec2(cur_x + bold_off, pos.y), col, seg_start, p);
            }
            int vtx_end = dl->VtxBuffer.Size;
            if (seg_i && vtx_end > vtx_start) {
                float mid_y = pos.y + font_size * 0.55f;
                float skew = 0.26f;
                for (int v = vtx_start; v < vtx_end; v++) {
                    dl->VtxBuffer[v].pos.x += (mid_y - dl->VtxBuffer[v].pos.y) * skew;
                }
            }
            float line_th = (1.3f * sc > 1.0f) ? (1.3f * sc) : 1.0f;
            if (seg_u) {
                float uy = pos.y + font_size * 0.96f;
                dl->AddLine(ImVec2(cur_x, uy), ImVec2(cur_x + seg_sz.x, uy), col, line_th);
            }
            if (seg_s) {
                float sy = pos.y + font_size * 0.55f;
                dl->AddLine(ImVec2(cur_x, sy), ImVec2(cur_x + seg_sz.x, sy), col, line_th);
            }
            cur_x += seg_sz.x;
        }

        if (*p == '[') {
            int skip = matchNguiTag(p, bold, italic, underline, strike);
            if (skip > 0) {
                p += skip;
            } else {
                p++;
            }
        }
    }
}

static void tog(ImDrawList* dl, float x, float y, float w, float h, float a) {
    ThemeColors theme = get_current_theme();
    podval_ui::drawPodvalToggle(dl, x, y, w, h, a, 1.0f,
                                podval_ui::activeAccentCol(theme, 1.0f),
                                podval_ui::accentKnobCol(theme, 1.0f));
}

static void rgb2hsv(float r, float g, float b, float& h, float& s, float& v) {
    float mx = r > g ? r : g;
    mx = mx > b ? mx : b;
    float mn = r < g ? r : g;
    mn = mn < b ? mn : b;
    float d = mx - mn;
    v = mx;
    if (d < 0.0001f) { h = 0.f; s = 0.f; return; }
    s = d / mx;
    if (mx == r) h = fmodf((g - b) / d, 6.f);
    else if (mx == g) h = (b - r) / d + 2.f;
    else h = (r - g) / d + 4.f;
    h /= 6.f;
    if (h < 0.f) h += 1.f;
}

static void hsv2rgb(float h, float s, float v, float& r, float& g, float& b) {
    h = h - floorf(h);
    int i = (int)(h * 6.f);
    float f = h * 6.f - i;
    float p = v * (1.f - s);
    float q = v * (1.f - s * f);
    float t = v * (1.f - s * (1.f - f));
    switch (i % 6) {
        case 0: r = v; g = t; b = p; break;
        case 1: r = q; g = v; b = p; break;
        case 2: r = p; g = v; b = t; break;
        case 3: r = p; g = q; b = v; break;
        case 4: r = t; g = p; b = v; break;
        default: r = v; g = p; b = q; break;
    }
}

static bool cpop = false;
static ImVec4* cpop_t = nullptr;
static float cpop_sv_x = 1.f, cpop_sv_y = 0.f;
static float cpop_hue = 0.f;
static int cpop_drag = 0;
static int cpop_open_frame = -1;

static void cpop_open(ImVec4* c) {
    cpop_t = c;
    cpop = true;
    cpop_drag = 0;
    cpop_open_frame = ImGui::GetFrameCount();
    float h, s, v;
    rgb2hsv(c->x, c->y, c->z, h, s, v);
    cpop_hue = h;
    cpop_sv_x = s;
    cpop_sv_y = 1.f - v;
}

static float clamp01(float x) { return x < 0.f ? 0.f : (x > 1.f ? 1.f : x); }

static void cpop_update() {
    if (!cpop_t) return;
    float r, g, b;
    hsv2rgb(cpop_hue, cpop_sv_x, 1.f - cpop_sv_y, r, g, b);
    cpop_t->x = r;
    cpop_t->y = g;
    cpop_t->z = b;
}

static void cpop_draw(ImDrawList* dl, float sc, float mx, float my, float wx, float wy, float ww, float wh, bool press, bool tap, bool down) {
    if (!cpop || !cpop_t) return;
    float pw = 280.f * sc;
    float pad = 12.f * sc;
    float huew = 14.f * sc;
    float svsz = pw - pad * 2.f - huew - 8.f * sc;
    float ph = 40.f * sc + svsz + 8.f * sc + 12.f * sc + 14.f * sc;
    float px = wx + ww * 0.5f - pw * 0.5f;
    float py = wy + wh * 0.5f - ph * 0.5f;
    float svx = px + pad;
    float svy = py + 38.f * sc;
    float huex = svx + svsz + 6.f * sc;
    float hueh = svsz;
    float abx = svx;
    float aby = svy + svsz + 8.f * sc;
    float abh = 12.f * sc;

    podval_ui::drawSurface(dl, px, py, pw, ph, 16.f * sc, 1.0f, sc,  false,  false);

    if (watermark::espFont) {
        podval_ui::drawTextEx(dl, watermark::espFont, 14.5f * sc, ImVec2(px + pad, py + (38.f * sc - 14.5f * sc) * 0.5f), podval_ui::kWhite, "Цвет", true);
        float xb = 22.f * sc;
        float bx = px + pw - pad - xb;
        float by = py + (38.f * sc - xb) * 0.5f;
        bool xh = inside(mx, my, bx, by, bx + xb, by + xb);
        podval_ui::drawCloseBtn(dl, bx, by, xb, xh, 1.0f, sc * 0.85f);
        if ((press || tap) && xh) { cpop = false; return; }
    }

    float r, g, b;
    hsv2rgb(cpop_hue, 1.f, 1.f, r, g, b);
    ImU32 hue_c = IM_COL32((int)(r * 255), (int)(g * 255), (int)(b * 255), 255);
    dl->AddRectFilledMultiColor(ImVec2(svx, svy), ImVec2(svx + svsz, svy + svsz),
        IM_COL32(255, 255, 255, 255), hue_c, hue_c, IM_COL32(255, 255, 255, 255));
    dl->AddRectFilledMultiColor(ImVec2(svx, svy), ImVec2(svx + svsz, svy + svsz),
        IM_COL32(0, 0, 0, 0), IM_COL32(0, 0, 0, 0), IM_COL32(0, 0, 0, 255), IM_COL32(0, 0, 0, 255));
    dl->AddRect(ImVec2(svx, svy), ImVec2(svx + svsz, svy + svsz), IM_COL32(0, 0, 0, 120), 0.f, 0, 1.f);

    float mkx = svx + cpop_sv_x * svsz;
    float mky = svy + cpop_sv_y * svsz;
    dl->AddCircle(ImVec2(mkx, mky), 5.f * sc, IM_COL32(0, 0, 0, 180), 16, 1.2f);
    dl->AddCircleFilled(ImVec2(mkx, mky), 4.f * sc, IM_COL32(255, 255, 255, 255), 16);

    ImU32 hc[7] = {
        IM_COL32(255, 0, 0, 255), IM_COL32(255, 255, 0, 255), IM_COL32(0, 255, 0, 255),
        IM_COL32(0, 255, 255, 255), IM_COL32(0, 0, 255, 255), IM_COL32(255, 0, 255, 255),
        IM_COL32(255, 0, 0, 255)
    };
    for (int k = 0; k < 6; k++) {
        float y0 = svy + hueh * k / 6.f;
        float y1 = svy + hueh * (k + 1) / 6.f;
        dl->AddRectFilledMultiColor(ImVec2(huex, y0), ImVec2(huex + huew, y1), hc[k], hc[k], hc[k + 1], hc[k + 1]);
    }
    dl->AddRect(ImVec2(huex, svy), ImVec2(huex + huew, svy + hueh), IM_COL32(0, 0, 0, 120), 0.f, 0, 1.f);
    float hby = svy + cpop_hue * hueh;
    dl->AddRectFilled(ImVec2(huex - 3.f * sc, hby - 1.f * sc), ImVec2(huex + huew + 3.f * sc, hby + 1.f * sc), IM_COL32(255, 255, 255, 255));

    hsv2rgb(cpop_hue, cpop_sv_x, 1.f - cpop_sv_y, r, g, b);
    ImU32 ac = IM_COL32((int)(r * 255), (int)(g * 255), (int)(b * 255), 255);
    ImU32 at = IM_COL32((int)(r * 255), (int)(g * 255), (int)(b * 255), 0);
    dl->AddRectFilled(ImVec2(abx, aby), ImVec2(abx + svsz, aby + abh), IM_COL32(0, 0, 0, 255));
    dl->AddRectFilledMultiColor(ImVec2(abx, aby), ImVec2(abx + svsz, aby + abh), ac, at, at, ac);
    dl->AddRect(ImVec2(abx, aby), ImVec2(abx + svsz, aby + abh), IM_COL32(0, 0, 0, 120), 0.f, 0, 1.f);
    float abx2 = abx + cpop_t->w * svsz;
    dl->AddRectFilled(ImVec2(abx2 - 1.f * sc, aby - 3.f * sc), ImVec2(abx2 + 1.f * sc, aby + abh + 3.f * sc), IM_COL32(255, 255, 255, 255));

    bool over = inside(mx, my, px, py, px + pw, py + ph);
    if (press) {
        if (!over) { cpop = false; return; }
        if (inside(mx, my, svx, svy, svx + svsz, svy + svsz)) cpop_drag = 1;
        else if (inside(mx, my, huex, svy, huex + huew, svy + hueh)) cpop_drag = 2;
        else if (inside(mx, my, abx, aby, abx + svsz, aby + abh)) cpop_drag = 3;
    }
    if (tap && !over && ImGui::GetFrameCount() > cpop_open_frame) { cpop = false; return; }
    if (cpop_drag == 1 && down) {
        cpop_sv_x = clamp01((mx - svx) / svsz);
        cpop_sv_y = clamp01((my - svy) / svsz);
        cpop_update();
    } else if (cpop_drag == 2 && down) {
        cpop_hue = clamp01((my - svy) / hueh);
        cpop_update();
    } else if (cpop_drag == 3 && down) {
        cpop_t->w = clamp01((mx - abx) / svsz);
    }
    if (!down)
        cpop_drag = 0;
}

static bool picker_pop = false;
static setting* picker_pop_st = nullptr;
static float picker_scroll = 0.f;
static float picker_scroll_vel = 0.f;
static float picker_drag_start_y = 0.f;
static float picker_drag_start_x = 0.f;
static float picker_scroll_start = 0.f;
static bool picker_is_dragging = false;
static bool picker_has_dragged = false;
static int picker_open_frame = 0;
static float picker_last_touch_y = 0.f;

static std::vector<std::string> picker_snapshot_names;
static std::vector<const char*> picker_snapshot_ptrs;
static const char* picker_title_str = nullptr;
static int picker_snapshot_opts = 0;

static bool isPhotoGallerySetting(const setting* st) {
    if (!st) return false;
    return (st == &s_sets_skin_list[0] ||
            st == &s_sets_custom_prefab[0] ||
            st == &s_sets_car_list[0]);
}

static bool resolvePhotoTargetForSetting(const setting* st, int idx, std::string& outPrefab, int& outSkinIdx, bool& outApplyModStance) {
    outPrefab.clear();
    outSkinIdx = 0;
    outApplyModStance = true;
    if (!st || idx < 0) return false;

    if (st == &s_sets_skin_list[0]) {
        if (g_skin_current_prefab.empty()) return false;
        outPrefab = g_skin_current_prefab;
        outSkinIdx = idx;
        outApplyModStance = true;
        return true;
    }
    if (st == &s_sets_custom_prefab[0]) {
        if (idx >= 38) return false;
        outPrefab = stripCarIdxPrefix(all_cars_names_static[idx]);
        outSkinIdx = 0;
        outApplyModStance = true;
        return !outPrefab.empty();
    }
    if (st == &s_sets_car_list[0]) {
        if (idx >= st->opts || !st->opt_names || !st->opt_names[idx]) return false;
        outPrefab = stripCarIdxPrefix(st->opt_names[idx]);
        outSkinIdx = 0;
        outApplyModStance = true;
        return !outPrefab.empty();
    }
    return false;
}

static void picker_open(setting* st) {
    if (!st || !st->i || st->opts <= 0) return;
    picker_pop = true;
    picker_pop_st = st;
    picker_scroll = 0.f;
    picker_scroll_vel = 0.f;
    picker_is_dragging = false;
    picker_has_dragged = false;
    picker_open_frame = ImGui::GetFrameCount();

    picker_title_str = st->name ? st->name : "Выбор";
    picker_snapshot_opts = st->opts;
    picker_snapshot_names.clear();
    picker_snapshot_ptrs.clear();
    picker_snapshot_names.reserve(st->opts);
    picker_snapshot_ptrs.reserve(st->opts);
    for (int k = 0; k < st->opts; k++) {
        const char* s = (st->opt_names && st->opt_names[k]) ? st->opt_names[k] : "";
        picker_snapshot_names.push_back(s);
    }
    for (int k = 0; k < st->opts; k++) {
        picker_snapshot_ptrs.push_back(picker_snapshot_names[k].c_str());
    }

    int cur_idx = *st->i;
    if (cur_idx < 0) cur_idx = 0;
    if (cur_idx >= st->opts) cur_idx = st->opts - 1;

    ImGuiIO& io = ImGui::GetIO();
    float sw = io.DisplaySize.x;
    float sh = io.DisplaySize.y;
    float sc = sw / 1920.f;

    if (isPhotoGallerySetting(st)) {
        float pw = fminf(sw - 32.f * sc, 940.f * sc);
        float ph = fminf(sh - 32.f * sc, 580.f * sc);
        int cols = (pw < 560.f * sc) ? 2 : 3;
        float gap = 12.f * sc;
        float inner_w = pw - 28.f * sc - 8.f * sc;
        float card_w = (inner_w - gap * (float)(cols - 1)) / (float)cols;
        float card_h = card_w * 0.625f + 8.f * sc;
        float row_step = card_h + gap;
        float list_h = ph - 54.f * sc - 20.f * sc;
        int cur_row = cur_idx / cols;
        picker_scroll = (float)cur_row * row_step - (list_h * 0.5f) + (card_h * 0.5f);
        if (picker_scroll < 0.f) picker_scroll = 0.f;
    } else {
        float item_h = 44.f * sc;
        float ph = 460.f * sc;
        float hdr_h = 50.f * sc;
        float list_h = ph - hdr_h - 14.f * sc;
        picker_scroll = cur_idx * item_h - (list_h * 0.5f) + (item_h * 0.5f);
        if (picker_scroll < 0.f) picker_scroll = 0.f;
    }
}

static void picker_render_photo_gallery(ImDrawList* dl, float sc, bool press, bool tap, bool down, float io_mx, float io_my) {
    ThemeColors theme = get_current_theme();
    int theme_ar = (theme.accent >> 0) & 0xFF;
    int theme_ag = (theme.accent >> 8) & 0xFF;
    int theme_ab = (theme.accent >> 16) & 0xFF;

    ImGuiIO& io = ImGui::GetIO();
    float sw = io.DisplaySize.x;
    float sh = io.DisplaySize.y;

    float pw = fminf(sw - 32.f * sc, 940.f * sc);
    float ph = fminf(sh - 32.f * sc, 580.f * sc);
    float px = (sw - pw) * 0.5f;
    float py = (sh - ph) * 0.5f;

    float hdr_h = 54.f * sc;
    ImU32 pvAcc  = podval_ui::activeAccentCol(theme, 1.0f);
    ImU32 pvKnob = podval_ui::accentKnobCol(theme, 1.0f);
    int pv_ar = (pvAcc >> 0) & 0xFF, pv_ag = (pvAcc >> 8) & 0xFF, pv_ab = (pvAcc >> 16) & 0xFF;
    (void)theme_ar; (void)theme_ag; (void)theme_ab;
    theme_ar = pv_ar; theme_ag = pv_ag; theme_ab = pv_ab;

    dl->AddRectFilled(ImVec2(0, 0), ImVec2(sw, sh), IM_COL32(0, 0, 0, 96));
    podval_ui::drawSurface(dl, px, py, pw, ph, 22.f * sc, 1.0f, sc,  false,  false);
    dl->AddLine(ImVec2(px + 14.f * sc, py + hdr_h), ImVec2(px + pw - 14.f * sc, py + hdr_h), IM_COL32(255, 255, 255, 26), 1.f);

    int opts = picker_snapshot_opts;
    std::string headerTitle;
    if (picker_pop_st == &s_sets_skin_list[0]) {
        headerTitle = !g_skin_car_name.empty()
            ? ("Скины • " + g_skin_car_name + " (" + std::to_string(opts) + ")")
            : ("Список скинов (" + std::to_string(opts) + ")");
    } else {
        headerTitle = std::string(picker_title_str ? picker_title_str : "Выбор") + " (" + std::to_string(opts) + ")";
    }

    float cb_sz = 32.f * sc;
    float cb_x = px + pw - cb_sz - 12.f * sc;
    float cb_y = py + (hdr_h - cb_sz) * 0.5f;
    bool hover_close = inside(io_mx, io_my, cb_x, cb_y, cb_x + cb_sz, cb_y + cb_sz);
    podval_ui::drawCloseBtn(dl, cb_x, cb_y, cb_sz, hover_close, 1.0f, sc);

    float rb_w = 114.f * sc;
    float rb_h = 30.f * sc;
    float rb_x = cb_x - rb_w - 8.f * sc;
    float rb_y = py + (hdr_h - rb_h) * 0.5f;
    bool hover_refresh = inside(io_mx, io_my, rb_x, rb_y, rb_x + rb_w, rb_y + rb_h);
    podval_ui::drawButton(dl, watermark::espFont, rb_x, rb_y, rb_w, rb_h, 8.f * sc, "Обновить", 13.f * sc, false, hover_refresh, 1.0f, pvAcc, pvKnob);

    float title_max_x = rb_x - 10.f * sc;
    int pendingShots = car_skin_previews::getPendingCount();
    if (pendingShots > 0 && watermark::espFont) {
        char capBuf[32];
        snprintf(capBuf, sizeof(capBuf), "Загрузка (%d)...", pendingShots);
        ImVec2 csz = watermark::espFont->CalcTextSizeA(12.5f * sc, FLT_MAX, 0.f, capBuf);
        float pw_cap = csz.x + 28.f * sc;
        float px_cap = rb_x - pw_cap - 8.f * sc;
        if (px_cap > px + 180.f * sc) {
            float py_cap = py + (hdr_h - 26.f * sc) * 0.5f;
            dl->AddRectFilled(ImVec2(px_cap, py_cap), ImVec2(px_cap + pw_cap, py_cap + 26.f * sc),
                IM_COL32(255, 255, 255, 18), 13.f * sc);
            float pulse = 0.5f + 0.5f * sinf((float)ImGui::GetTime() * 6.0f);
            dl->AddCircleFilled(ImVec2(px_cap + 12.f * sc, py_cap + 13.f * sc), 3.2f * sc,
                IM_COL32(pv_ar, pv_ag, pv_ab, (int)(130 + 125 * pulse)), 12);
            dl->AddText(watermark::espFont, 12.5f * sc, ImVec2(px_cap + 20.f * sc, py_cap + (26.f * sc - csz.y) * 0.5f),
                podval_ui::kText, capBuf);
            title_max_x = px_cap - 10.f * sc;
        }
    }

    if (watermark::espFont) {
        dl->PushClipRect(ImVec2(px + 16.f * sc, py), ImVec2(title_max_x, py + hdr_h), true);
        ImVec2 tsz = watermark::espFont->CalcTextSizeA(18.f * sc, FLT_MAX, 0.f, headerTitle.c_str());
        podval_ui::drawTextEx(dl, watermark::espFont, 18.f * sc, ImVec2(px + 18.f * sc, py + (hdr_h - tsz.y) * 0.5f), podval_ui::kWhite, headerTitle.c_str(), true);
        dl->PopClipRect();
    }

    int cols = (pw < 560.f * sc) ? 2 : 3;
    float pad_x = 14.f * sc;
    float gap = 12.f * sc;
    float sb_reserve = 8.f * sc;
    float inner_w = pw - pad_x * 2.f - sb_reserve;
    float card_w = (inner_w - gap * (float)(cols - 1)) / (float)cols;
    float card_h = card_w * 0.625f + 8.f * sc;
    float row_step = card_h + gap;
    int num_rows = (opts + cols - 1) / cols;

    float list_top = py + hdr_h + 10.f * sc;
    float list_bot = py + ph - 10.f * sc;
    float list_h = list_bot - list_top;
    float total_h = (num_rows > 0) ? ((float)num_rows * card_h + (float)(num_rows - 1) * gap) : 0.f;
    float max_scroll = total_h - list_h;
    if (max_scroll < 0.f) max_scroll = 0.f;

    bool over_list = inside(io_mx, io_my, px, list_top, px + pw, list_bot);
    bool over_popup = inside(io_mx, io_my, px, py, px + pw, py + ph);

    float dt = io.DeltaTime > 0.f && io.DeltaTime < 0.1f ? io.DeltaTime : 0.016f;
    float touch_slop = 16.f * sc;

    auto triggerGalleryRefresh = [&]() {
        std::vector<std::pair<std::string, int>> items;
        items.reserve(opts);
        for (int k = 0; k < opts; k++) {
            std::string pf;
            int sk = 0;
            bool stc = true;
            if (resolvePhotoTargetForSetting(picker_pop_st, k, pf, sk, stc)) {
                items.emplace_back(std::move(pf), sk);
            }
        }
        car_skin_previews::invalidateList(items);
    };

    if (press) {
        if (hover_close) {
            picker_pop = false;
            return;
        }
        if (over_popup && !hover_refresh) {
            picker_is_dragging = true;
            picker_has_dragged = false;
            picker_drag_start_y = io_my;
            picker_drag_start_x = io_mx;
            picker_scroll_start = picker_scroll;
            picker_scroll_vel = 0.f;
            picker_last_touch_y = io_my;
        }
    }

    if (picker_is_dragging && down) {
        float dy = io_my - picker_last_touch_y;
        picker_last_touch_y = io_my;
        if (fabsf(io_my - picker_drag_start_y) > touch_slop || fabsf(io_mx - picker_drag_start_x) > touch_slop) {
            picker_has_dragged = true;
        }
        if (picker_has_dragged) {
            picker_scroll -= dy;
            picker_scroll_vel = picker_scroll_vel * 0.35f + (-dy) * 0.65f;
            if (picker_scroll < 0.f) picker_scroll = 0.f;
            if (picker_scroll > max_scroll) picker_scroll = max_scroll;
        }
    }

    if (!down) {
        if (fabsf(picker_scroll_vel) > 0.1f) {
            picker_scroll += picker_scroll_vel * (dt * 60.f);
            picker_scroll_vel *= powf(0.85f, dt * 60.f);
            if (picker_scroll < 0.f) { picker_scroll = 0.f; picker_scroll_vel = 0.f; }
            if (picker_scroll > max_scroll) { picker_scroll = max_scroll; picker_scroll_vel = 0.f; }
        } else {
            picker_scroll_vel = 0.f;
        }
    }

    if (tap && ImGui::GetFrameCount() > picker_open_frame + 1) {
        if (hover_close) {
            picker_pop = false;
            picker_is_dragging = false;
            picker_has_dragged = false;
            return;
        }
        if (hover_refresh && !picker_has_dragged) {
            triggerGalleryRefresh();
            picker_is_dragging = false;
            picker_has_dragged = false;
            return;
        }
        if (!over_popup && !picker_has_dragged) {
            picker_pop = false;
            picker_is_dragging = false;
            picker_has_dragged = false;
            return;
        }
        if (over_list && !picker_has_dragged) {
            float local_y = io_my - list_top + picker_scroll;
            float local_x = io_mx - (px + pad_x);
            if (local_y >= 0.f && local_x >= 0.f) {
                int row = (int)(local_y / row_step);
                int col = (int)(local_x / (card_w + gap));
                float in_row_y = local_y - (float)row * row_step;
                float in_col_x = local_x - (float)col * (card_w + gap);
                if (col >= 0 && col < cols && in_row_y <= card_h && in_col_x <= card_w) {
                    int tapped_k = row * cols + col;
                    if (tapped_k >= 0 && tapped_k < opts) {
                        if (picker_pop_st && picker_pop_st->i) {
                            *picker_pop_st->i = tapped_k;
                        }
                        if (picker_pop_st == &s_sets_skin_list[0]) {
                            actApplySelectedSkin();
                        }
                        picker_pop = false;
                        saveConfig();
                        picker_is_dragging = false;
                        picker_has_dragged = false;
                        return;
                    }
                }
            }
        }
    }

    if (!down) {
        picker_is_dragging = false;
        picker_has_dragged = false;
    }

    dl->PushClipRect(ImVec2(px + 8.f * sc, list_top), ImVec2(px + pw - 8.f * sc, list_bot), true);

    int cur_selected = (picker_pop_st && picker_pop_st->i) ? *picker_pop_st->i : -1;
    int first_vis_row = (row_step > 0.f) ? (int)floorf(picker_scroll / row_step) : 0;
    int last_vis_row  = (row_step > 0.f) ? (int)floorf((picker_scroll + list_h) / row_step) : (num_rows - 1);
    if (first_vis_row < 0) first_vis_row = 0;
    if (last_vis_row >= num_rows) last_vis_row = num_rows - 1;

    float cur_time = (float)ImGui::GetTime();
    float card_round = 12.f * sc;

    for (int r = first_vis_row; r <= last_vis_row; r++) {
        for (int c = 0; c < cols; c++) {
            int k = r * cols + c;
            if (k >= opts) break;

            float cx0 = px + pad_x + (float)c * (card_w + gap);
            float cy0 = list_top + (float)r * row_step - picker_scroll;
            float cx1 = cx0 + card_w;
            float cy1 = cy0 + card_h;
            if (cy1 < list_top || cy0 > list_bot) continue;

            bool sel = (cur_selected == k);
            dl->AddRectFilled(ImVec2(cx0, cy0), ImVec2(cx1, cy1), IM_COL32(22, 25, 34, 255), card_round);

            std::string prefabName;
            int skinIdx = 0;
            bool applyStance = true;
            bool canPhoto = resolvePhotoTargetForSetting(picker_pop_st, k, prefabName, skinIdx, applyStance);
            bool isLoading = false, isFailed = false;
            ImTextureID tex = canPhoto
                ? car_skin_previews::getOrRequestTexture(prefabName, skinIdx, applyStance, &isLoading, &isFailed)
                : nullptr;

            if (tex != nullptr) {
                dl->AddImageRounded(tex, ImVec2(cx0, cy0), ImVec2(cx1, cy1), ImVec2(0.f, 0.f), ImVec2(1.f, 1.f), IM_COL32_WHITE, card_round);
            } else {
                float pulse = 0.5f + 0.5f * sinf(cur_time * 3.5f + (float)k * 0.4f);
                ImU32 shim = isLoading ? IM_COL32(34, 40, 56, (int)(110 + 70 * pulse)) : IM_COL32(30, 33, 44, 180);
                dl->AddRectFilled(ImVec2(cx0 + 4.f * sc, cy0 + 4.f * sc), ImVec2(cx1 - 4.f * sc, cy1 - 4.f * sc), shim, 10.f * sc);
                if (watermark::iconFont) {
                    const char* phIcon = (picker_pop_st == &s_sets_skin_list[0]) ? fa::palette : fa::car;
                    ImVec2 isz = watermark::iconFont->CalcTextSizeA(22.f * sc, FLT_MAX, 0.f, phIcon);
                    dl->AddText(watermark::iconFont, 22.f * sc,
                        ImVec2(cx0 + (card_w - isz.x) * 0.5f, cy0 + (card_h - isz.y) * 0.42f),
                        isLoading ? IM_COL32(theme_ar, theme_ag, theme_ab, 200) : IM_COL32(140, 148, 168, 160), phIcon);
                }
                if (watermark::espFont && isLoading) {
                    const char* ltxt = "Загрузка...";
                    ImVec2 lsz = watermark::espFont->CalcTextSizeA(12.f * sc, FLT_MAX, 0.f, ltxt);
                    dl->AddText(watermark::espFont, 12.f * sc,
                        ImVec2(cx0 + (card_w - lsz.x) * 0.5f, cy0 + card_h * 0.56f),
                        IM_COL32(190, 200, 220, 190), ltxt);
                }
            }

            if (watermark::espFont) {
                char idxBuf[16];
                snprintf(idxBuf, sizeof(idxBuf), "#%d", k);
                ImVec2 isz = watermark::espFont->CalcTextSizeA(11.5f * sc, FLT_MAX, 0.f, idxBuf);
                float bx = cx0 + 8.f * sc;
                float by = cy0 + 8.f * sc;
                float bw = isz.x + 12.f * sc;
                float bh = 18.f * sc;
                dl->AddRectFilled(ImVec2(bx, by), ImVec2(bx + bw, by + bh), IM_COL32(10, 12, 18, 190), 6.f * sc);
                dl->AddText(watermark::espFont, 11.5f * sc, ImVec2(bx + 6.f * sc, by + (bh - isz.y) * 0.5f),
                    sel ? theme.accent : IM_COL32(215, 222, 235, 230), idxBuf);
            }

            if (sel && watermark::iconFont) {
                float cr = 11.f * sc;
                float ccx = cx1 - cr - 8.f * sc;
                float ccy = cy0 + cr + 8.f * sc;
                dl->AddCircleFilled(ImVec2(ccx, ccy), cr, theme.accent, 20);
                ImVec2 chk = watermark::iconFont->CalcTextSizeA(11.5f * sc, FLT_MAX, 0.f, fa::check);
                dl->AddText(watermark::iconFont, 11.5f * sc, ImVec2(ccx - chk.x * 0.5f, ccy - chk.y * 0.5f),
                    IM_COL32(12, 14, 18, 255), fa::check);
            }

            if (watermark::espFont && k < (int)picker_snapshot_ptrs.size() && picker_snapshot_ptrs[k]) {
                const char* titleTxt = picker_snapshot_ptrs[k];
                ImVec2 nsz = watermark::espFont->CalcTextSizeA(14.5f * sc, FLT_MAX, 0.f, titleTxt);
                float tx = cx0 + 10.f * sc;
                float ty = cy1 - nsz.y - 8.f * sc;
                dl->PushClipRect(ImVec2(cx0 + 8.f * sc, ty - 2.f * sc), ImVec2(cx1 - 8.f * sc, cy1 - 2.f * sc), true);
                dl->AddText(watermark::espFont, 14.5f * sc, ImVec2(tx + 1.2f * sc, ty + 1.2f * sc), IM_COL32(0, 0, 0, 210), titleTxt);
                dl->AddText(watermark::espFont, 14.5f * sc, ImVec2(tx, ty), sel ? theme.accent : IM_COL32(244, 247, 255, 250), titleTxt);
                dl->PopClipRect();
            }

            dl->AddRect(ImVec2(cx0, cy0), ImVec2(cx1, cy1),
                sel ? theme.accent : IM_COL32(255, 255, 255, 32),
                card_round, 0, sel ? 2.2f * sc : 1.0f * sc);
        }
    }

    int lookahead_row = last_vis_row + 1;
    if (lookahead_row < num_rows) {
        for (int c = 0; c < cols; c++) {
            int k = lookahead_row * cols + c;
            if (k >= opts) break;
            std::string prefabName;
            int skinIdx = 0;
            bool applyStance = true;
            if (resolvePhotoTargetForSetting(picker_pop_st, k, prefabName, skinIdx, applyStance)) {
                car_skin_previews::getOrRequestTexture(prefabName, skinIdx, applyStance);
            }
        }
    }

    dl->PopClipRect();

    if (max_scroll > 2.f * sc) {
        float sb_w = 4.f * sc;
        float sb_x = px + pw - sb_w - 5.f * sc;
        float sb_h = list_h * (list_h / total_h);
        if (sb_h < 24.f * sc) sb_h = 24.f * sc;
        float sb_y = list_top + (picker_scroll / max_scroll) * (list_h - sb_h);
        dl->AddRectFilled(ImVec2(sb_x, sb_y), ImVec2(sb_x + sb_w, sb_y + sb_h), IM_COL32(theme_ar, theme_ag, theme_ab, 150), 2.f * sc);
    }
}

static void picker_render(ImDrawList* dl, float mx, float my, float mw, float mh, float sc, bool press, bool tap, bool down, float io_mx, float io_my) {
    if (!picker_pop || !picker_pop_st) return;

    if (isPhotoGallerySetting(picker_pop_st)) {
        picker_render_photo_gallery(dl, sc, press, tap, down, io_mx, io_my);
        return;
    }

    ThemeColors theme = get_current_theme();
    int theme_ar = (theme.accent >> 0) & 0xFF;
    int theme_ag = (theme.accent >> 8) & 0xFF;
    int theme_ab = (theme.accent >> 16) & 0xFF;

    ImGuiIO& io = ImGui::GetIO();
    float sw = io.DisplaySize.x;
    float sh = io.DisplaySize.y;

    float pw = 540.f * sc;
    float ph = 480.f * sc;
    if (pw > sw - 24.f * sc) pw = sw - 24.f * sc;
    if (ph > sh - 24.f * sc) ph = sh - 24.f * sc;

    float px = (sw - pw) * 0.5f;
    float py = (sh - ph) * 0.5f;

    float hdr_h = 50.f * sc;
    ImU32 pvAcc  = podval_ui::activeAccentCol(theme, 1.0f);
    theme_ar = (pvAcc >> 0) & 0xFF; theme_ag = (pvAcc >> 8) & 0xFF; theme_ab = (pvAcc >> 16) & 0xFF;

    dl->AddRectFilled(ImVec2(0, 0), ImVec2(sw, sh), IM_COL32(0, 0, 0, 92));
    podval_ui::drawSurface(dl, px, py, pw, ph, 22.f * sc, 1.0f, sc,  false,  false);
    dl->AddLine(ImVec2(px + 14.f * sc, py + hdr_h), ImVec2(px + pw - 14.f * sc, py + hdr_h), IM_COL32(255, 255, 255, 26), 1.f);

    if (watermark::espFont && picker_title_str) {
        podval_ui::drawTextEx(dl, watermark::espFont, 17.5f * sc, ImVec2(px + 18.f * sc, py + (hdr_h - 17.5f * sc) * 0.5f), podval_ui::kWhite, picker_title_str, true);
    }

    float cb_sz = 32.f * sc;
    float cb_x = px + pw - cb_sz - 10.f * sc;
    float cb_y = py + (hdr_h - cb_sz) * 0.5f;
    bool hover_close = inside(io_mx, io_my, cb_x, cb_y, cb_x + cb_sz, cb_y + cb_sz);
    podval_ui::drawCloseBtn(dl, cb_x, cb_y, cb_sz, hover_close, 1.0f, sc);

    float item_h = 44.f * sc;
    float list_top = py + hdr_h + 6.f * sc;
    float list_bot = py + ph - 8.f * sc;
    float list_h = list_bot - list_top;

    int opts = picker_snapshot_opts;
    float total_h = opts * item_h;
    float max_scroll = total_h - list_h;
    if (max_scroll < 0.f) max_scroll = 0.f;

    bool over_list = inside(io_mx, io_my, px, list_top, px + pw, list_bot);
    bool over_popup = inside(io_mx, io_my, px, py, px + pw, py + ph);

    float dt = io.DeltaTime > 0.f && io.DeltaTime < 0.1f ? io.DeltaTime : 0.016f;
    float touch_slop = 16.f * sc;

    if (press) {
        if (hover_close) {
            picker_pop = false;
            return;
        }
        if (over_popup) {
            picker_is_dragging = true;
            picker_has_dragged = false;
            picker_drag_start_y = io_my;
            picker_drag_start_x = io_mx;
            picker_scroll_start = picker_scroll;
            picker_scroll_vel = 0.f;
            picker_last_touch_y = io_my;
        }
    }

    if (picker_is_dragging && down) {
        float dy = io_my - picker_last_touch_y;
        picker_last_touch_y = io_my;

        float total_move_y = fabsf(io_my - picker_drag_start_y);
        float total_move_x = fabsf(io_mx - picker_drag_start_x);

        if (total_move_y > touch_slop || total_move_x > touch_slop) {
            picker_has_dragged = true;
        }

        if (picker_has_dragged) {
            picker_scroll -= dy;
            picker_scroll_vel = picker_scroll_vel * 0.35f + (-dy) * 0.65f;
            if (picker_scroll < 0.f) picker_scroll = 0.f;
            if (picker_scroll > max_scroll) picker_scroll = max_scroll;
        }
    }

    if (!down) {
        if (fabsf(picker_scroll_vel) > 0.1f) {
            picker_scroll += picker_scroll_vel * (dt * 60.f);
            picker_scroll_vel *= powf(0.85f, dt * 60.f);
            if (picker_scroll < 0.f) { picker_scroll = 0.f; picker_scroll_vel = 0.f; }
            if (picker_scroll > max_scroll) { picker_scroll = max_scroll; picker_scroll_vel = 0.f; }
        } else {
            picker_scroll_vel = 0.f;
        }
    }

    if (tap && ImGui::GetFrameCount() > picker_open_frame + 1) {
        if (hover_close) {
            picker_pop = false;
            picker_is_dragging = false;
            picker_has_dragged = false;
            return;
        }

        if (!over_popup && !picker_has_dragged) {
            picker_pop = false;
            picker_is_dragging = false;
            picker_has_dragged = false;
            return;
        }

        if (over_list && !picker_has_dragged) {
            float local_y = io_my - list_top + picker_scroll;
            int tapped_k = (int)(local_y / item_h);
            if (tapped_k >= 0 && tapped_k < opts) {
                if (picker_pop_st && picker_pop_st->i) {
                    *picker_pop_st->i = tapped_k;
                }
                if ((picker_pop_st == &s_sets_ram[0] || picker_pop_st == &s_sets_phantom_ram[0] || picker_pop_st == &s_sets_tire_puncture[0]) && tapped_k < ram_player_count) {
                    s_last_selected_ram_viewid = ram_player_viewids[tapped_k];
                }
                if (picker_pop_st == &s_sets_coin[0] && tapped_k < coin_player_count) {
                    s_last_selected_viewid = coin_player_viewids[tapped_k];
                }
                if (picker_pop_st == &s_sets_custom_music[2]) {
                    if (g_mp3_picker_has_real_files) {
                        std::lock_guard<std::mutex> lock(music_mod::g_mp3_mutex);
                        if (tapped_k >= 0 && tapped_k < (int)music_mod::g_mp3_list.size()) {
                            opt_custom_music_path = music_mod::g_mp3_list[tapped_k].source;
                            opt_custom_music_name = music_mod::g_mp3_list[tapped_k].displayName;
                            opt_custom_music = true;
                            g_custom_music_reload_req = true;
                        }
                    } else {
                        music_mod::openSystemMp3Picker();
                    }
                }
                picker_pop = false;
                saveConfig();
                picker_is_dragging = false;
                picker_has_dragged = false;
                return;
            }
        }
    }

    if (!down) {
        picker_is_dragging = false;
        picker_has_dragged = false;
    }

    dl->PushClipRect(ImVec2(px + 8.f * sc, list_top), ImVec2(px + pw - 8.f * sc, list_bot), true);

    int cur_selected = (picker_pop_st && picker_pop_st->i) ? *picker_pop_st->i : -1;

    for (int k = 0; k < opts; k++) {
        float iy = list_top + (k * item_h) - picker_scroll;
        if (iy + item_h < list_top || iy > list_bot) continue;

        bool sel = (cur_selected == k);
        ImU32 bg = sel ? IM_COL32(theme_ar, theme_ag, theme_ab, 30) : IM_COL32(255, 255, 255, 10);
        dl->AddRectFilled(ImVec2(px + 12.f * sc, iy), ImVec2(px + pw - 12.f * sc, iy + item_h - 4.f * sc), bg, 10.f * sc);
        dl->AddRect(ImVec2(px + 12.f * sc, iy), ImVec2(px + pw - 12.f * sc, iy + item_h - 4.f * sc),
                    sel ? IM_COL32(theme_ar, theme_ag, theme_ab, 90) : IM_COL32(255, 255, 255, 18), 10.f * sc, 0, 1.0f);

        if (watermark::espFont && k < (int)picker_snapshot_ptrs.size() && picker_snapshot_ptrs[k]) {
            dl->PushClipRect(ImVec2(px + 20.f * sc, iy), ImVec2(px + pw - (sel ? 45.f : 20.f) * sc, iy + item_h - 4.f * sc), true);
            podval_ui::drawTextEx(dl, watermark::espFont, 16.f * sc, ImVec2(px + 22.f * sc, iy + 9.f * sc), sel ? podval_ui::kWhite : podval_ui::kText, picker_snapshot_ptrs[k], sel);
            dl->PopClipRect();
        }

        if (sel) {
            ImVec2 dotC(px + pw - 28.f * sc, iy + (item_h - 4.f * sc) * 0.5f);
            dl->AddCircleFilled(dotC, 5.f * sc, IM_COL32(theme_ar, theme_ag, theme_ab, 55), 14);
            dl->AddCircleFilled(dotC, 2.8f * sc, pvAcc, 14);
        }
    }

    dl->PopClipRect();

    if (max_scroll > 2.f * sc) {
        float sb_w = 4.f * sc;
        float sb_x = px + pw - sb_w - 4.f * sc;
        float sb_h = list_h * (list_h / total_h);
        if (sb_h < 24.f * sc) sb_h = 24.f * sc;
        float sb_y = list_top + (picker_scroll / max_scroll) * (list_h - sb_h);
        dl->AddRectFilled(ImVec2(sb_x, sb_y), ImVec2(sb_x + sb_w, sb_y + sb_h), IM_COL32(theme_ar, theme_ag, theme_ab, 140), 2.f * sc);
    }
}

static void pump_render(ImDrawList* dl, float sc, bool press, bool tap, bool down, float io_mx, float io_my) {
    if (!pump_pop) return;

    ThemeColors theme = get_current_theme();
    int theme_ar = (theme.accent >> 0) & 0xFF;
    int theme_ag = (theme.accent >> 8) & 0xFF;
    int theme_ab = (theme.accent >> 16) & 0xFF;

    ImGuiIO& io = ImGui::GetIO();
    float sw = io.DisplaySize.x;
    float sh = io.DisplaySize.y;

    float pw = 480.f * sc;
    float ph = (opt_unlock_pump_combine ? 344.f : 448.f) * sc;
    if (pw > sw - 24.f * sc) pw = sw - 24.f * sc;
    if (ph > sh - 24.f * sc) ph = sh - 24.f * sc;

    float px = (sw - pw) * 0.5f;
    float py = (sh - ph) * 0.5f;

    float hdr_h = 48.f * sc;
    ImU32 pvAcc  = podval_ui::activeAccentCol(theme, 1.0f);
    ImU32 pvKnob = podval_ui::accentKnobCol(theme, 1.0f);
    theme_ar = (pvAcc >> 0) & 0xFF; theme_ag = (pvAcc >> 8) & 0xFF; theme_ab = (pvAcc >> 16) & 0xFF;

    dl->AddRectFilled(ImVec2(0, 0), ImVec2(sw, sh), IM_COL32(0, 0, 0, 92));
    podval_ui::drawSurface(dl, px, py, pw, ph, 22.f * sc, 1.0f, sc,  false,  false);
    dl->AddLine(ImVec2(px + 14.f * sc, py + hdr_h), ImVec2(px + pw - 14.f * sc, py + hdr_h), IM_COL32(255, 255, 255, 26), 1.f);

    if (watermark::espFont) {
        podval_ui::drawTextEx(dl, watermark::espFont, 17.5f * sc, ImVec2(px + 18.f * sc, py + (hdr_h - 17.5f * sc) * 0.5f), podval_ui::kWhite, "Уровень прокачки авто", true);
    }

    float cb_sz = 32.f * sc;
    float cb_x = px + pw - cb_sz - 10.f * sc;
    float cb_y = py + (hdr_h - cb_sz) * 0.5f;
    bool hover_close = inside(io_mx, io_my, cb_x, cb_y, cb_x + cb_sz, cb_y + cb_sz);
    podval_ui::drawCloseBtn(dl, cb_x, cb_y, cb_sz, hover_close, 1.0f, sc);

    opt_unlock_pump_level  = clampPumpLvl(opt_unlock_pump_level);
    opt_unlock_pump_engine = clampPumpLvl(opt_unlock_pump_engine);
    opt_unlock_pump_brake  = clampPumpLvl(opt_unlock_pump_brake);
    opt_unlock_pump_handle = clampPumpLvl(opt_unlock_pump_handle);

    float tog_x = px + 20.f * sc;
    float tog_y = py + hdr_h + 12.f * sc;
    float tog_w = pw - 40.f * sc;
    float tog_h = 36.f * sc;
    bool hover_tog = inside(io_mx, io_my, tog_x, tog_y, tog_x + tog_w, tog_y + tog_h);
    dl->AddRectFilled(ImVec2(tog_x, tog_y), ImVec2(tog_x + tog_w, tog_y + tog_h),
        hover_tog ? IM_COL32(255, 255, 255, 20) : IM_COL32(255, 255, 255, 11), 10.f * sc);
    dl->AddRect(ImVec2(tog_x, tog_y), ImVec2(tog_x + tog_w, tog_y + tog_h),
        IM_COL32(255, 255, 255, opt_unlock_pump_combine ? 54 : 24), 10.f * sc, 0, 1.f);
    if (watermark::espFont) {
        const char* togLbl = "Объединить";
        ImVec2 tsz = watermark::espFont->CalcTextSizeA(14.f * sc, FLT_MAX, 0.f, togLbl);
        podval_ui::drawTextEx(dl, watermark::espFont, 14.f * sc, ImVec2(tog_x + 12.f * sc, tog_y + (tog_h - tsz.y) * 0.5f), podval_ui::kText, togLbl, false);
    }
    float sw_w = 37.f * sc, sw_h = 20.f * sc;
    podval_ui::drawPodvalToggle(dl, tog_x + tog_w - sw_w - 10.f * sc, tog_y + (tog_h - sw_h) * 0.5f,
                                sw_w, sw_h, opt_unlock_pump_combine ? 1.f : 0.f, 1.f, pvAcc, pvKnob);
    if (tap && hover_tog) {
        opt_unlock_pump_combine = !opt_unlock_pump_combine;
        ui_sound::toggle(opt_unlock_pump_combine);
        pump_dragging_idx = -1;
        saveConfig();
    }

    auto drawSliderRow = [&](int idx, float row_y, float step_sz, int* targetVal) {
        float minus_x = px + 20.f * sc;
        float plus_x = px + pw - 20.f * sc - step_sz;
        float track_x1 = minus_x + step_sz + 14.f * sc;
        float track_x2 = plus_x - 14.f * sc;
        float track_w = track_x2 - track_x1;
        float track_h = 7.f * sc;
        float track_cy = row_y + step_sz * 0.5f;

        auto drawStepBtn = [&](float bx, const char* lbl) -> bool {
            bool hov = inside(io_mx, io_my, bx, row_y, bx + step_sz, row_y + step_sz);
            dl->AddRectFilled(ImVec2(bx, row_y), ImVec2(bx + step_sz, row_y + step_sz),
                hov ? IM_COL32(theme_ar, theme_ag, theme_ab, 90) : IM_COL32(255, 255, 255, 16), 8.f * sc);
            dl->AddRect(ImVec2(bx, row_y), ImVec2(bx + step_sz, row_y + step_sz),
                IM_COL32(theme_ar, theme_ag, theme_ab, 100), 8.f * sc, 0, 1.f);
            if (watermark::espFont) {
                ImVec2 lsz = watermark::espFont->CalcTextSizeA(17.f * sc, FLT_MAX, 0.f, lbl);
                dl->AddText(watermark::espFont, 17.f * sc, ImVec2(bx + (step_sz - lsz.x) * 0.5f, row_y + (step_sz - lsz.y) * 0.5f),
                    IM_COL32(245, 248, 255, 255), lbl);
            }
            return tap && hov;
        };

        if (drawStepBtn(minus_x, "-")) {
            if (*targetVal > 1) {
                (*targetVal)--;
                ui_sound::sliderTick((float)(*targetVal - 1) / 99.0f, true);
            }
            saveConfig();
        }
        if (drawStepBtn(plus_x, "+")) {
            if (*targetVal < 100) {
                (*targetVal)++;
                ui_sound::sliderTick((float)(*targetVal - 1) / 99.0f, true);
            }
            saveConfig();
        }

        if (press && inside(io_mx, io_my, track_x1 - 12.f * sc, row_y - 5.f * sc, track_x2 + 12.f * sc, row_y + step_sz + 5.f * sc)) {
            pump_dragging_idx = idx;
            ui_sound::resetSliderTrack();
        }
        if (pump_dragging_idx == idx && down && track_w > 1.f) {
            int prevVal = *targetVal;
            float t = (io_mx - track_x1) / track_w;
            if (t < 0.f) t = 0.f;
            if (t > 1.f) t = 1.f;
            int nv = 1 + (int)roundf(t * 99.0f);
            *targetVal = nv;
            if (nv != prevVal) {
                ui_sound::sliderTick((float)(nv - 1) / 99.0f);
            }
        }

        float t = (float)(*targetVal - 1) / 99.0f;
        float knob_x = track_x1 + t * track_w;
        dl->AddRectFilled(ImVec2(track_x1, track_cy - track_h * 0.5f), ImVec2(track_x2, track_cy + track_h * 0.5f), IM_COL32(255, 255, 255, 24), 4.f * sc);
        dl->AddRectFilled(ImVec2(track_x1, track_cy - track_h * 0.5f), ImVec2(knob_x, track_cy + track_h * 0.5f), theme.accent, 4.f * sc);
        float kr = (step_sz >= 34.f * sc) ? (11.f * sc) : (9.5f * sc);
        dl->AddCircleFilled(ImVec2(knob_x, track_cy), kr, IM_COL32(255, 255, 255, 255), 16);
        dl->AddCircle(ImVec2(knob_x, track_cy), kr, theme.accent, 16, 2.2f * sc);
    };

    if (!down && pump_dragging_idx != -1) {
        pump_dragging_idx = -1;
        saveConfig();
    }

    float pill_y = 0.f;
    if (opt_unlock_pump_combine) {
        char valBuf[32];
        snprintf(valBuf, sizeof(valBuf), "%d / 20", opt_unlock_pump_level);
        if (watermark::espFont) {
            ImVec2 vsz = watermark::espFont->CalcTextSizeA(28.f * sc, FLT_MAX, 0.f, valBuf);
            dl->AddText(watermark::espFont, 28.f * sc, ImVec2(px + (pw - vsz.x) * 0.5f, tog_y + tog_h + 12.f * sc), theme.accent, valBuf);
            const char* subTxt = "Скорость • Торможение • Управление";
            ImVec2 ssz = watermark::espFont->CalcTextSizeA(12.5f * sc, FLT_MAX, 0.f, subTxt);
            dl->AddText(watermark::espFont, 12.5f * sc, ImVec2(px + (pw - ssz.x) * 0.5f, tog_y + tog_h + 46.f * sc), theme.subText, subTxt);
        }
        float row_y = tog_y + tog_h + 74.f * sc;
        float step_sz = 36.f * sc;
        drawSliderRow(0, row_y, step_sz, &opt_unlock_pump_level);
        pill_y = row_y + step_sz + 18.f * sc;
    } else {
        struct PumpItem { const char* title; int* ptr; int idx; };
        PumpItem items[3] = {
            { "Скорость",   &opt_unlock_pump_engine, 1 },
            { "Торможение", &opt_unlock_pump_brake,  2 },
            { "Управление", &opt_unlock_pump_handle, 3 }
        };
        float sec_y = tog_y + tog_h + 12.f * sc;
        float step_sz = 30.f * sc;
        for (int i = 0; i < 3; i++) {
            char vbuf[24];
            snprintf(vbuf, sizeof(vbuf), "%d / 20", *items[i].ptr);
            if (watermark::espFont) {
                dl->AddText(watermark::espFont, 14.f * sc, ImVec2(px + 22.f * sc, sec_y), IM_COL32(235, 240, 248, 255), items[i].title);
                ImVec2 vsz = watermark::espFont->CalcTextSizeA(14.f * sc, FLT_MAX, 0.f, vbuf);
                dl->AddText(watermark::espFont, 14.f * sc, ImVec2(px + pw - 22.f * sc - vsz.x, sec_y), theme.accent, vbuf);
            }
            drawSliderRow(items[i].idx, sec_y + 22.f * sc, step_sz, items[i].ptr);
            sec_y += 66.f * sc;
        }
        pill_y = sec_y + 6.f * sc;
    }

    const int presets[4] = { 1, 20, 50, 100 };
    const char* presetLabels[4] = { "1/20", "20/20", "50/20", "100/20" };
    float pill_gap = 10.f * sc;
    float pill_w = (pw - 40.f * sc - pill_gap * 3.f) * 0.25f;
    float pill_h = 32.f * sc;
    for (int i = 0; i < 4; i++) {
        float bx = px + 20.f * sc + i * (pill_w + pill_gap);
        bool active = opt_unlock_pump_combine
            ? (opt_unlock_pump_level == presets[i])
            : (opt_unlock_pump_engine == presets[i] && opt_unlock_pump_brake == presets[i] && opt_unlock_pump_handle == presets[i]);
        bool pHov = inside(io_mx, io_my, bx, pill_y, bx + pill_w, pill_y + pill_h);
        podval_ui::drawButton(dl, watermark::espFont, bx, pill_y, pill_w, pill_h, 8.f * sc, presetLabels[i], 13.5f * sc, active, pHov, 1.0f, pvAcc, pvKnob);
        if (tap && inside(io_mx, io_my, bx, pill_y, bx + pill_w, pill_y + pill_h)) {
            if (opt_unlock_pump_combine) {
                opt_unlock_pump_level = presets[i];
            } else {
                opt_unlock_pump_engine = presets[i];
                opt_unlock_pump_brake  = presets[i];
                opt_unlock_pump_handle = presets[i];
            }
            ui_sound::sliderTick((float)(presets[i] - 1) / 99.0f, true);
            saveConfig();
        }
    }

    float done_w = pw - 40.f * sc;
    float done_h = 38.f * sc;
    float done_x = px + 20.f * sc;
    float done_y = py + ph - done_h - 14.f * sc;
    bool hover_done = inside(io_mx, io_my, done_x, done_y, done_x + done_w, done_y + done_h);
    podval_ui::drawButton(dl, watermark::espFont, done_x, done_y, done_w, done_h, 10.f * sc, "Готово", 15.f * sc, true, hover_done, 1.0f, pvAcc, pvKnob);

    bool over_popup = inside(io_mx, io_my, px, py, px + pw, py + ph);
    if ((press && hover_close) || (tap && (hover_done || !over_popup))) {
        if (tap && hover_done) ui_sound::ok();
        else ui_sound::close();
        pump_pop = false;
        pump_dragging_idx = -1;
        saveConfig();
    }
}

static void confirm_render(ImDrawList* dl, float mx, float my, float mw, float mh, float sc, bool tap, float io_mx, float io_my) {
    if (!confirm_pop) return;
    ThemeColors theme = get_current_theme();

    float pw = 360.f * sc;
    float ph = 170.f * sc;
    float px = mx + (mw - pw) * 0.5f;
    float py = my + (mh - ph) * 0.5f;

    podval_ui::drawSurface(dl, px, py, pw, ph, 20.f * sc, 1.0f, sc,  false,  false);

    if (watermark::espFont && confirm_title) {
        podval_ui::drawTextCentered(dl, watermark::espFont, 18.5f * sc, ImVec2(px + pw * 0.5f, py + 32.f * sc), podval_ui::kWhite, confirm_title, true);
    }

    if (watermark::espFont) {
        podval_ui::drawTextCentered(dl, watermark::espFont, 14.f * sc, ImVec2(px + pw * 0.5f, py + 66.f * sc), podval_ui::kGrey, "Вы уверены, что хотите выполнить?", false);
    }

    float btn_w = 120.f * sc;
    float btn_h = 36.f * sc;
    float btn_y = py + ph - btn_h - 18.f * sc;
    float btn_gap = 24.f * sc;
    float bx1 = px + (pw - btn_w * 2.f - btn_gap) * 0.5f;
    float bx2 = bx1 + btn_w + btn_gap;

    ImU32 pvAcc  = podval_ui::activeAccentCol(theme, 1.0f);
    ImU32 pvKnob = podval_ui::accentKnobCol(theme, 1.0f);
    bool hovYes = inside(io_mx, io_my, bx1, btn_y, bx1 + btn_w, btn_y + btn_h);
    bool hovNo  = inside(io_mx, io_my, bx2, btn_y, bx2 + btn_w, btn_y + btn_h);
    podval_ui::drawButton(dl, watermark::espFont, bx1, btn_y, btn_w, btn_h, 9.f * sc, "Да",     15.5f * sc, true,  hovYes, 1.0f, pvAcc, pvKnob);
    podval_ui::drawButton(dl, watermark::espFont, bx2, btn_y, btn_w, btn_h, 9.f * sc, "Отмена", 14.5f * sc, false, hovNo,  1.0f, pvAcc, pvKnob);

    if (tap && ImGui::GetFrameCount() > confirm_open_frame + 2) {
        if (inside(io_mx, io_my, bx1, btn_y, bx1 + btn_w, btn_y + btn_h)) {
            if (confirm_action_fn) confirm_action_fn();
            confirm_pop = false;
        } else if (inside(io_mx, io_my, bx2, btn_y, bx2 + btn_w, btn_y + btn_h)) {
            confirm_pop = false;
        } else if (!inside(io_mx, io_my, px, py, px + pw, py + ph)) {
            confirm_pop = false;
        }
    }
}

static void version_dialog_render(ImDrawList* dl, float sw, float sh, float sc, bool tap, float io_mx, float io_my) {
    if (!g_show_version_dialog && auth_guard::getVersionMode() != 0) return;
    ThemeColors theme = get_current_theme();
    ImU32 pvAcc  = podval_ui::activeAccentCol(theme, 1.0f);
    ImU32 pvKnob = podval_ui::accentKnobCol(theme, 1.0f);

    dl->AddRectFilled(ImVec2(0, 0), ImVec2(sw, sh), IM_COL32(0, 0, 0, 95));

    float dw = 560.f * sc;
    float dh = 430.f * sc;
    float bridge_w = 14.f * sc;
    float tw = 324.f * sc;
    float max_total = sw - 16.f * sc;
    if (dw + bridge_w + tw > max_total && max_total > 420.f * sc) {
        float kFit = (max_total - bridge_w) / (dw + tw);
        dw *= kFit;
        tw *= kFit;
    }

    float k_dw = 530.f * sc;
    float k_dh = 320.f * sc;
    float k_dx = (sw - k_dw) * 0.5f;
    float k_dy = (sh - k_dh) * 0.5f;
    float k_btn_w = 190.f * sc;
    float k_btn_h = 40.f * sc;
    float k_gap = 20.f * sc;
    float k_b2_x = k_dx + (k_dw - k_btn_w * 2.f - k_gap) * 0.5f + k_btn_w + k_gap;
    float k_btn_y = k_dy + k_dh - k_btn_h - 20.f * sc;

    float card_w_pre = (dw - 54.f * sc) * 0.5f;
    float card_h_pre = 210.f * sc;
    float gap_pre = 18.f * sc;
    float btn_w_pre = (k_btn_w <= card_w_pre - 12.f * sc) ? k_btn_w : (card_w_pre - 36.f * sc);
    float bx2_rel = (dw - card_w_pre * 2.f - gap_pre) * 0.5f + card_w_pre + gap_pre + (card_w_pre - btn_w_pre) * 0.5f;
    float by2_rel = 102.f * sc + card_h_pre - k_btn_h - 18.f * sc;

    float dx = k_b2_x - bx2_rel;
    float dy = k_btn_y - by2_rel;
    if (dx < 8.f * sc) dx = 8.f * sc;
    if (dx + dw + bridge_w + tw > sw - 8.f * sc) dx = sw - (dw + bridge_w + tw) - 8.f * sc;
    if (dy < 8.f * sc) dy = 8.f * sc;
    if (dy + dh > sh - 8.f * sc) dy = sh - dh - 8.f * sc;
    float tx = dx + dw + bridge_w;
    float ty = dy;

    podval_ui::drawSurface(dl, dx, dy, dw, dh, 24.f * sc, 1.0f, sc,  false,  false);

    dl->AddRectFilled(ImVec2(dx + (dw - 40.f * sc) * 0.5f, dy + 8.f * sc),
                      ImVec2(dx + (dw + 40.f * sc) * 0.5f, dy + 12.f * sc), IM_COL32(255, 255, 255, 76), 2.f * sc);

    if (watermark::espFont) {
        const char* dlg_title = OBF_STR("Выберите версию ElementMOD");
        podval_ui::drawTextCentered(dl, watermark::espFont, 24.f * sc, ImVec2(dx + dw * 0.5f, dy + 38.f * sc), podval_ui::kWhite, dlg_title, true);
        podval_ui::drawTextCentered(dl, watermark::espFont, 14.5f * sc, ImVec2(dx + dw * 0.5f, dy + 68.f * sc), podval_ui::kGrey, "Какую версию мода вы желаете использовать?", false);
    }

    float card_w = (dw - 54.f * sc) * 0.5f;
    float card_h = 210.f * sc;
    float card_y = dy + 102.f * sc;
    float gap = 18.f * sc;
    float cx1 = dx + (dw - card_w * 2.f - gap) * 0.5f;
    float cx2 = cx1 + card_w + gap;

    float btn_w = btn_w_pre;
    float btn_h = k_btn_h;

    podval_ui::drawInnerCard(dl, cx1, card_y, card_w, card_h, 16.f * sc, false, false, 0.f, 1.0f, pvAcc);
    if (watermark::espFont) {
        podval_ui::drawTextCentered(dl, watermark::espFont, 20.f * sc, ImVec2(cx1 + card_w * 0.5f, card_y + 30.f * sc), podval_ui::kWhite, OBF_STR("Бесплатная"), true);
        podval_ui::drawTextCentered(dl, watermark::espFont, 14.f * sc, ImVec2(cx1 + card_w * 0.5f, card_y + 68.f * sc), podval_ui::kGrey, "Базовый функционал", false);
        podval_ui::drawTextCentered(dl, watermark::espFont, 14.f * sc, ImVec2(cx1 + card_w * 0.5f, card_y + 92.f * sc), podval_ui::kGrey, "Без ввода ключа", false);
    }
    float bx1 = cx1 + (card_w - btn_w) * 0.5f;
    float by1 = card_y + card_h - btn_h - 18.f * sc;
    bool hovFree = inside(io_mx, io_my, bx1, by1, bx1 + btn_w, by1 + btn_h);
    podval_ui::drawButton(dl, watermark::espFont, bx1, by1, btn_w, btn_h, 10.f * sc, OBF_STR("Выбрать Free"), 15.5f * sc, false, hovFree, 1.0f, pvAcc, pvKnob);

    podval_ui::drawInnerCard(dl, cx2, card_y, card_w, card_h, 16.f * sc, true, false, 0.f, 1.0f, pvAcc);
    if (watermark::espFont) {
        const char* pro_title_txt = OBF_STR("Платная (PRO)");
        podval_ui::drawTextCentered(dl, watermark::espFont, 20.f * sc, ImVec2(cx2 + card_w * 0.5f, card_y + 30.f * sc), podval_ui::kWhite, pro_title_txt, true);
        podval_ui::drawTextCentered(dl, watermark::espFont, 14.f * sc, ImVec2(cx2 + card_w * 0.5f, card_y + 68.f * sc), podval_ui::kGrey, "Полный доступ к читам", false);
        podval_ui::drawTextCentered(dl, watermark::espFont, 14.f * sc, ImVec2(cx2 + card_w * 0.5f, card_y + 92.f * sc), podval_ui::kGrey, "Скинченджер & Админка", false);
    }
    float bx2 = cx2 + (card_w - btn_w) * 0.5f;
    float by2 = card_y + card_h - btn_h - 18.f * sc;
    bool hovPro = inside(io_mx, io_my, bx2, by2, bx2 + btn_w, by2 + btn_h);
    podval_ui::drawButton(dl, watermark::espFont, bx2, by2, btn_w, btn_h, 10.f * sc, OBF_STR("Войти по ключу"), 15.5f * sc, true, hovPro, 1.0f, pvAcc, pvKnob);

    float tb_w = 430.f * sc;
    float tb_h = 42.f * sc;
    float tb_x = dx + (dw - tb_w) * 0.5f;
    float tb_y = dy + 344.f * sc;
    bool hovTok = inside(io_mx, io_my, tb_x, tb_y, tb_x + tb_w, tb_y + tb_h);
    podval_ui::drawButton(dl, watermark::espFont, tb_x, tb_y, tb_w, tb_h, 11.f * sc, "Войти по токену аккаунта", 15.f * sc, false, hovTok, 1.0f, pvAcc, pvKnob);

    static int s_tariff_tab = 0;
    bool is_pp_tab = (s_tariff_tab == 1);

    float side_round = 24.f * sc;
    podval_ui::drawSurface(dl, tx, ty, tw, dh, side_round, 1.0f, sc,  false,  false);

    float thdr_h = 54.f * sc;
    dl->AddLine(ImVec2(tx + 14.f * sc, ty + thdr_h), ImVec2(tx + tw - 14.f * sc, ty + thdr_h), IM_COL32(255, 255, 255, 24), 1.f);

    if (watermark::iconFont) {
        dl->AddText(watermark::iconFont, 16.f * sc, ImVec2(tx + 14.f * sc, ty + 16.f * sc), podval_ui::kWhite, fa::crown);
    }
    if (watermark::espFont) {
        float htx = tx + (watermark::iconFont ? 36.f : 14.f) * sc;
        podval_ui::drawTextEx(dl, watermark::espFont, 15.f * sc, ImVec2(htx, ty + 11.f * sc), podval_ui::kWhite,
                              is_pp_tab ? OBF_STR("ТАРИФЫ PRO+") : OBF_STR("ТАРИФЫ PRO"), true);
        const char* tg_label = OBF_STR("TG: @matveu_zov");
        auth_guard::verifyAuthorTg(tg_label);
        dl->AddText(watermark::espFont, 11.f * sc, ImVec2(htx, ty + 31.f * sc), podval_ui::kGrey, tg_label);

        const char* st_badge = is_pp_tab ? "МОДЫ" : "BASE";
        ImVec2 bsz = watermark::espFont->CalcTextSizeA(9.5f * sc, FLT_MAX, 0.f, st_badge);
        float sbw = bsz.x + 12.f * sc, sbh = 18.f * sc;
        float sbx = tx + tw - 14.f * sc - sbw, sby = ty + 18.f * sc;
        dl->AddRectFilled(ImVec2(sbx, sby), ImVec2(sbx + sbw, sby + sbh), is_pp_tab ? pvAcc : IM_COL32(255, 255, 255, 22), 5.f * sc);
        if (!is_pp_tab) dl->AddRect(ImVec2(sbx, sby), ImVec2(sbx + sbw, sby + sbh), IM_COL32(255, 255, 255, 68), 5.f * sc, 0, 1.f);
        podval_ui::drawTextCentered(dl, watermark::espFont, 9.5f * sc, ImVec2(sbx + sbw * 0.5f, sby + sbh * 0.5f),
                                    is_pp_tab ? pvKnob : podval_ui::kWhite, st_badge, true);
    }

    float tcard_x = tx + 12.f * sc;
    float tcard_w = tw - 24.f * sc;

    float seg_y = ty + thdr_h + 8.f * sc;
    float seg_h = 28.f * sc;
    float seg_gap = 4.f * sc;
    float seg_w = (tcard_w - seg_gap - 6.f * sc) * 0.5f;
    float seg_x0 = tcard_x + 3.f * sc;
    float seg_x1 = seg_x0 + seg_w + seg_gap;
    dl->AddRectFilled(ImVec2(tcard_x, seg_y), ImVec2(tcard_x + tcard_w, seg_y + seg_h), IM_COL32(255, 255, 255, 16), 9.f * sc);
    dl->AddRect(ImVec2(tcard_x, seg_y), ImVec2(tcard_x + tcard_w, seg_y + seg_h), IM_COL32(255, 255, 255, 32), 9.f * sc, 0, 1.f);
    bool hov_seg0 = inside(io_mx, io_my, tcard_x, seg_y, seg_x0 + seg_w + seg_gap * 0.5f, seg_y + seg_h);
    bool hov_seg1 = inside(io_mx, io_my, seg_x1 - seg_gap * 0.5f, seg_y, tcard_x + tcard_w, seg_y + seg_h);
    if (!is_pp_tab) {
        dl->AddRectFilled(ImVec2(seg_x0, seg_y + 3.f * sc), ImVec2(seg_x0 + seg_w, seg_y + seg_h - 3.f * sc), pvAcc, 7.f * sc);
    } else {
        dl->AddRectFilled(ImVec2(seg_x1, seg_y + 3.f * sc), ImVec2(seg_x1 + seg_w, seg_y + seg_h - 3.f * sc), pvAcc, 7.f * sc);
    }
    if (watermark::espFont) {
        podval_ui::drawTextCentered(dl, watermark::espFont, 11.5f * sc, ImVec2(seg_x0 + seg_w * 0.5f, seg_y + seg_h * 0.5f),
                                    !is_pp_tab ? pvKnob : (hov_seg0 ? podval_ui::kWhite : podval_ui::kGrey), "PRO", true);
        podval_ui::drawTextCentered(dl, watermark::espFont, 11.5f * sc, ImVec2(seg_x1 + seg_w * 0.5f, seg_y + seg_h * 0.5f),
                                    is_pp_tab ? pvKnob : (hov_seg1 ? podval_ui::kWhite : podval_ui::kGrey), "PRO+", true);
    }

    float tcard_h = 76.f * sc;
    float tcard_gap = 8.f * sc;
    float start_tcy = seg_y + seg_h + 10.f * sc;

    auto drawTariffCard = [&](float cy, const char* price, const char* period, const char* desc, const char* badge, bool featured, bool hov) {
        podval_ui::drawInnerCard(dl, tcard_x, cy, tcard_w, tcard_h, 12.f * sc, featured || hov, false, 0.f, 1.0f, pvAcc);
        if (watermark::espFont) {
            ImVec2 bsz = watermark::espFont->CalcTextSizeA(9.5f * sc, FLT_MAX, 0.f, badge);
            float bw = bsz.x + 12.f * sc, bh = 17.f * sc;
            float bx = tcard_x + tcard_w - bw - 10.f * sc, by = cy + 9.f * sc;
            dl->AddRectFilled(ImVec2(bx, by), ImVec2(bx + bw, by + bh), featured ? pvAcc : IM_COL32(255, 255, 255, 18), 5.f * sc);
            if (!featured) dl->AddRect(ImVec2(bx, by), ImVec2(bx + bw, by + bh), IM_COL32(255, 255, 255, 48), 5.f * sc, 0, 1.f);
            podval_ui::drawTextCentered(dl, watermark::espFont, 9.5f * sc, ImVec2(bx + bw * 0.5f, by + bh * 0.5f), featured ? pvKnob : podval_ui::kText, badge, true);

            podval_ui::drawTextEx(dl, watermark::espFont, 18.5f * sc, ImVec2(tcard_x + 12.f * sc, cy + 8.f * sc), podval_ui::kWhite, price, true);
            podval_ui::drawTextEx(dl, watermark::espFont, 12.5f * sc, ImVec2(tcard_x + 12.f * sc, cy + 32.f * sc), podval_ui::kText, period, false);
            dl->AddText(watermark::espFont, 10.5f * sc, ImVec2(tcard_x + 12.f * sc, cy + 53.f * sc), podval_ui::kGrey, desc);
        }
    };

    struct CarouselItem { CustomCarModelId kind; const char* name; };
    static const CarouselItem kProPlusCarousel[] = {
        { CUSTOM_CAR_M5,     "BMW M5 F90 Competition" },
        { CUSTOM_CAR_M2,     "BMW M2 Competition GT3" },
        { CUSTOM_CAR_R35_LE, "Nissan GT-R R35 LE"     },
        { CUSTOM_CAR_GLS600, "Maybach GLS 600"        },
        { CUSTOM_CAR_M8,     "BMW M8 F92 Coupé"       },
        { CUSTOM_CAR_SUPRA,  "Toyota Supra MK4"       },
    };
    static constexpr int kCarouselCount = (int)(sizeof(kProPlusCarousel) / sizeof(kProPlusCarousel[0]));
    static int s_car_idx = 0;
    static double s_car_last_t = 0.0;
    double now_t = ImGui::GetTime();
    if (is_pp_tab) {
        if (s_car_last_t <= 0.0) s_car_last_t = now_t;
        if (now_t - s_car_last_t >= 4.0) {
            s_car_idx = (s_car_idx + 1) % kCarouselCount;
            s_car_last_t = now_t;
        }
    }

    float tcy1 = start_tcy, tcy2 = 0.f, tcy3 = 0.f;
    bool hov1 = false, hov2 = false, hov3 = false;
    bool hov_car_prev = false, hov_car_next = false, hov_car_body = false;

    if (!is_pp_tab) {
        tcy2 = start_tcy + tcard_h + tcard_gap;
        tcy3 = start_tcy + (tcard_h + tcard_gap) * 2.f;
        hov1 = inside(io_mx, io_my, tcard_x, tcy1, tcard_x + tcard_w, tcy1 + tcard_h);
        hov2 = inside(io_mx, io_my, tcard_x, tcy2, tcard_x + tcard_w, tcy2 + tcard_h);
        hov3 = inside(io_mx, io_my, tcard_x, tcy3, tcard_x + tcard_w, tcy3 + tcard_h);
        drawTariffCard(tcy1, "149 руб", "= 7 дней", "Базовый доступ к читу", "7 ДНЕЙ", false, hov1);
        drawTariffCard(tcy2, "250 руб", "= месяц", "Выгода 40% (Топ выбор)", "ХИТ", true, hov2);
        drawTariffCard(tcy3, "450 руб", "= навсегда", "Полный вечный доступ", "VIP", false, hov3);
    } else {

        float car_y = seg_y + seg_h + 8.f * sc;
        float car_h = 184.f * sc;
        dl->AddRectFilled(ImVec2(tcard_x, car_y), ImVec2(tcard_x + tcard_w, car_y + car_h), IM_COL32(16, 16, 20, 235), 12.f * sc);
        bool cLoading = false, cFailed = false;
        ImTextureID cTex = car_skin_previews::getOrRequestModTexture(kProPlusCarousel[s_car_idx].kind, 0, &cLoading, &cFailed);
        if (cTex) {
            dl->AddImageRounded(cTex, ImVec2(tcard_x, car_y), ImVec2(tcard_x + tcard_w, car_y + car_h),
                                ImVec2(0, 0), ImVec2(1, 1), IM_COL32(255, 255, 255, 255), 12.f * sc);
        } else if (watermark::espFont) {
            const char* ph = cLoading ? "Загрузка превью..." : "Превью недоступно";
            podval_ui::drawTextCentered(dl, watermark::espFont, 13.f * sc, ImVec2(tcard_x + tcard_w * 0.5f, car_y + car_h * 0.46f), podval_ui::kGrey, ph, false);
        }

        dl->AddRectFilledMultiColor(
            ImVec2(tcard_x, car_y + car_h - 46.f * sc),
            ImVec2(tcard_x + tcard_w, car_y + car_h),
            IM_COL32(0, 0, 0, 0), IM_COL32(0, 0, 0, 0),
            IM_COL32(0, 0, 0, 215), IM_COL32(0, 0, 0, 215));
        dl->AddRect(ImVec2(tcard_x, car_y), ImVec2(tcard_x + tcard_w, car_y + car_h), IM_COL32(255, 255, 255, 38), 12.f * sc, 0, 1.0f);

        if (watermark::espFont) {
            podval_ui::drawTextEx(dl, watermark::espFont, 14.5f * sc, ImVec2(tcard_x + 12.f * sc, car_y + car_h - 26.f * sc),
                                  podval_ui::kWhite, kProPlusCarousel[s_car_idx].name, true);
            char idxBuf[16];
            snprintf(idxBuf, sizeof(idxBuf), "%d/%d", s_car_idx + 1, kCarouselCount);
            ImVec2 isz = watermark::espFont->CalcTextSizeA(12.5f * sc, FLT_MAX, 0.f, idxBuf);
            dl->AddText(watermark::espFont, 12.5f * sc, ImVec2(tcard_x + tcard_w - 12.f * sc - isz.x, car_y + car_h - 24.f * sc),
                        IM_COL32(225, 228, 236, 240), idxBuf);
        }

        float nav_w = 42.f * sc;
        hov_car_prev = inside(io_mx, io_my, tcard_x, car_y, tcard_x + nav_w, car_y + car_h);
        hov_car_next = inside(io_mx, io_my, tcard_x + tcard_w - nav_w, car_y, tcard_x + tcard_w, car_y + car_h);
        hov_car_body = inside(io_mx, io_my, tcard_x + nav_w, car_y, tcard_x + tcard_w - nav_w, car_y + car_h);
        if (watermark::espFont) {
            podval_ui::drawTextCentered(dl, watermark::espFont, 20.f * sc, ImVec2(tcard_x + 16.f * sc, car_y + car_h * 0.45f),
                                        hov_car_prev ? podval_ui::kWhite : IM_COL32(255, 255, 255, 165), "<", true);
            podval_ui::drawTextCentered(dl, watermark::espFont, 20.f * sc, ImVec2(tcard_x + tcard_w - 16.f * sc, car_y + car_h * 0.45f),
                                        hov_car_next ? podval_ui::kWhite : IM_COL32(255, 255, 255, 165), ">", true);
        }

        float tile_y = car_y + car_h + 10.f * sc;
        float tile_h = 64.f * sc;
        float tile_gap = 6.f * sc;
        float tile_w = (tcard_w - tile_gap * 2.f) / 3.f;
        auto drawPriceTile = [&](float tx0, const char* price, const char* per, bool featured, bool hov) {
            dl->AddRectFilled(ImVec2(tx0, tile_y), ImVec2(tx0 + tile_w, tile_y + tile_h),
                              hov ? IM_COL32(255, 255, 255, 24) : IM_COL32(255, 255, 255, featured ? 16 : 9), 10.f * sc);
            dl->AddRect(ImVec2(tx0, tile_y), ImVec2(tx0 + tile_w, tile_y + tile_h),
                        featured ? pvAcc : IM_COL32(255, 255, 255, hov ? 72 : 28), 10.f * sc, 0, featured ? 1.5f : 1.0f);
            if (watermark::espFont) {
                podval_ui::drawTextCentered(dl, watermark::espFont, 17.f * sc, ImVec2(tx0 + tile_w * 0.5f, tile_y + 23.f * sc), podval_ui::kWhite, price, true);
                podval_ui::drawTextCentered(dl, watermark::espFont, 12.f * sc, ImVec2(tx0 + tile_w * 0.5f, tile_y + 46.f * sc),
                                            featured ? podval_ui::kWhite : podval_ui::kGrey, per, false);
            }
        };
        float tx1 = tcard_x;
        float tx2 = tx1 + tile_w + tile_gap;
        float tx3 = tx2 + tile_w + tile_gap;
        hov1 = inside(io_mx, io_my, tx1, tile_y, tx1 + tile_w, tile_y + tile_h);
        hov2 = inside(io_mx, io_my, tx2, tile_y, tx2 + tile_w, tile_y + tile_h);
        hov3 = inside(io_mx, io_my, tx3, tile_y, tx3 + tile_w, tile_y + tile_h);
        drawPriceTile(tx1, "199р", "7 дней",   false, hov1);
        drawPriceTile(tx2, "399р", "30 дней",  true,  hov2);
        drawPriceTile(tx3, "499р", "Навсегда", false, hov3);
    }

    float tbtn_h = 40.f * sc;
    float tbtn_y = ty + dh - tbtn_h - 18.f * sc;
    bool hov_tbtn = inside(io_mx, io_my, tcard_x, tbtn_y, tcard_x + tcard_w, tbtn_y + tbtn_h);
    const char* btext = OBF_STR("Купить: @matveu_zov");
    auth_guard::verifyAuthorTg(btext);
    podval_ui::drawButton(dl, watermark::espFont, tcard_x, tbtn_y, tcard_w, tbtn_h, 10.f * sc, btext, 14.5f * sc, true, hov_tbtn, 1.0f, pvAcc, pvKnob);

    if (tap) {
        if (inside(io_mx, io_my, bx1, by1, bx1 + btn_w, by1 + btn_h) || inside(io_mx, io_my, cx1, card_y, cx1 + card_w, card_y + card_h - btn_h - 10.f * sc)) {
            if (opt_has_custom_login_token) {
                restoreOriginalAccount();
            } else {
                opt_has_custom_login_token = false;
            }
            auth_guard::clearSession();
            auth_guard::setFreeMode();
            g_show_version_dialog = false;
            g_show_key_dialog = false;
            g_show_token_dialog = false;
            visible = true;
        } else if (inside(io_mx, io_my, bx2, by2, bx2 + btn_w, by2 + btn_h) || inside(io_mx, io_my, cx2, card_y, cx2 + card_w, card_y + card_h - btn_h - 10.f * sc)) {
            if (opt_has_custom_login_token) {
                restoreOriginalAccount();
            } else {
                opt_has_custom_login_token = false;
            }
            g_show_version_dialog = false;
            g_show_token_dialog = false;
            g_show_key_dialog = true;
            if (auth_guard::hasProKey()) {
                std::string curKey = auth_guard::getProKeyCopy();
                validateProKeyAsync(curKey, true);
                auth_guard::secureZeroStr(curKey);
            }
        } else if (inside(io_mx, io_my, tb_x, tb_y, tb_x + tb_w, tb_y + tb_h)) {
            g_show_version_dialog = false;
            g_show_key_dialog = false;
            g_show_token_dialog = true;
        } else if (hov_seg0) {
            if (s_tariff_tab != 0) ui_sound::tab();
            s_tariff_tab = 0;
        } else if (hov_seg1) {
            if (s_tariff_tab != 1) ui_sound::tab();
            s_tariff_tab = 1;
            s_car_last_t = now_t;
        } else if (is_pp_tab && hov_car_prev) {
            ui_sound::click();
            s_car_idx = (s_car_idx - 1 + kCarouselCount) % kCarouselCount;
            s_car_last_t = now_t;
        } else if (is_pp_tab && (hov_car_next || hov_car_body)) {
            ui_sound::click();
            s_car_idx = (s_car_idx + 1) % kCarouselCount;
            s_car_last_t = now_t;
        } else if (hov1) {
            ui_sound::click();
            openTelegramChatWithText(is_pp_tab
                ? "Привет, хочу купить PRO+ ключ на 7 дней (199 руб)"
                : "Привет, хочу купить PRO ключ на 7 дней (149 руб)");
        } else if (hov2) {
            ui_sound::click();
            openTelegramChatWithText(is_pp_tab
                ? "Привет, хочу купить PRO+ ключ на 30 дней (399 руб)"
                : "Привет, хочу купить PRO ключ на месяц (250 руб)");
        } else if (hov3) {
            ui_sound::click();
            openTelegramChatWithText(is_pp_tab
                ? "Привет, хочу купить PRO+ ключ навсегда (499 руб)"
                : "Привет, хочу купить PRO ключ навсегда (450 руб)");
        } else if (hov_tbtn) {
            ui_sound::click();
            openTelegramChatWithText(is_pp_tab
                ? "Привет, хочу купить PRO+ ключ"
                : "Привет, хочу купить PRO ключ");
        }
    }
}

static void key_dialog_render(ImDrawList* dl, float sw, float sh, float sc, bool tap, float io_mx, float io_my) {
    if (!g_show_key_dialog) return;
    ThemeColors theme = get_current_theme();
    ImU32 pvAcc  = podval_ui::activeAccentCol(theme, 1.0f);
    ImU32 pvKnob = podval_ui::accentKnobCol(theme, 1.0f);

    dl->AddRectFilled(ImVec2(0, 0), ImVec2(sw, sh), IM_COL32(0, 0, 0, 95));

    float dw = 530.f * sc;
    float dh = 320.f * sc;
    float dx = (sw - dw) * 0.5f;
    float dy = (sh - dh) * 0.5f;

    podval_ui::drawSurface(dl, dx, dy, dw, dh, 24.f * sc, 1.0f, sc,  false,  false);
    dl->AddRectFilled(ImVec2(dx + (dw - 36.f * sc) * 0.5f, dy + 8.f * sc),
                      ImVec2(dx + (dw + 36.f * sc) * 0.5f, dy + 11.5f * sc), IM_COL32(255, 255, 255, 72), 2.f * sc);

    if (watermark::espFont) {
        std::string key_dlg_title = OBF_STR("Активация ElementMOD PRO");
        podval_ui::drawTextCentered(dl, watermark::espFont, 21.f * sc, ImVec2(dx + dw * 0.5f, dy + 34.f * sc), podval_ui::kWhite, key_dlg_title.c_str(), true);
    }

    std::string hwid = getDeviceHWID();
    float row1_y = dy + 62.f * sc;
    podval_ui::drawInnerCard(dl, dx + 24.f * sc, row1_y, dw - 48.f * sc, 44.f * sc, 11.f * sc, false, false, 0.f, 1.0f, pvAcc);
    if (watermark::espFont) {
        std::string htext = std::string(OBF_STR("HWID: ")) + hwid;
        dl->AddText(watermark::espFont, 14.f * sc, ImVec2(dx + 38.f * sc, row1_y + 13.f * sc), podval_ui::kText, htext.c_str());
    }

    bool hasKey = auth_guard::hasProKey();
    float row2_y = row1_y + 54.f * sc;
    podval_ui::drawInnerCard(dl, dx + 24.f * sc, row2_y, dw - 48.f * sc, 44.f * sc, 11.f * sc, hasKey, false, 0.f, 1.0f, pvAcc);
    if (watermark::espFont) {
        std::string curKey = hasKey ? auth_guard::getProKeyCopy() : std::string();
        std::string ktext = curKey.empty() ? std::string(OBF_STR("Ключ: [Нажмите здесь для ввода]")) : (std::string(OBF_STR("Ключ: ")) + curKey);
        ImU32 kcol = curKey.empty() ? podval_ui::kGrey : podval_ui::kWhite;
        dl->AddText(watermark::espFont, 14.f * sc, ImVec2(dx + 38.f * sc, row2_y + 13.f * sc), kcol, ktext.c_str());
        auth_guard::secureZeroStr(curKey);
        auth_guard::secureZeroStr(ktext);
    }
    float pst_w = 145.f * sc;
    float pst_h = 32.f * sc;
    float pst_x = dx + dw - 24.f * sc - pst_w - 6.f * sc;
    float pst_y = row2_y + 6.f * sc;
    bool hovPst = inside(io_mx, io_my, pst_x, pst_y, pst_x + pst_w, pst_y + pst_h);
    podval_ui::drawButton(dl, watermark::espFont, pst_x, pst_y, pst_w, pst_h, 8.f * sc, OBF_STR("Вставить ключ"), 13.f * sc, false, hovPst, 1.0f, pvAcc, pvKnob);

    if (watermark::espFont) {
        std::string statusSnap = g_pro_status_msg.copy();
        ImU32 scol = (statusSnap.find("[OK]") != std::string::npos || statusSnap.find(fa::check) != std::string::npos) ? IM_COL32(110, 235, 150, 255) :
                     ((statusSnap.find("[!]") != std::string::npos || statusSnap.find(fa::times) != std::string::npos) ? IM_COL32(255, 105, 105, 255) : podval_ui::kGrey);
        podval_ui::drawTextCentered(dl, watermark::espFont, 13.5f * sc, ImVec2(dx + dw * 0.5f, row2_y + 64.f * sc), scol, statusSnap.c_str(), false);
    }

    float btn_w = 190.f * sc;
    float btn_h = 40.f * sc;
    float btn_y = dy + dh - btn_h - 20.f * sc;
    float gap = 20.f * sc;
    float b1_x = dx + (dw - btn_w * 2.f - gap) * 0.5f;
    float b2_x = b1_x + btn_w + gap;

    bool hovB1 = inside(io_mx, io_my, b1_x, btn_y, b1_x + btn_w, btn_y + btn_h);
    bool hovB2 = inside(io_mx, io_my, b2_x, btn_y, b2_x + btn_w, btn_y + btn_h);
    podval_ui::drawButton(dl, watermark::espFont, b1_x, btn_y, btn_w, btn_h, 10.f * sc, "Назад к выбору", 14.5f * sc, false, hovB1, 1.0f, pvAcc, pvKnob);
    podval_ui::drawButton(dl, watermark::espFont, b2_x, btn_y, btn_w, btn_h, 10.f * sc, OBF_STR("Войти в PRO"), 15.5f * sc, true, hovB2, 1.0f, pvAcc, pvKnob);

    if (tap) {
        if (inside(io_mx, io_my, pst_x, pst_y, pst_x + pst_w, pst_y + pst_h)) {
            std::string clip = getClipboardText();
            if (!clip.empty()) {
                auth_guard::setProKeyInput(clip.data(), clip.size());
                std::string tagCheck = clip;
                auth_guard::secureZeroStr(clip);
                while (!tagCheck.empty() && (tagCheck.front() == ' ' || tagCheck.front() == '\t' || tagCheck.front() == '\r' || tagCheck.front() == '\n')) tagCheck.erase(tagCheck.begin());
                while (!tagCheck.empty() && (tagCheck.back() == ' ' || tagCheck.back() == '\t' || tagCheck.back() == '\r' || tagCheck.back() == '\n')) tagCheck.pop_back();
                if (!tagCheck.empty() && tagCheck.front() == '@') tagCheck.erase(tagCheck.begin());
                for (char& c : tagCheck) c = (char)tolower((unsigned char)c);
                if (tagCheck == OBF_STR("matveu_zov") || tagCheck == OBF_STR("matvey_zov") || tagCheck == OBF_STR("matveuzov")) {
                    g_pro_status_msg = OBF_STR("[!] Блять, купи платную подписку у Матвея, это его тег, а не ключ!");
                } else {
                    g_pro_status_msg = OBF_STR("Ключ вставлен! Нажмите «Войти в PRO»");
                }
                auth_guard::secureZeroStr(tagCheck);
            } else {
                g_pro_status_msg = "Буфер обмена пуст";
            }
        } else if (inside(io_mx, io_my, dx + 24.f * sc, row2_y, pst_x - 6.f * sc, row2_y + 44.f * sc)) {
            std::string curKey = auth_guard::getProKeyCopy();
            openAndroidKeyboard(KB_TARGET_PRO_KEY, curKey, "PRO Ключ", 0);
            auth_guard::secureZeroStr(curKey);
        } else if (inside(io_mx, io_my, b1_x, btn_y, b1_x + btn_w, btn_y + btn_h)) {
            g_show_key_dialog = false;
            g_show_token_dialog = false;
            g_show_version_dialog = true;
        } else if (inside(io_mx, io_my, b2_x, btn_y, b2_x + btn_w, btn_y + btn_h)) {
            std::string curKey = auth_guard::getProKeyCopy();
            validateProKeyAsync(curKey, true);
            auth_guard::secureZeroStr(curKey);
        }
    }
}

static void token_dialog_render(ImDrawList* dl, float sw, float sh, float sc, bool tap, float io_mx, float io_my) {
    if (!g_show_token_dialog) return;
    ThemeColors theme = get_current_theme();
    ImU32 pvAcc  = podval_ui::activeAccentCol(theme, 1.0f);
    ImU32 pvKnob = podval_ui::accentKnobCol(theme, 1.0f);

    dl->AddRectFilled(ImVec2(0, 0), ImVec2(sw, sh), IM_COL32(0, 0, 0, 95));

    float dw = 640.f * sc;
    float dh = 520.f * sc;
    float dx = (sw - dw) * 0.5f;
    float dy = (sh - dh) * 0.5f;

    podval_ui::drawSurface(dl, dx, dy, dw, dh, 24.f * sc, 1.0f, sc,  false,  false);
    dl->AddRectFilled(ImVec2(dx + (dw - 40.f * sc) * 0.5f, dy + 8.f * sc),
                      ImVec2(dx + (dw + 40.f * sc) * 0.5f, dy + 11.5f * sc), IM_COL32(255, 255, 255, 72), 2.f * sc);

    if (watermark::espFont) {
        podval_ui::drawTextCentered(dl, watermark::espFont, 20.5f * sc, ImVec2(dx + dw * 0.5f, dy + 31.f * sc), podval_ui::kWhite, "Менеджер сессий и токенов", true);
        podval_ui::drawTextCentered(dl, watermark::espFont, 12.f * sc, ImVec2(dx + dw * 0.5f, dy + 52.f * sc), podval_ui::kGrey, "Быстрое переключение аккаунтов и безопасный возврат", false);
    }

    float cur_y = dy + 68.f * sc;
    float cur_h = 44.f * sc;
    podval_ui::drawInnerCard(dl, dx + 20.f * sc, cur_y, dw - 40.f * sc, cur_h, 11.f * sc, opt_has_custom_login_token, false, 0.f, 1.0f, pvAcc);

    std::string cur_mode_title;
    std::string cur_pfid = opt_has_custom_login_token ?
        (!opt_custom_login_playfab_id.empty() ? opt_custom_login_playfab_id : getLocalPlayerPlayFabId()) :
        getLocalPlayerPlayFabId();
    if (cur_pfid.empty()) cur_pfid = "Не определён";

    if (opt_has_custom_login_token) {
        cur_mode_title = "Режим: Токен " + (g_active_token_slot >= 0 ? ("(«" + g_token_slots[g_active_token_slot].name + "»)") : "") + " | ID: " + cur_pfid;
    } else {
        cur_mode_title = "Режим: Родной профиль телефона | ID: " + cur_pfid;
    }
    if (watermark::espFont) {
        dl->AddText(watermark::espFont, 13.f * sc, ImVec2(dx + 32.f * sc, cur_y + 14.f * sc), podval_ui::kWhite, cur_mode_title.c_str());
    }

    float rst_w = 140.f * sc;
    float rst_h = 30.f * sc;
    float rst_x = dx + dw - 20.f * sc - rst_w - 6.f * sc;
    float rst_y = cur_y + 7.f * sc;
    if (opt_has_custom_login_token) {
        bool hovRst = inside(io_mx, io_my, rst_x, rst_y, rst_x + rst_w, rst_y + rst_h);
        podval_ui::drawButton(dl, watermark::espFont, rst_x, rst_y, rst_w, rst_h, 8.f * sc, "Свой профиль", 12.f * sc, false, hovRst, 1.0f, pvAcc, pvKnob);
    }

    float slot_base_y = cur_y + cur_h + 10.f * sc;
    float s_h = 44.f * sc;
    float s_gap = 6.f * sc;

    float s_btn_login_x[3] = {0};
    float s_btn_clear_x[3] = {0};
    float s_btn_save_x[3] = {0};
    float s_row_y[3] = {0};

    float btn_login_w = 80.f * sc;
    float btn_clear_w = 40.f * sc;
    float btn_save_w = 126.f * sc;
    float s_btn_h = 28.f * sc;

    for (int i = 0; i < 3; i++) {
        float sy = slot_base_y + i * (s_h + s_gap);
        s_row_y[i] = sy;
        podval_ui::drawInnerCard(dl, dx + 20.f * sc, sy, dw - 40.f * sc, s_h, 11.f * sc, g_active_token_slot == i, false, 0.f, 1.0f, pvAcc);

        bool hasTok = !g_token_slots[i].token.empty();
        if (hasTok) {
            std::string s_label = g_token_slots[i].name;
            if (g_active_token_slot == i) s_label += " [АКТИВЕН]";
            std::string s_sub = g_token_slots[i].playfabId.empty() ? "Токен сохранен" : ("ID: " + g_token_slots[i].playfabId);
            if (watermark::espFont) {
                podval_ui::drawTextEx(dl, watermark::espFont, 13.f * sc, ImVec2(dx + 32.f * sc, sy + 6.f * sc), podval_ui::kWhite, s_label.c_str(), g_active_token_slot == i);
                dl->AddText(watermark::espFont, 11.f * sc, ImVec2(dx + 32.f * sc, sy + 24.f * sc), podval_ui::kGrey, s_sub.c_str());
            }

            s_btn_clear_x[i] = dx + dw - 20.f * sc - btn_clear_w - 6.f * sc;
            s_btn_login_x[i] = s_btn_clear_x[i] - btn_login_w - 6.f * sc;
            float by = sy + 8.f * sc;

            bool hovL = inside(io_mx, io_my, s_btn_login_x[i], by, s_btn_login_x[i] + btn_login_w, by + s_btn_h);
            podval_ui::drawButton(dl, watermark::espFont, s_btn_login_x[i], by, btn_login_w, s_btn_h, 7.f * sc, "Войти", 12.f * sc, true, hovL, 1.0f, pvAcc, pvKnob);

            dl->AddRectFilled(ImVec2(s_btn_clear_x[i], by), ImVec2(s_btn_clear_x[i] + btn_clear_w, by + s_btn_h), IM_COL32(255, 255, 255, 16), 7.f * sc);
            dl->AddRect(ImVec2(s_btn_clear_x[i], by), ImVec2(s_btn_clear_x[i] + btn_clear_w, by + s_btn_h), IM_COL32(255, 255, 255, 36), 7.f * sc, 0, 1.f);
            if (watermark::espFont) {
                std::string ctx = fa::trash;
                ImVec2 csz = watermark::espFont->CalcTextSizeA(12.f * sc, FLT_MAX, 0.f, ctx.c_str());
                dl->AddText(watermark::espFont, 12.f * sc, ImVec2(s_btn_clear_x[i] + (btn_clear_w - csz.x) * 0.5f, by + (s_btn_h - csz.y) * 0.5f), IM_COL32(255, 110, 110, 240), ctx.c_str());
            }
        } else {
            std::string s_label = "Слот " + std::to_string(i + 1) + ": [Пустой слот]";
            if (watermark::espFont) {
                dl->AddText(watermark::espFont, 13.f * sc, ImVec2(dx + 32.f * sc, sy + 6.f * sc), podval_ui::kText, s_label.c_str());
                dl->AddText(watermark::espFont, 11.f * sc, ImVec2(dx + 32.f * sc, sy + 24.f * sc), podval_ui::kGrey, "Нажмите «Записать сюда», чтобы сохранить аккаунт");
            }

            s_btn_save_x[i] = dx + dw - 20.f * sc - btn_save_w - 6.f * sc;
            float by = sy + 8.f * sc;
            bool hovS = inside(io_mx, io_my, s_btn_save_x[i], by, s_btn_save_x[i] + btn_save_w, by + s_btn_h);
            podval_ui::drawButton(dl, watermark::espFont, s_btn_save_x[i], by, btn_save_w, s_btn_h, 7.f * sc, "Записать сюда", 11.5f * sc, false, hovS, 1.0f, pvAcc, pvKnob);
        }
    }

    float row_inp_y = slot_base_y + 3.f * (s_h + s_gap) + 8.f * sc;
    float row_inp_h = 44.f * sc;
    podval_ui::drawInnerCard(dl, dx + 20.f * sc, row_inp_y, dw - 40.f * sc, row_inp_h, 11.f * sc, !opt_custom_login_token.empty(), false, 0.f, 1.0f, pvAcc);

    std::string tok_preview = opt_custom_login_token.empty() ? "Токен: [Нажмите здесь для ввода]" :
        ("Токен: " + (opt_custom_login_token.length() > 22 ? (opt_custom_login_token.substr(0, 20) + "...") : opt_custom_login_token) +
         " (" + std::to_string(opt_custom_login_token.length()) + " симв.)");
    if (watermark::espFont) {
        dl->AddText(watermark::espFont, 13.f * sc, ImVec2(dx + 32.f * sc, row_inp_y + 14.f * sc),
                    opt_custom_login_token.empty() ? podval_ui::kGrey : podval_ui::kWhite, tok_preview.c_str());
    }

    float pst_w = 112.f * sc;
    float pst_h = 30.f * sc;
    float clr_w = 88.f * sc;
    float clr_x = dx + dw - 20.f * sc - clr_w - 6.f * sc;
    float pst_x = clr_x - pst_w - 6.f * sc;
    float pst_y = row_inp_y + 7.f * sc;

    bool hovP = inside(io_mx, io_my, pst_x, pst_y, pst_x + pst_w, pst_y + pst_h);
    bool hovC = inside(io_mx, io_my, clr_x, pst_y, clr_x + clr_w, pst_y + pst_h);
    podval_ui::drawButton(dl, watermark::espFont, pst_x, pst_y, pst_w, pst_h, 7.f * sc, "Вставить", 12.f * sc, true,  hovP, 1.0f, pvAcc, pvKnob);
    podval_ui::drawButton(dl, watermark::espFont, clr_x, pst_y, clr_w, pst_h, 7.f * sc, "Стереть",  12.f * sc, false, hovC, 1.0f, pvAcc, pvKnob);

    float stat_y = row_inp_y + row_inp_h + 18.f * sc;
    if (watermark::espFont) {
        std::string tokSnap = g_token_login_status.copy();
        ImU32 scol = (tokSnap.find("[OK]") != std::string::npos || tokSnap.find(fa::check) != std::string::npos) ? IM_COL32(110, 235, 150, 255) :
                     ((tokSnap.find("[!]") != std::string::npos || tokSnap.find(fa::times) != std::string::npos) ? IM_COL32(255, 105, 105, 255) : podval_ui::kGrey);
        podval_ui::drawTextCentered(dl, watermark::espFont, 13.f * sc, ImVec2(dx + dw * 0.5f, stat_y), scol, tokSnap.c_str(), false);
    }

    float btn_w = 200.f * sc;
    float btn_h = 38.f * sc;
    float btn_y = dy + dh - btn_h - 16.f * sc;
    float gap = 20.f * sc;
    float b1_x = dx + (dw - btn_w * 2.f - gap) * 0.5f;
    float b2_x = b1_x + btn_w + gap;

    bool hovB1 = inside(io_mx, io_my, b1_x, btn_y, b1_x + btn_w, btn_y + btn_h);
    bool hovB2 = inside(io_mx, io_my, b2_x, btn_y, b2_x + btn_w, btn_y + btn_h);
    podval_ui::drawButton(dl, watermark::espFont, b1_x, btn_y, btn_w, btn_h, 10.f * sc, "Назад / Закрыть", 14.f * sc, false, hovB1, 1.0f, pvAcc, pvKnob);
    podval_ui::drawButton(dl, watermark::espFont, b2_x, btn_y, btn_w, btn_h, 10.f * sc, "Войти по токену", 14.5f * sc, true, hovB2, 1.0f, pvAcc, pvKnob);

    if (tap) {

        if (opt_has_custom_login_token && inside(io_mx, io_my, rst_x, rst_y, rst_x + rst_w, rst_y + rst_h)) {
            restoreOriginalAccount();
        }

        for (int i = 0; i < 3; i++) {
            float by = s_row_y[i] + 7.f * sc;
            if (!g_token_slots[i].token.empty()) {
                if (inside(io_mx, io_my, s_btn_login_x[i], by, s_btn_login_x[i] + btn_login_w, by + s_btn_h)) {
                    loginWithCustomToken(g_token_slots[i].token, g_token_slots[i].playfabId, i);
                } else if (inside(io_mx, io_my, s_btn_clear_x[i], by, s_btn_clear_x[i] + btn_clear_w, by + s_btn_h)) {
                    clearTokenSlot(i);
                }
            } else {
                if (inside(io_mx, io_my, s_btn_save_x[i], by, s_btn_save_x[i] + btn_save_w, by + s_btn_h)) {
                    saveCurrentToSlot(i);
                }
            }
        }

        if (inside(io_mx, io_my, pst_x, pst_y, pst_x + pst_w, pst_y + pst_h)) {
            std::string clip = getClipboardText();
            if (!clip.empty()) {
                opt_custom_login_token = clip;
                g_token_login_status = "Токен вставлен из буфера!";
            } else {
                g_token_login_status = "[!] Буфер обмена пуст";
            }
        }

        else if (inside(io_mx, io_my, clr_x, pst_y, clr_x + clr_w, pst_y + pst_h)) {
            opt_custom_login_token = "";
            opt_custom_login_playfab_id = "";
            g_token_login_status = "Поле токена очищено";
        }

        else if (inside(io_mx, io_my, dx + 20.f * sc, row_inp_y, pst_x - 6.f * sc, row_inp_y + row_inp_h)) {
            openAndroidKeyboard(KB_TARGET_SESSION_TOKEN, opt_custom_login_token, "SessionTicket Токен", 0);
        }

        else if (inside(io_mx, io_my, b1_x, btn_y, b1_x + btn_w, btn_y + btn_h)) {
            g_show_token_dialog = false;
            g_show_key_dialog = false;
            if (auth_guard::getVersionMode() != 0) {
                menu::visible = true;
            } else {
                g_show_version_dialog = true;
            }
        }

        else if (inside(io_mx, io_my, b2_x, btn_y, b2_x + btn_w, btn_y + btn_h)) {
            loginWithCustomToken(opt_custom_login_token, opt_custom_login_playfab_id);
        }
    }
}

inline void render_auth_dialogs() {
    if (!g_show_version_dialog && !g_show_key_dialog && !g_show_token_dialog) return;

    visible = false;

    ImGuiIO& io = ImGui::GetIO();
    float sw = io.DisplaySize.x;
    float sh = io.DisplaySize.y;
    float sc = sw / 1920.f;

    win_x = 0;
    win_y = 0;
    win_w = (int)sw;
    win_h = (int)sh;

    static bool prev_auth_touch = false;
    bool down = io.MouseDown[0];
    bool press = down && !prev_auth_touch;
    bool release = !down && prev_auth_touch;
    prev_auth_touch = down;
    bool tap = release;

    ImDrawList* dl = ImGui::GetForegroundDrawList();

    if (g_show_key_dialog) {
        key_dialog_render(dl, sw, sh, sc, tap, io.MousePos.x, io.MousePos.y);
    } else if (g_show_token_dialog) {
        token_dialog_render(dl, sw, sh, sc, tap, io.MousePos.x, io.MousePos.y);
    } else if (g_show_version_dialog) {
        version_dialog_render(dl, sw, sh, sc, tap, io.MousePos.x, io.MousePos.y);
    }
}

} // namespace menu

#include "farm_goals.hpp"

namespace menu {
#include "podval_menu_render.inl"

}
