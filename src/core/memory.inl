#include "ptr.hpp"
#include <string.h>
#include <stdlib.h>

/* ========================================================================= */

namespace core {
namespace mem {

    template<typename T>
    inline void zero(T *ptr, u64 n) {
        ::memset(ptr, 0, sizeof(T) * n);
    }

    template<typename T>
    inline void zero(Pointer<T>& ptr) {
        ::memset(ptr.get(), 0, sizeof(T) * ptr.size());
    }

    template<typename T>
    inline void zero(Pointer<T>& ptr, u64 n) {
        u64 limit = (n < ptr.size()) ? n : ptr.size();
        ::memset(ptr.get(), 0, sizeof(T) * limit);
    }

    template<typename T>
    void fill(T* ptr, u64 n, const T& value) {
        for (u64 i = 0; i < n; ++i) {
            ptr[i] = value;
        }
    }

    template<typename T>
    inline void fill(Pointer<T>& ptr, const T& value) {
        for (u64 i = 0; i < ptr.size(); ++i) {
            ptr[i] = value;
        }
    }

    template<typename T>
    inline void fill(Pointer<T>& ptr, u64 n, const T& value) {
        u64 size = ptr.size();
        u64 limit = (n < size) ? n : size;
        for (u64 i = 0; i < limit; ++i) {
            ptr[i] = value;
        }
    }

    template<typename T>
    inline void copy(T* dest, u64 n, const T* src) {
        ::memcpy(dest, src, sizeof(T) * n);
    }

    template<typename T>
    inline void copy(Pointer<T>& dest, const T* src) {
        ::memcpy(dest.get(), src, sizeof(T) * dest.size());
    }

    template<typename T>
    inline void copy(Pointer<T>& dest, const Pointer<T>& src) {
        u64 limit = (src.size() < dest.size()) ? src.size() : dest.size();
        ::memcpy(dest.get(), src.get(), sizeof(T) * limit);
    }

    template<typename T>
    inline void copy(Pointer<T>& dest, u64 n, const T* src) {
        u64 limit = (n < dest.size()) ? n : dest.size();
        ::memcpy(dest.get(), src, sizeof(T) * limit);
    }

    template<typename T>
    inline void copy(Pointer<T>& dest, u64 n, const Pointer<T>& src) {
        u64 size = dest.size();
        u64 srcSize = src.size();
        u64 limit = (n < size && n < srcSize) ? n : ((size < srcSize) ? size : srcSize);
        ::memcpy(dest.get(), src.get(), sizeof(T) * limit);
    }

    template<typename T>
    inline int cmp(const T* ptr1, const T* ptr2, u64 n) {
        return ::memcmp(ptr1, ptr2, sizeof(T) * n);
    }

    template<typename T>
    inline int cmp(const Pointer<T>& ptr1, const T* ptr2) {
        return ::memcmp(ptr1.get(), ptr2, sizeof(T) * ptr1.size());
    }

    template<typename T>
    inline int cmp(const Pointer<T>& ptr1, const Pointer<T>& ptr2) {
        u64 size = ::min(ptr1.size(), ptr2.size());
        int result = ::memcmp(ptr1.get(), ptr2.get(), sizeof(T) * size);
        if (result == 0) {
            return (ptr1.size() == ptr2.size()) ? 0 : (ptr1.size() < ptr2.size() ? -1 : 1);
        }
        return result;
    }

    template<typename T>
    inline int cmp(const Pointer<T>& ptr1, const T* ptr2, u64 n) {
        u64 limit = (n < ptr1.size()) ? n : ptr1.size();
        return ::memcmp(ptr1.get(), ptr2, sizeof(T) * limit);
    }

    template<typename T>
    inline int cmp(const Pointer<T>& ptr1, const Pointer<T>& ptr2, u64 n) {
        u64 size1 = ptr1.size();
        u64 size2 = ptr2.size();
        u64 limit = (n < size1 && n < size2) ? n : ((size1 < size2) ? size1 : size2);
        int result = ::memcmp(ptr1.get(), ptr2.get(), sizeof(T) * limit);
        if (result == 0) {
            return (size1 == size2) ? 0 : (size1 < size2 ? -1 : 1);
        }
        return result;
    }

    template<typename T>
    inline u8 sum_u8(const Pointer<T>& src) {
        u8 sum = 0;
        for (u64 i = 0; i < src.size(); ++i) {
            sum += static_cast<u8>(src[i]);
        }
        return sum;
    }

    template<typename T>
    inline u8 sum_u8(const Pointer<T>& src, u64 n) {
        u8 sum = 0;
        u64 limit = (n < src.size()) ? n : src.size();
        for (u64 i = 0; i < limit; ++i) {
            sum += static_cast<u8>(src[i]);
        }
        return sum;
    }

