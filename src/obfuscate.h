#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>

#ifndef AY_OBFUSCATE_DEFAULT_KEY
#define AY_OBFUSCATE_DEFAULT_KEY ay::generate_key((ay::key_type)(__LINE__) * 0x9E3779B97F4A7C15ULL ^ (ay::key_type)(__COUNTER__ + 1) * 0xBF58476D1CE4E5B9ULL)
#endif

namespace ay
{
    using size_type = unsigned long long;
    using key_type  = unsigned long long;

    inline void secure_wipe(void* ptr, size_t len) noexcept
    {
        if (!ptr || len == 0) return;
        volatile unsigned char* p = reinterpret_cast<volatile unsigned char*>(ptr);
        for (size_t i = 0; i < len; ++i) {
            p[i] = 0;
        }
        __asm__ __volatile__("" : : "r"(ptr) : "memory");
    }

    constexpr key_type generate_key(key_type seed) noexcept
    {
        key_type key = seed ^ 0xA5A55A5A3C3CC3C3ULL;
        key ^= (key >> 33);
        key *= 0xff51afd7ed558ccdULL;
        key ^= (key >> 33);
        key *= 0xc4ceb9fe1a85ec53ULL;
        key ^= (key >> 33);
        key |= 0x0101010101010101ULL;
        return key;
    }

    constexpr unsigned char keystream_byte(size_type i, key_type key) noexcept
    {
        unsigned char k = static_cast<unsigned char>((key >> ((i & 7ULL) * 8ULL)) & 0xFFULL);
        unsigned char mix = static_cast<unsigned char>(((i * 0x9DULL) + 0x5AULL + ((key >> 40) & 0xFFULL)) & 0xFFULL);
        return static_cast<unsigned char>(k ^ mix);
    }

    constexpr void cipher(char* data, size_type size, key_type key) noexcept
    {
        for (size_type i = 0; i < size; ++i) {
            data[i] = static_cast<char>(static_cast<unsigned char>(data[i]) ^ keystream_byte(i, key));
        }
    }

    template <size_type N, key_type KEY>
    class obfuscator
    {
    public:
        constexpr obfuscator(const char* data) noexcept
        {
            for (size_type i = 0; i < N; ++i) {
                m_data[i] = data[i];
            }
            cipher(m_data, N, KEY);
        }

        constexpr const char* data() const noexcept { return &m_data[0]; }
        constexpr size_type size() const noexcept { return N; }
        constexpr key_type key() const noexcept { return KEY; }

    private:
        char m_data[N]{};
    };

    template <size_type N, key_type KEY>
    class stack_string
    {
    public:
        __attribute__((always_inline))
        explicit stack_string(const obfuscator<N, KEY>& obf) noexcept
        {
            const char* src = obf.data();
            key_type rk = KEY;
            __asm__ __volatile__("" : "+r"(rk), "+r"(src) : : "memory");
            for (size_type i = 0; i < N; ++i) {
                m_buf[i] = static_cast<char>(static_cast<unsigned char>(src[i]) ^ keystream_byte(i, rk));
            }
            if (N > 0) m_buf[N - 1] = '\0';
        }

        stack_string(const stack_string&) = delete;
        stack_string& operator=(const stack_string&) = delete;

        __attribute__((always_inline))
        ~stack_string() noexcept
        {
            secure_wipe(m_buf, static_cast<size_t>(N));
        }

        __attribute__((always_inline)) const char* c_str() const noexcept { return m_buf; }
        __attribute__((always_inline)) char* data() noexcept { return m_buf; }
        __attribute__((always_inline)) operator const char*() const noexcept { return m_buf; }
        __attribute__((always_inline)) operator char*() noexcept { return m_buf; }
        __attribute__((always_inline)) std::string str() const { return std::string(m_buf, (N > 0) ? (N - 1) : 0); }
        __attribute__((always_inline)) operator std::string() const { return str(); }
        __attribute__((always_inline)) constexpr size_type size() const noexcept { return N; }

    private:
        char m_buf[N];
    };

    struct TlsStringRing
    {
        static constexpr size_t kSlots   = 128;
        static constexpr size_t kSlotCap = 256;

        char   slots[kSlots][kSlotCap]{};
        size_t slot_len[kSlots]{};
        size_t cursor = 0;
        std::string overflow_buf;

