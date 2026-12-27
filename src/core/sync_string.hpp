#pragma once
#include <mutex>
#include <string>

class SyncString {
public:
    SyncString() = default;
    explicit SyncString(const char* s) : m_val(s ? s : "") {}
    explicit SyncString(const std::string& s) : m_val(s) {}

    SyncString& operator=(const char* s) {
        std::lock_guard<std::mutex> lk(m_mtx);
        m_val = s ? s : "";
        return *this;
    }

    SyncString& operator=(const std::string& s) {
        std::lock_guard<std::mutex> lk(m_mtx);
        m_val = s;
        return *this;
    }

    std::string copy() const {
        std::lock_guard<std::mutex> lk(m_mtx);
        return m_val;
    }

    bool empty() const {
        std::lock_guard<std::mutex> lk(m_mtx);
        return m_val.empty();
    }

    size_t find(const char* needle) const {
        if (!needle) return std::string::npos;
        std::lock_guard<std::mutex> lk(m_mtx);
        return m_val.find(needle);
    }

    size_t find(const std::string& needle) const {
        std::lock_guard<std::mutex> lk(m_mtx);
        return m_val.find(needle);
    }

private:
    mutable std::mutex m_mtx;
    std::string m_val;
};