    template<typename T>
    inline u16 sum_u16(const Pointer<T>& src) {
        u16 sum = 0;
        for (u64 i = 0; i < src.size(); ++i) {
            sum += static_cast<u16>(src[i]);
        }
        return sum;
    }

    template<typename T>
    inline u16 sum_u16(const Pointer<T>& src, u64 n) {
        u16 sum = 0;
        u64 limit = (n < src.size()) ? n : src.size();
        for (u64 i = 0; i < limit; ++i) {
            sum += static_cast<u16>(src[i]);
        }
        return sum;
    }

    template<typename T>
    inline u32 sum_u32(const Pointer<T>& src) {
        u32 sum = 0;
        for (u64 i = 0; i < src.size(); ++i) {
            sum += static_cast<u32>(src[i]);
        }
        return sum;
    }

    template<typename T>
    inline u32 sum_u32(const Pointer<T>& src, u64 n) {
        u32 sum = 0;
        u64 limit = (n < src.size()) ? n : src.size();
        for (u64 i = 0; i < limit; ++i) {
            sum += static_cast<u32>(src[i]);
        }
        return sum;
    }

    template<typename T>
    inline u64 sum_u64(const Pointer<T>& src) {
        u64 sum = 0;
        for (u64 i = 0; i < src.size(); ++i) {
            sum += static_cast<u64>(src[i]);
        }
        return sum;
    }

    template<typename T>
    inline u64 sum_u64(const Pointer<T>& src, u64 n) {
        u64 sum = 0;
        u64 limit = (n < src.size()) ? n : src.size();
        for (u64 i = 0; i < limit; ++i) {
            sum += static_cast<u64>(src[i]);
        }
        return sum;
    }

} /* namespace mem */
} /* namespace core */

/* ========================================================================= */

namespace core {
namespace str {

    inline u64 len(const char *str) noexcept {
        return ::strlen(str);
    }

    inline u64 len(const Pointer<char> &str) noexcept {
        return len(str.get());
    }

    inline void copy(char *dest, const char *src) noexcept {
        ::strcpy(dest, src);
    }

    inline void copy(Pointer<char> &dest, const Pointer<char> &src) noexcept {
        copy(dest.get(), src.get());
    }

    inline void copy(Pointer<char> &dest, const char *src) noexcept {
        copy(dest.get(), src);
    }

    inline void copy(char *dest, u64 n, const char *src) noexcept {
        ::strncpy(dest, src, n);
        dest[n] = '\0';
    }

    inline void copy(Pointer<char> &dest, u64 n, const Pointer<char> &src) noexcept {
        copy(dest.get(), n, src.get());
    }

    inline void copy(Pointer<char> &dest, u64 n, const char *src) noexcept {
        copy(dest.get(), n, src);
    }

    inline int cmp(const char *str1, const char *str2) noexcept {
        return ::strcmp(str1, str2);
    }

    inline int cmp(const Pointer<char> &str1, const Pointer<char> &str2) noexcept {
        return cmp(str1.get(), str2.get());
    }

    inline int cmp(const Pointer<char> &str1, const char *str2) noexcept {
        return cmp(str1.get(), str2);
    }

    inline int cmp(const char *str1, const char *str2, u64 num) noexcept {
        return ::strncmp(str1, str2, num);
    }

    inline int cmp(const Pointer<char> &str1, const Pointer<char> &str2, u64 num) noexcept {
        return cmp(str1.get(), str2.get(), num);
    }

    inline int cmp(const Pointer<char> &str1, const char *str2, u64 num) noexcept {
        return cmp(str1.get(), str2, num);
    }

    inline void cat(char *dest, const char *src) noexcept {
        ::strcat(dest, src);
    }

    inline void cat(Pointer<char> &dest, const Pointer<char> &src) noexcept {
        cat(dest.get(), src.get());
    }

    inline void cat(Pointer<char> &dest, const char *src) noexcept {
        cat(dest.get(), src);
    }

    inline s16 to_s16(const Pointer<char> &str, int base) noexcept {
        return static_cast<s16>(::strtol(str.get(), nullptr, base));
    }

    inline s32 to_s32(const Pointer<char> &str, int base) noexcept {
        return static_cast<s32>(::strtol(str.get(), nullptr, base));
    }

    inline s64 to_s64(const Pointer<char> &str, int base) noexcept {
        return static_cast<s64>(::strtoll(str.get(), nullptr, base));
    }

