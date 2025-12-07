#ifndef CORE_MEMORY_HPP
#define CORE_MEMORY_HPP

/* ========================================================================= */

#include "coroutine.hpp"
#include "ptr.hpp"

/* ========================================================================= */

namespace core {
namespace mem {

/**
 * @brief Sets the bytes of the block of memory pointed by pointer to the zero.
 * @param ptr Pointer to the block of memory to fill.
 * @param n Number of bytes to be set to the value.
 */
template<typename T>
inline void zero(T *ptr, u64 n);

/**
 * @brief Sets the integrity of bytes of the block of memory pointed by ptr to the zero.
 * @param ptr Pointer to the block of memory to fill.
 */
template<typename T>
void zero(Pointer<T>& ptr);

/**
 * @brief Sets the first n bytes of the block of memory pointed by ptr to the zero.
 * @param ptr Pointer to the block of memory to fill.
 * @param n Number of bytes to be set to the value.
 */
template<typename T>
void zero(Pointer<T>& ptr, u64 n);

/**
 * @brief Sets the bytes of the block of memory pointed by pointer to the specified value.
 * @param ptr Pointer to the block of memory to fill.
 * @param n Number of bytes to be set to the value.
 * @param value Value to be set.
 */
template<typename T>
void fill(T* ptr, u64 n, const T& value);

/**
 * @brief Sets the integrity of bytes of the block of memory pointed by ptr to the specified value.
 * @param ptr Pointer to the block of memory to fill.
 * @param value Value to be set.
 */
template<typename T>
void fill(Pointer<T>& ptr, const T& value);

/**
 * @brief Sets the integrity of bytes of the block of memory pointed by ptr to the specified value.
 * @param ptr Pointer to the block of memory to fill.
 * @param value Value to be set.
 */
template<typename T>
void fill(Pointer<T>& ptr, const T& value);

/**
 * @brief Sets the first n bytes of the block of memory pointed by ptr to the specified value.
 * @param ptr Pointer to the block of memory to fill.
 * @param n Number of bytes to be set to the value.
 * @param value Value to be set.
 */
template<typename T>
void fill(Pointer<T>& ptr, u64 n, const T& value);

/**
 * @brief Sets the first n bytes of the block of memory pointed by ptr to the specified value.
 * @param ptr Pointer to the block of memory to fill.
 * @param n Number of bytes to be set to the value.
 * @param value Value to be set.
 */
template<typename T>
void fill(Pointer<T>& ptr, u64 n, const T& value);

/**
 * @brief Copies n bytes from the memory area src to the memory area dest.
 * @param dest Pointer to the destination array where the content is to be copied.
 * @param n Number of bytes to copy.
 * @param src Pointer to the source of data to be copied.
 */
template<typename T>
void copy(T* dest, u64 n, const T *src);

/**
 * @brief Copies integrity of bytes from the memory area src to the memory area dest.
 * @param dest Pointer to the destination array where the content is to be copied.
 * @param src Pointer to the source of data to be copied.
 */
template<typename T>
void copy(Pointer<T>& dest, const T *src);

/**
 * @brief Copies integrity of bytes from the memory area src to the memory area dest.
 * @param dest Pointer to the destination array where the content is to be copied.
 * @param src Pointer to the source of data to be copied.
 */
template<typename T>
void copy(Pointer<T>& dest, const Pointer<T>& src);

/**
 * @brief Copies n bytes from the memory area src to the memory area dest.
 * @param dest Pointer to the destination array where the content is to be copied.
 * @param n Number of bytes to copy.
 * @param src Pointer to the source of data to be copied.
 */
template<typename T>
void copy(Pointer<T>& dest, u64 n, const T *src);

/**
 * @brief Copies n bytes from the memory area src to the memory area dest.
 * @param dest Pointer to the destination array where the content is to be copied.
 * @param n Number of bytes to copy.
 * @param src Pointer to the source of data to be copied.
 */
template<typename T>
void copy(Pointer<T>& dest, u64 n, const Pointer<T>& src);

/**
 * @brief Compares the first n bytes of the block of memory pointed by ptr1 to the block of memory pointed by ptr2.
 * @param ptr1 Pointer to the first block of memory.
 * @param ptr2 Pointer to the second block of memory.
 * @param n Number of bytes to compare.
 * @return An integral value indicating the relationship between the content.
 */
template<typename T>
int cmp(const T* ptr1, const T* ptr2, u64 n);

/**
 * @brief Compares the integrity of bytes of the block of memory pointed by ptr1 to the block of memory pointed by ptr2.
 * @param ptr1 Pointer to the first block of memory.
 * @param ptr2 Pointer to the second block of memory.
 * @param n Number of bytes to compare.
 * @return An integral value indicating the relationship between the content.
 */
template<typename T>
int cmp(const Pointer<T>& ptr1, const T* ptr2);

/**
 * @brief Compares the integrity of bytes of the block of memory pointed by ptr1 to the block of memory pointed by ptr2.
 * @param ptr1 Pointer to the first block of memory.
 * @param ptr2 Pointer to the second block of memory.
 * @param n Number of bytes to compare.
 * @return An integral value indicating the relationship between the content.
 */
template<typename T>
int cmp(const Pointer<T>& ptr1, const Pointer<T>& ptr2);

/**
 * @brief Compares the first n bytes of the block of memory pointed by ptr1 to the block of memory pointed by ptr2.
 * @param ptr1 Pointer to the first block of memory.
 * @param ptr2 Pointer to the second block of memory.
 * @param n Number of bytes to compare.
 * @return An integral value indicating the relationship between the content.
 */
template<typename T>
int cmp(const Pointer<T>& ptr1, const T* ptr2, u64 n);

/**
 * @brief Compares the first n bytes of the block of memory pointed by ptr1 to the block of memory pointed by ptr2.
 * @param ptr1 Pointer to the first block of memory.
 * @param ptr2 Pointer to the second block of memory.
 * @param n Number of bytes to compare.
 * @return An integral value indicating the relationship between the content.
 */
template<typename T>
int cmp(const Pointer<T>& ptr1, const Pointer<T>& ptr2, u64 n);

/**
 * @brief Calculates the sum of the integrity of 8-bit integers in the memory block pointed by src.
 * @param src Pointer to the memory block.
 * @param n Number of 8-bit integers to sum.
 * @return The sum of the u8.
 */
u8 sum_u8(const Pointer<u8>& src);

/**
 * @brief Calculates the sum of the first n 8-bit integers in the memory block pointed by src.
 * @param src Pointer to the memory block.
 * @param n Number of 8-bit integers to sum.
 * @return The sum of the u8.
 */
u8 sum_u8(const Pointer<u8>& src, u64 n);

/**
 * @brief Calculates the sum of the integrity of 16-bit integers in the memory block pointed by src.
 * @param src Pointer to the memory block.
 * @param n Number of 16-bit integers to sum.
 * @return The sum of the u16.
 */
u16 sum_u16(const Pointer<u16>& src);

/**
 * @brief Calculates the sum of the first n 16-bit integers in the memory block pointed by src.
 * @param src Pointer to the memory block.
 * @param n Number of 16-bit integers to sum.
 * @return The sum of the u16.
 */
u16 sum_u16(const Pointer<u16>& src, u64 n);

/**
 * @brief Calculates the sum of the integrity of 32-bit integers in the memory block pointed by src.
 * @param src Pointer to the memory block.
 * @param n Number of 32-bit integers to sum.
 * @return The sum of the u32.
 */
u32 sum_u32(const Pointer<u32>& src);

/**
 * @brief Calculates the sum of the first n 32-bit integers in the memory block pointed by src.
 * @param src Pointer to the memory block.
 * @param n Number of 32-bit integers to sum.
 * @return The sum of the u32.
 */
u32 sum_u32(const Pointer<u32>& src, u64 n);

/**
 * @brief Calculates the sum of the integrity 64-bit integers in the memory block pointed by src.
 * @param src Pointer to the memory block.
 * @param n Number of 64-bit integers to sum.
 * @return The sum of the u64.
 */
u64 sum_u64(const Pointer<u64>& src, u64 n);

/**
 * @brief Calculates the sum of the first n 64-bit integers in the memory block pointed by src.
 * @param src Pointer to the memory block.
 * @param n Number of 64-bit integers to sum.
 * @return The sum of the u64.
 */
u64 sum_u64(const Pointer<u64>& src, u64 n);

} /* namespace mem */
} /* namespace core */

