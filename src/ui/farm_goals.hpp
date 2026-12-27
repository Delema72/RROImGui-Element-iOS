#pragma once

#include "../ios_compat.hpp"
#include <atomic>
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

extern std::atomic<bool> g_farm_refresh_in_game;

namespace menu {
namespace farm_goals {

struct FarmState {
    std::mutex mtx;
    float sliderGoals = 10.f;
    bool farmBoth = false;
    std::atomic<bool> running{false};
    std::atomic<bool> stopRequested{false};
    std::atomic<bool> refreshing{false};
    std::atomic<int> sentRequests{0};
    std::atomic<int> totalRequests{0};
    std::atomic<int> okRequests{0};
    std::atomic<int> errRequests{0};
    int liveTotalGoals = -1;
    int liveMonthGoals = -1;
    int lastHttpCode = 0;
    std::string statusText = "Готов к запуску";
};

inline FarmState g_state;

inline std::string getActiveSessionTicket() {
    if (g_playFabAuthCtx == 0) {
        g_playFabAuthCtx = getPlayFabAuthCtx();
    }
    if (g_playFabAuthCtx == 0) return "";
    uintptr_t pTicket = 0;
    KittyMemory::memRead(&pTicket, reinterpret_cast<void*>(g_playFabAuthCtx + 0x18), sizeof(uintptr_t));
    if (pTicket == 0) return "";
    return readMonoString_menu(pTicket);
}

inline bool httpPostJsonViaJni(const std::string& urlStr,
                               const std::string& ticket,
                               const std::string& jsonBody,
                               int& outCode,
                               std::string& outResp) {
    outCode = 0;
    outResp.clear();
    if (urlStr.empty() || ticket.empty()) return false;
    return RRO_HttpPostJson(urlStr, ticket, jsonBody, outCode, outResp);
}

inline int parseStatValue(const std::string& json, const char* statName) {
    std::string needle = std::string("\"StatisticName\":\"") + statName + "\"";
    size_t pos = json.find(needle);
    if (pos == std::string::npos) return -1;
    size_t valPos = json.find("\"Value\":", pos + needle.size());
    if (valPos == std::string::npos || valPos - pos > 128) return -1;
    valPos += 8;
    while (valPos < json.size() && (json[valPos] == ' ' || json[valPos] == '\t')) ++valPos;
    return std::atoi(json.c_str() + valPos);
}

inline void refreshStatsSync(const std::string& ticket) {
    if (ticket.empty()) {
        std::lock_guard<std::mutex> lk(g_state.mtx);
        g_state.statusText = "Нет SessionTicket (войдите в аккаунт)";
        return;
    }
    int code = 0;
    std::string resp;
    bool ok = httpPostJsonViaJni(
        "https://1941.playfabapi.com/Client/GetPlayerStatistics",
        ticket,
        "{}",
        code,
        resp
    );
    std::lock_guard<std::mutex> lk(g_state.mtx);
    g_state.lastHttpCode = code;
    if (ok) {
        int tg = parseStatValue(resp, "totalGoals");
        int mg = parseStatValue(resp, "monthGoals");
        g_state.liveTotalGoals = (tg >= 0) ? tg : 0;
        g_state.liveMonthGoals = (mg >= 0) ? mg : 0;
        if (!g_state.running.load(std::memory_order_relaxed)) {
            g_state.statusText = "Статистика обновлена";
        }
    } else if (!g_state.running.load(std::memory_order_relaxed)) {
        g_state.statusText = "Ошибка обновления (HTTP " + std::to_string(code) + ")";
    }
}

inline void refreshStatsAsync(bool alsoInGame = false) {
    if (g_state.refreshing.exchange(true)) return;
    if (alsoInGame) {
        ::g_farm_refresh_in_game.store(true, std::memory_order_release);
    }
    std::string ticket = getActiveSessionTicket();
    {
        std::lock_guard<std::mutex> lk(g_state.mtx);
        if (!g_state.running.load(std::memory_order_relaxed)) {
            g_state.statusText = "Обновление статистики...";
        }
    }
    std::thread([ticket]() {
        refreshStatsSync(ticket);
        g_state.refreshing.store(false, std::memory_order_release);
    }).detach();
}

inline void startFarm(int count, bool includeMonth) {
    if (!auth_guard::isProAuthorized() || !isProPlusAuthorized()) return;
    if (count < 1) count = 1;
    if (count > 1000) count = 1000;
    if (g_state.running.load(std::memory_order_relaxed)) return;

    std::string ticket = getActiveSessionTicket();
    if (ticket.empty()) {
        std::lock_guard<std::mutex> lk(g_state.mtx);
        g_state.statusText = "Нет SessionTicket (войдите в аккаунт)";
        return;
    }

    g_state.running.store(true, std::memory_order_release);
    g_state.stopRequested.store(false, std::memory_order_release);
    g_state.sentRequests.store(0, std::memory_order_release);
    g_state.totalRequests.store(count, std::memory_order_release);
    g_state.okRequests.store(0, std::memory_order_release);
    g_state.errRequests.store(0, std::memory_order_release);
    {
        std::lock_guard<std::mutex> lk(g_state.mtx);
        g_state.statusText = "Фарм запущен: 0 / " + std::to_string(count);
    }

    std::thread([ticket, count, includeMonth]() {
        const std::string url = "https://1941.playfabapi.com/Client/ExecuteCloudScript?sdk=UnitySDK-2.65.190424";
        const std::string body = includeMonth
            ? "{\"FunctionName\":\"StatUpdate\",\"FunctionParameter\":{\"total\":\"Goals\",\"month\":\"Goals\",\"value\":1},"
              "\"GeneratePlayStreamEvent\":null,\"RevisionSelection\":null,\"SpecificRevision\":null,\"AuthenticationContext\":null}"
            : "{\"FunctionName\":\"StatUpdate\",\"FunctionParameter\":{\"total\":\"Goals\",\"month\":\"\",\"value\":1},"
              "\"GeneratePlayStreamEvent\":null,\"RevisionSelection\":null,\"SpecificRevision\":null,\"AuthenticationContext\":null}";

        int sent = 0;
        while (sent < count && !g_state.stopRequested.load(std::memory_order_relaxed)) {
            int batch = (count - sent >= 2) ? 2 : 1;
            std::vector<std::thread> workers;
            workers.reserve(static_cast<size_t>(batch));

            for (int i = 0; i < batch; ++i) {
                workers.emplace_back([&]() {
                    int code = 0;
                    std::string resp;
                    bool ok = httpPostJsonViaJni(url, ticket, body, code, resp);
                    if (ok && resp.find("\"APIRequestsIssued\":0") == std::string::npos) {
                        g_state.okRequests.fetch_add(1, std::memory_order_relaxed);
                    } else {
                        g_state.errRequests.fetch_add(1, std::memory_order_relaxed);
                    }
                    std::lock_guard<std::mutex> lk(g_state.mtx);
                    g_state.lastHttpCode = code;
                });
            }
            for (auto& w : workers) {
                if (w.joinable()) w.join();
            }

            sent += batch;
            g_state.sentRequests.store(sent, std::memory_order_release);
            {
                std::lock_guard<std::mutex> lk(g_state.mtx);
                g_state.statusText = "Фарм: " + std::to_string(sent) + " / " + std::to_string(count) +
                                     " (OK: " + std::to_string(g_state.okRequests.load(std::memory_order_relaxed)) + ")";
            }

            if (sent < count && !g_state.stopRequested.load(std::memory_order_relaxed)) {
                for (int s = 0; s < 10; ++s) {
                    if (g_state.stopRequested.load(std::memory_order_relaxed)) break;
                    std::this_thread::sleep_for(std::chrono::milliseconds(100));
                }
            }
        }

        bool stopped = g_state.stopRequested.load(std::memory_order_relaxed);
        refreshStatsSync(ticket);
        ::g_farm_refresh_in_game.store(true, std::memory_order_release);
        {
            std::lock_guard<std::mutex> lk(g_state.mtx);
            int okCnt = g_state.okRequests.load(std::memory_order_relaxed);
            int errCnt = g_state.errRequests.load(std::memory_order_relaxed);
            g_state.statusText = std::string(stopped ? "Остановлено: " : "Готово! ") +
                                 std::to_string(okCnt) + " OK" +
                                 (errCnt > 0 ? (", " + std::to_string(errCnt) + " err") : "");
        }
        g_state.running.store(false, std::memory_order_release);
    }).detach();
}

}

} // namespace menu
