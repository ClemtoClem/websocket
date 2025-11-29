#include "memory.hpp"

// Implementations for the string namespace functions
namespace core {
namespace string {

    inline bool to_bool(const string_t& buffer) {
        return buffer.size() > 0 && str::cmp(buffer.get(), "true") == 0;
    }

    inline char to_char(const string_t& buffer) {
        return buffer.empty() ? '\0' : buffer[0];
    }

    inline wchar_t to_wchar(const string_t& buffer) {
        return static_cast<wchar_t>(buffer.empty() ? L'\0' : buffer[0]);
    }

    inline u8 to_u8(const string_t& buffer) {
        return buffer.empty() ? 0 : static_cast<u8>(buffer[0]);
    }

    inline u16 to_u16(const string_t& buffer) {
        return buffer.empty() ? 0 : static_cast<u16>(str::to_u16(buffer.ptr()));
    }

    inline u32 to_u32(const string_t& buffer) {
        return buffer.empty() ? 0 : static_cast<u32>(str::to_u32(buffer.ptr()));
    }

    inline u64 to_u64(const string_t& buffer) {
        return buffer.empty() ? 0 : static_cast<u64>(str::to_u64(buffer.ptr()));
    }

    inline s8 to_s8(const string_t& buffer) {
        return buffer.empty() ? 0 : static_cast<s8>(buffer[0]);
    }

    inline s16 to_s16(const string_t& buffer) {
        return buffer.empty() ? 0 : static_cast<s16>(str::to_s16(buffer.ptr()));
    }

    inline s32 to_s32(const string_t& buffer) {
        return buffer.empty() ? 0 : static_cast<s32>(str::to_s32(buffer.ptr()));
    }

    inline s64 to_s64(const string_t& buffer) {
        return buffer.empty() ? 0 : static_cast<s64>(str::to_s64(buffer.ptr()));
    }

    inline f32 to_f32(const string_t& buffer) {
        return buffer.empty() ? 0.0f : str::to_f32(buffer.ptr());
    }

    inline f64 to_f64(const string_t& buffer) {
        return buffer.empty() ? 0.0 : str::to_f64(buffer.ptr());
    }

    inline ld to_lf(const string_t& buffer) {
        return buffer.empty() ? 0.0L : str::to_ld(buffer.ptr());
    }

    inline void* to_addr(const string_t& buffer) {
        return buffer.empty() ? nullptr : reinterpret_cast<void*>(str::to_u64(buffer.ptr()));
    }

} // namespace string
} // namespace core