        ~TlsStringRing() noexcept
        {
            scrub();
        }

        void scrub() noexcept
        {
            for (size_t i = 0; i < kSlots; ++i) {
                if (slot_len[i] > 0) {
                    secure_wipe(slots[i], slot_len[i]);
                    slot_len[i] = 0;
                }
            }
            if (!overflow_buf.empty()) {
                secure_wipe(&overflow_buf[0], overflow_buf.size());
                overflow_buf.clear();
            }
            cursor = 0;
        }

        template <size_type N, key_type KEY>
        char* decrypt_into_slot(const obfuscator<N, KEY>& obf) noexcept
        {
            const char* src = obf.data();
            key_type rk = KEY;
            __asm__ __volatile__("" : "+r"(rk), "+r"(src) : : "memory");
            if (N <= kSlotCap) {
                size_t idx = cursor;
                cursor = (cursor + 1) & (kSlots - 1);
                if (slot_len[idx] > 0) {
                    secure_wipe(slots[idx], slot_len[idx]);
                }
                char* dst = slots[idx];
                for (size_type i = 0; i < N; ++i) {
                    dst[i] = static_cast<char>(static_cast<unsigned char>(src[i]) ^ keystream_byte(i, rk));
                }
                if (N > 0) dst[N - 1] = '\0';
                slot_len[idx] = static_cast<size_t>(N);
                return dst;
            }
            if (!overflow_buf.empty()) {
                secure_wipe(&overflow_buf[0], overflow_buf.size());
            }
            overflow_buf.resize(static_cast<size_t>(N));
            for (size_type i = 0; i < N; ++i) {
                overflow_buf[static_cast<size_t>(i)] =
                    static_cast<char>(static_cast<unsigned char>(src[i]) ^ keystream_byte(i, rk));
            }
            if (N > 0) overflow_buf[static_cast<size_t>(N - 1)] = '\0';
            return &overflow_buf[0];
        }
    };

    inline TlsStringRing& tls_ring() noexcept
    {
        thread_local TlsStringRing ring;
        return ring;
    }

    inline void scrub_tls_strings() noexcept
    {
        tls_ring().scrub();
    }

    struct ephemeral_str_ref
    {
        char* ptr;
        __attribute__((always_inline)) operator char*() const noexcept { return ptr; }
        __attribute__((always_inline)) operator const char*() const noexcept { return ptr; }
        __attribute__((always_inline)) operator std::string() const { return ptr ? std::string(ptr) : std::string(); }
        __attribute__((always_inline)) const char* c_str() const noexcept { return ptr ? ptr : ""; }
    };

    template <size_type N, key_type KEY = AY_OBFUSCATE_DEFAULT_KEY>
    constexpr auto make_obfuscator(const char(&data)[N]) noexcept
    {
        return obfuscator<N, KEY>(data);
    }
}

#define OBF_STACK_KEY(data, key) \
    ([]() noexcept { \
        constexpr auto _ay_n = sizeof(data) / sizeof(data[0]); \
        static constexpr auto _ay_obf = ay::make_obfuscator<_ay_n, (key)>(data); \
        return ay::stack_string<_ay_n, (key)>(_ay_obf); \
    }())

#define OBF_STACK(data) OBF_STACK_KEY(data, AY_OBFUSCATE_DEFAULT_KEY)

#define OBFUSCATE_KEY(data, key) \
    ([]() noexcept -> ay::ephemeral_str_ref { \
        static_assert(sizeof(decltype(key)) == sizeof(ay::key_type), "key must be a 64 bit unsigned integer"); \
        static_assert((key) >= (1ull << 56), "key must span all 8 bytes"); \
        constexpr auto _ay_n = sizeof(data) / sizeof(data[0]); \
        static constexpr auto _ay_obf = ay::make_obfuscator<_ay_n, (key)>(data); \
        return ay::ephemeral_str_ref{ ay::tls_ring().decrypt_into_slot(_ay_obf) }; \
    }())

#define OBFUSCATE(data) OBFUSCATE_KEY(data, AY_OBFUSCATE_DEFAULT_KEY)

#ifndef OBF_STR
#define OBF_STR(data) ((const char*)OBFUSCATE(data))
#endif

#ifndef OBF_SCRUB_TLS
#define OBF_SCRUB_TLS() ay::scrub_tls_strings()
#endif