/* ========================================================================= */

namespace core {
namespace str {

/**
 * @brief Calculates the length of a C-style string.
 * @param str The C-style string.
 * @return The length of the string.
 */
u64 len(const char *str) noexcept;

/**
 * @brief Calculates the length of a string stored in a Pointer.
 * @param str The Pointer containing the string.
 * @return The length of the string.
 */
u64 len(const Pointer<char> &str) noexcept;

/**
 * @brief Copies a C-style string.
 * @param dest Pointer to the destination array where the content is to be copied.
 * @param src Pointer to the source of data to be copied.
 */
void copy(char *dest, const char *src) noexcept;

/**
 * @brief Copies a string stored in a Pointer.
 * @param dest The destination Pointer.
 * @param src The source Pointer.
 */
void copy(Pointer<char> &dest, const Pointer<char> &src) noexcept;

/**
 * @brief Copies a C-style string to a Pointer.
 * @param dest The destination Pointer.
 * @param src Pointer to the source of data to be copied.
 */
void copy(Pointer<char> &dest, const char *src) noexcept;

/**
 * @brief Copies a C-style string with a specified size.
 * @param dest Pointer to the destination array where the content is to be copied.
 * @param n Number of bytes to copy.
 * @param src Pointer to the source of data to be copied.
 */
void copy(char *dest, u64 n, const char *src) noexcept;

/**
 * @brief Copies a string stored in a Pointer with a specified size.
 * @param dest The destination Pointer.
 * @param n Number of bytes to copy.
 * @param src The source Pointer.
 */
void copy(Pointer<char> &dest, u64 n, const Pointer<char> &src) noexcept;

/**
 * @brief Copies a C-style string to a Pointer with a specified size.
 * @param dest The destination Pointer.
 * @param n Number of bytes to copy.
 * @param src Pointer to the source of data to be copied.
 */
void copy(Pointer<char> &dest, u64 n, const char *src) noexcept;

/**
 * @brief Compares two C-style strings.
 * @param str1 Pointer to the first string.
 * @param str2 Pointer to the second string.
 * @return An integral value indicating the relationship between the strings.
 */
int cmp(const char *str1, const char *str2) noexcept;

/**
 * @brief Compares two strings stored in Pointer.
 * @param str1 The first Pointer containing the string.
 * @param str2 The second Pointer containing the string.
 * @return An integral value indicating the relationship between the strings.
 */
int cmp(const Pointer<char> &str1, const Pointer<char> &str2) noexcept;

/**
 * @brief Compares a string stored in a Pointer with a C-style string.
 * @param str1 The Pointer containing the string.
 * @param str2 Pointer to the C-style string.
 * @return An integral value indicating the relationship between the strings.
 */
int cmp(const Pointer<char> &str1, const char *str2) noexcept;

/**
 * @brief Compares the first n characters of two C-style strings.
 * @param str1 Pointer to the first string.
 * @param str2 Pointer to the second string.
 * @param n Number of characters to compare.
 * @return An integral value indicating the relationship between the strings.
 */
int cmp(const char *str1, const char *str2, u64 n) noexcept;

/**
 * @brief Compares the first n characters of two strings stored in Pointer.
 * @param str1 The first Pointer containing the string.
 * @param str2 The second Pointer containing the string.
 * @param n Number of characters to compare.
 * @return An integral value indicating the relationship between the strings.
 */
int cmp(const Pointer<char> &str1, const Pointer<char> &str2, u64 n) noexcept;

/**
 * @brief Compares the first n characters of a string stored in a Pointer with a C-style string.
 * @param str1 The Pointer containing the string.
 * @param str2 Pointer to the C-style string.
 * @param n Number of characters to compare.
 * @return An integral value indicating the relationship between the strings.
 */
int cmp(const Pointer<char> &str1, const char *str2, u64 n) noexcept;

/**
 * @brief Concatenates two C-style strings.
 * @param dest Pointer to the destination array where the content is to be concatenated.
 * @param src Pointer to the source of data to be concatenated.
 */
void cat(char *dest, const char *src) noexcept;

/**
 * @brief Concatenates a string stored in a Pointer.
 * @param dest The destination Pointer.
 * @param src The source Pointer.
 */
void cat(Pointer<char> &dest, const Pointer<char> &src) noexcept;

/**
 * @brief Concatenates a C-style string to a Pointer.
 * @param dest The destination Pointer.
 * @param src Pointer to the source of data to be concatenated.
 */
void cat(Pointer<char> &dest, const char *src) noexcept;

/**
 * @brief Converts a string stored in a Pointer to a 16-bit signed integer.
 * @param str The Pointer containing the string.
 * @param base The base of the number (2 to 36).
 * @return The 16-bit signed integer value.
 */
s16 to_s16(const Pointer<char> &str, int base = 10) noexcept;

/**
 * @brief Converts a string stored in a Pointer to a 32-bit signed integer.
 * @param str The Pointer containing the string.
 * @param base The base of the number (2 to 36).
 * @return The 32-bit signed integer value.
 */
s32 to_s32(const Pointer<char> &str, int base = 10) noexcept;

/**
 * @brief Converts a string stored in a Pointer to a 64-bit signed integer.
 * @param str The Pointer containing the string.
 * @param base The base of the number (2 to 36).
 * @return The 64-bit signed integer value.
 */
s64 to_s64(const Pointer<char> &str, int base = 10) noexcept;

/**
 * @brief Converts a string stored in a Pointer to a 16-bit unsigned integer.
 * @param str The Pointer containing the string.
 * @param base The base of the number (2 to 36).
 * @return The 16-bit unsigned integer value.
 */
u16 to_u16(const Pointer<char> &str, int base = 10) noexcept;

/**
 * @brief Converts a string stored in a Pointer to a 32-bit unsigned integer.
 * @param str The Pointer containing the string.
 * @param base The base of the number (2 to 36).
 * @return The 32-bit unsigned integer value.
 */
u32 to_u32(const Pointer<char> &str, int base = 10) noexcept;

/**
 * @brief Converts a string stored in a Pointer to a 64-bit unsigned integer.
 * @param str The Pointer containing the string.
 * @param base The base of the number (2 to 36).
 * @return The 64-bit unsigned integer value.
 */
u64 to_u64(const Pointer<char> &str, int base = 10) noexcept;

/**
 * @brief Converts a string stored in a Pointer to an 8-bit unsigned integer in big-endian format.
 * @param str The Pointer containing the string.
 * @param base The base of the number (2 to 36).
 * @return The 8-bit unsigned integer value in big-endian format.
 */
u8 to_u8be(const Pointer<char> &str, int base = 10) noexcept;

/**
 * @brief Converts a string stored in a Pointer to a 16-bit unsigned integer in big-endian format.
 * @param str The Pointer containing the string.
 * @param base The base of the number (2 to 36).
 * @return The 16-bit unsigned integer value in big-endian format.
 */
u16 to_u16be(const Pointer<char> &str, int base = 10) noexcept;

/**
 * @brief Converts a string stored in a Pointer to a 32-bit unsigned integer in big-endian format.
 * @param str The Pointer containing the string.
 * @param base The base of the number (2 to 36).
 * @return The 32-bit unsigned integer value in big-endian format.
 */
u32 to_u32be(const Pointer<char> &str, int base = 10) noexcept;

/**
 * @brief Converts a string stored in a Pointer to a 64-bit unsigned integer in big-endian format.
 * @param str The Pointer containing the string.
 * @param base The base of the number (2 to 36).
 * @return The 64-bit unsigned integer value in big-endian format.
 */
u64 to_u64be(const Pointer<char> &str, int base = 10) noexcept;

/**
 * @brief Converts a string stored in a Pointer to an 8-bit signed integer in big-endian format.
 * @param str The Pointer containing the string.
 * @param base The base of the number (2 to 36).
 * @return The 8-bit signed integer value in big-endian format.
 */
s8 to_s8be(const Pointer<char> &str, int base = 10) noexcept;

/**
 * @brief Converts a string stored in a Pointer to a 16-bit signed integer in big-endian format.
 * @param str The Pointer containing the string.
 * @param base The base of the number (2 to 36).
 * @return The 16-bit signed integer value in big-endian format.
 */
s16 to_s16be(const Pointer<char> &str, int base = 10) noexcept;

/**
 * @brief Converts a string stored in a Pointer to a 32-bit signed integer in big-endian format.
 * @param str The Pointer containing the string.
 * @param base The base of the number (2 to 36).
 * @return The 32-bit signed integer value in big-endian format.
 */
s32 to_s32be(const Pointer<char> &str, int base = 10) noexcept;

/**
 * @brief Converts a string stored in a Pointer to a 64-bit signed integer in big-endian format.
 * @param str The Pointer containing the string.
 * @param base The base of the number (2 to 36).
 * @return The 64-bit signed integer value in big-endian format.
 */
s64 to_s64be(const Pointer<char> &str, int base = 10) noexcept;

/**
 * @brief Converts a string stored in a Pointer to an 8-bit unsigned integer in little-endian format.
 * @param str The Pointer containing the string.
 * @param base The base of the number (2 to 36).
 * @return The 8-bit unsigned integer value in little-endian format.
 */
u8 to_u8le(const Pointer<char> &str, int base = 10) noexcept;

/**
 * @brief Converts a string stored in a Pointer to a 16-bit unsigned integer in little-endian format.
 * @param str The Pointer containing the string.
 * @param base The base of the number (2 to 36).
 * @return The 16-bit unsigned integer value in little-endian format.
 */
u16 to_u16le(const Pointer<char> &str, int base = 10) noexcept;

/**
 * @brief Converts a string stored in a Pointer to a 32-bit unsigned integer in little-endian format.
 * @param str The Pointer containing the string.
 * @param base The base of the number (2 to 36).
 * @return The 32-bit unsigned integer value in little-endian format.
 */
u32 to_u32le(const Pointer<char> &str, int base = 10) noexcept;

/**
 * @brief Converts a string stored in a Pointer to a 64-bit unsigned integer in little-endian format.
 * @param str The Pointer containing the string.
 * @param base The base of the number (2 to 36).
 * @return The 64-bit unsigned integer value in little-endian format.
 */
u64 to_u64le(const Pointer<char> &str, int base = 10) noexcept;

/**
 * @brief Converts a string stored in a Pointer to an 8-bit signed integer in little-endian format.
 * @param str The Pointer containing the string.
 * @param base The base of the number (2 to 36).
 * @return The 8-bit signed integer value in little-endian format.
 */
s8 to_s8le(const Pointer<char> &str, int base = 10) noexcept;

/**
 * @brief Converts a string stored in a Pointer to a 16-bit signed integer in little-endian format.
 * @param str The Pointer containing the string.
 * @param base The base of the number (2 to 36).
 * @return The 16-bit signed integer value in little-endian format.
 */
s16 to_s16le(const Pointer<char> &str, int base = 10) noexcept;

/**
 * @brief Converts a string stored in a Pointer to a 32-bit signed integer in little-endian format.
 * @param str The Pointer containing the string.
 * @param base The base of the number (2 to 36).
 * @return The 32-bit signed integer value in little-endian format.
 */
s32 to_s32le(const Pointer<char> &str, int base = 10) noexcept;

/**
 * @brief Converts a string stored in a Pointer to a 64-bit signed integer in little-endian format.
 * @param str The Pointer containing the string.
 * @param base The base of the number (2 to 36).
 * @return The 64-bit signed integer value in little-endian format.
 */
s64 to_s64le(const Pointer<char> &str, int base = 10) noexcept;

/**
 * @brief Converts a string stored in a Pointer to a 32-bit floating point number.
 * @param str The Pointer containing the string.
 * @return The 32-bit floating point number value.
 */
f32 to_f32(const Pointer<char> &str) noexcept;

/**
 * @brief Converts a string stored in a Pointer to a 64-bit floating point number.
 * @param str The Pointer containing the string.
 * @return The 64-bit floating point number value.
 */
f64 to_f64(const Pointer<char> &str) noexcept;

/**
 * @brief Converts a string stored in a Pointer to a long double.
 * @param str The Pointer containing the string.
 * @return The long double value.
 */
ld to_ld(const Pointer<char> &str) noexcept;

} /* namespace str */
} /* namespace core */

/* ========================================================================= */

#include "memory.inl"

/* ========================================================================= */

#endif // CORE_MEMORY_HPP