    inline u16 to_u16(const Pointer<char> &str, int base) noexcept {
        return static_cast<u16>(::strtoul(str.get(), nullptr, base));
    }

    inline u32 to_u32(const Pointer<char> &str, int base) noexcept {
        return static_cast<u32>(::strtoul(str.get(), nullptr, base));
    }

    inline u64 to_u64(const Pointer<char> &str, int base) noexcept {
        return static_cast<u64>(::strtoull(str.get(), nullptr, base));
    }

    inline u8 to_u8be(const Pointer<char> &str, int base) noexcept {
        return static_cast<u8>(::strtoul(str.get(), nullptr, base));
    }

    inline u16 to_u16be(const Pointer<char> &str, int base) noexcept {
        u16 result = 0;
        for (u64 i = 0; i < str.size(); ++i) {
            result = (result << 8) | static_cast<u16>(str[i]);
        }
        return result;
    }

    inline u32 to_u32be(const Pointer<char> &str, int base) noexcept {
        u32 result = 0;
        for (u64 i = 0; i < str.size(); ++i) {
            result = (result << 8) | static_cast<u32>(str[i]);
        }
        return result;
    }

    inline u64 to_u64be(const Pointer<char> &str, int base) noexcept {
        u64 result = 0;
        for (u64 i = 0; i < str.size(); ++i) {
            result = (result << 8) | static_cast<u64>(str[i]);
        }
        return result;
    }

    inline s8 to_s8be(const Pointer<char> &str, int base) noexcept {
        return static_cast<s8>(::strtol(str.get(), nullptr, base));
    }

    inline s16 to_s16be(const Pointer<char> &str, int base) noexcept {
        s16 result = 0;
        for (u64 i = 0; i < str.size(); ++i) {
            result = (result << 8) | static_cast<u16>(str[i]);
        }
        return result;
    }

    inline s32 to_s32be(const Pointer<char> &str, int base) noexcept {
        s32 result = 0;
        for (u64 i = 0; i < str.size(); ++i) {
            result = (result << 8) | static_cast<u32>(str[i]);
        }
        return result;
    }

    inline s64 to_s64be(const Pointer<char> &str, int base) noexcept {
        s64 result = 0;
        for (u64 i = 0; i < str.size(); ++i) {
            result = (result << 8) | static_cast<u64>(str[i]);
        }
        return result;
    }

    inline u8 to_u8le(const Pointer<char> &str, int base) noexcept {
        return static_cast<u8>(::strtoul(str.get(), nullptr, base));
    }

    inline u16 to_u16le(const Pointer<char> &str, int base) noexcept {
        u16 result = 0;
        for (u64 i = 0; i < str.size(); ++i) {
            result = result | (static_cast<u16>(str[i]) << (8 * i));
        }
        return result;
    }

    inline u32 to_u32le(const Pointer<char> &str, int base) noexcept {
        u32 result = 0;
        for (u64 i = 0; i < str.size(); ++i) {
            result = result | (static_cast<u32>(str[i]) << (8 * i));
        }
        return result;
    }

    inline u64 to_u64le(const Pointer<char> &str, int base) noexcept {
        u64 result = 0;
        for (u64 i = 0; i < str.size(); ++i) {
            result = result | (static_cast<u64>(str[i]) << (8 * i));
        }
        return result;
    }

    inline s8 to_s8le(const Pointer<char> &str, int base) noexcept {
        return static_cast<s8>(::strtol(str.get(), nullptr, base));
    }

    inline s16 to_s16le(const Pointer<char> &str, int base) noexcept {
        s16 result = 0;
        for (u64 i = 0; i < str.size(); ++i) {
            result = result | (static_cast<u16>(str[i]) << (8 * i));
        }
        return result;
    }

    inline s32 to_s32le(const Pointer<char> &str, int base) noexcept {
        s32 result = 0;
        for (u64 i = 0; i < str.size(); ++i) {
            result = result | (static_cast<u32>(str[i]) << (8 * i));
        }
        return result;
    }

    inline s64 to_s64le(const Pointer<char> &str, int base) noexcept {
        s64 result = 0;
        for (u64 i = 0; i < str.size(); ++i) {
            result = result | (static_cast<u64>(str[i]) << (8 * i));
        }
        return result;
    }

    inline f32 to_f32(const Pointer<char> &str) noexcept {
        return static_cast<f32>(::strtof(str.get(), nullptr));
    }

    inline f64 to_f64(const Pointer<char> &str) noexcept {
        return ::strtod(str.get(), nullptr);
    }

    inline ld to_ld(const Pointer<char> &str) noexcept {
        return ::strtold(str.get(), nullptr);
    }

} /* namespace str */
} /* namespace core */