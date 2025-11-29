#ifndef CORE_STRING_HPP
#define CORE_STRING_HPP

#include "vector.hpp"
#include "coroutine.hpp"
#include "ptr.hpp"
#include "function.hpp"

namespace core {

/**
 * @brief A simple string class.
 */
class string_t : public vector_t<char> {
public:
    /**
     * @brief Default constructor.
     */
    string_t() noexcept;

    /**
     * @brief Constructor from a char.
     * @param c The char.
     */
    string_t(const char& c) noexcept;

    /**
     * @brief Constructor from a C-style string.
     * @param str The C-style string.
     */
    string_t(const char* str) noexcept;

    /**
     * @brief Constructs a string_t from a C-style string with a specified size.
     * @param str The C-style string.
     * @param count Number of characters to copy of the string.
     * @param pos Begin index to copy string.
     */
    string_t(const char* str, u64 count, u64 pos = 0) noexcept;

    /**
     * @brief Constructs a string_t with a specified size filled with a character.
     * @param n The size of the string.
     * @param c The character to fill the string with.
     */
    string_t(const u64& n, char c) noexcept;

    /**
     * @brief Copy constructor.
     * @param other The string_t to copy from.
     */
    string_t(const string_t& other) noexcept;

    /**
     * @brief Copy constructor.
     * @param other The string_t to copy from.
     * @param count Number of characters to copy.
     * @param pos Begin index to copy string.
     */
    string_t(const string_t& other, u64 count, u64 pos = 0) noexcept;

    /**
     * @brief Constructs a string_t from a ptr_t to characters.
     * @param buffer The pointer to characters.
     */
    string_t(const ptr_t<char>& buffer) noexcept;

    /**
     * @brief Destructor.
     */
    ~string_t();

    /* --------------------------------------------------------------------- */

    /**
     * @brief Assignment operator.
     * @param other The c-string to copy from.
     * @return Reference to this string_t.
     */
    string_t& operator=(const char* other);

    /**
     * @brief Assignment operator.
     * @param other The string_t to copy from.
     * @return Reference to this string_t.
     */
    string_t& operator=(const string_t& other);

    /**
     * @brief Gets the C-style string.
     * @return The C-style string.
     */
    const char* get() const;

    /**
     * @brief Gets to char array pointer.
     * @return The pointer.
     */
    ptr_t<char>& ptr() const;

    /* --------------------------------------------------------------------- */

    /**
     * @brief Concatenates another string_t to this string_t.
     * @param oth The string_t to concatenate.
     * @return The concatenated string_t.
     */
    string_t operator+=(const string_t& oth);

    /**
     * @brief Equality operator.
     * @param oth The string_t to compare with.
     * @return True if this string_t is equal to the other.
     */
    bool operator==(const string_t& oth) const noexcept;

    /**
     * @brief Inequality operator.
     * @param oth The string_t to compare with.
     * @return True if this string_t is not equal to the other.
     */
    bool operator!=(const string_t& oth) const noexcept;

    /* --------------------------------------------------------------------- */

    /**
     * @brief Inserts a C-style string at a specified index.
     * @param index The index to insert at.
     * @param len The size of the string.
     * @param value The C-style string to insert.
     */
    void insert(const u64& index, const char* value, const u64& len) noexcept;

    /**
     * @brief Inserts a string_t at a specified index.
     * @param index The index to insert at.
     * @param value The string_t to insert.
     */
    void insert(const u64& index, const string_t& value) noexcept;

    /* --------------------------------------------------------------------- */

    /**
     * @brief Finds the positions of a substring in the string.
     * @param data The substring to find.
     * @param offset The starting index.
     * @return A ptr_t to the positions.
     */
    ptr_t<s32> find(const string_t& data, const u64& offset=0) const noexcept;

    /**
     * @brief Finds the positions of a character in the string.
     * @param data The character to find.
     * @param offset The starting index.
     * @return A ptr_t to the positions.
     */
    ptr_t<s32> find(const char& data, const u64& offset=0) const noexcept;

    /* --------------------------------------------------------------------- */

    /**
     * @brief Verify length of string
     */
    void verify_length() noexcept;

    /**
     * @brief Compares this string_t with another string_t.
     * @param other The string_t to compare with.
     * @return 1 if this string_t is greater, -1 if less, 0 if equal.
     */
    s32 compare(const string_t& other) const noexcept;

    /**
     * @brief Extracts a substring from the string.
     * @param offset The starting index.
     * @param len The length of the substring.
     * @return The substring.
     */
    string_t sub(const u64& offset, const u64& len) const noexcept;

    /**
     * @brief Reverses the string.
     * @return The reversed string_t.
     */
    string_t reverse() const noexcept;

    /**
     * @brief Replaces characters in the string based on a function.
     * @param func The function to determine replacement.
     * @param targ The replacement character.
     * @return The modified string_t.
     */
    string_t replace(function_t<bool(char)> func, const char& targ) const noexcept;

    /**
     * @brief Sorts the string using a comparison function.
     * @param func The comparison function.
     * @return The sorted string_t.
     */
    string_t sort(function_t<bool(char, char)> func) const noexcept;

    /* --------------------------------------------------------------------- */

    /**
     * @brief Concatenates two strings
     * @param str1 The string_t to copy.
     * @param str2 The string_t to concatenate after first.
     * @return The concatenated string_t.
     */
    friend string_t operator+(const string_t& str1, const string_t& str2);

    /**
     * @brief Concatenates two strings
     * @param str1 The c-string to copy.
     * @param str2 The string_t to concatenate after first.
     * @return The concatenated string_t.
     */
    friend string_t operator+(const char* str1, const string_t& str2);

    /**
     * @brief Concatenates two strings
     * @param str1 The string_t to copy.
     * @param str2 The c-string to concatenate after first.
     * @return The concatenated string_t.
     */
    friend string_t operator+(const string_t& str1, const char* str2);

    /**
     * @brief Equality operator.
     * @param str1 The first string_t to compare.
     * @param str2 The c-string to compare with first.
     * @return True if these strings are equal.
     */
    friend bool operator==(const string_t& str1, const char* str2);

    /**
     * @brief Equality operator.
     * @param str1 The c-string to compare.
     * @param str2 The string_t to compare with first.
     * @return True if these strings are equal.
     */
    friend bool operator==(const char* str1, const string_t& str2);

    /**
     * @brief Inequality operator.
     * @param str1 The first string_t to compare.
     * @param str2 The c-string to compare with first.
     * @return True if these strings are not equal.
     */
    friend bool operator!=(const string_t& str1, const char* str2);

    /**
     * @brief Inequality operator.
     * @param str1 The first c-string to compare.
     * @param str2 The string_t to compare with first.
     * @return True if these strings are not equal.
     */
    friend bool operator!=(const char* str1, const string_t& str2);
};

namespace string {

    /**
     * @brief Checks if a character is a hexadecimal digit.
     * @param c The character to check.
     * @return True if the character is a hexadecimal digit, false otherwise.
     */
    constexpr bool is_hex(char c) {
        return ((c>='0' && c<='9') ||(c>='A' && c<='F') || (c>='a' && c<='f'));
    }

    /**
     * @brief Checks if a character is a whitespace.
     * @param c The character to check.
     * @return True if the character is a whitespace, false otherwise.
     */
    constexpr bool is_space(char c) {
        return (c==' ' || c=='\t' || c=='\n' || c=='\r' || c=='\f' || c=='\v');
    }

    /**
     * @brief Checks if a character is alphabetic.
     * @param c The character to check.
     * @return True if the character is alphabetic, false otherwise.
     */
    constexpr bool is_alpha(char c) {
        return ((c >= 'A' && c <= 'Z') ||(c >= 'a' && c <= 'z'));
    }

    /**
     * @brief Checks if a character is graphical.
     * @param c The character to check.
     * @return True if the character is graphical, false otherwise.
     */
    constexpr bool is_graph(char c) {
        return (c >= 33 && c <= 126 && c != ' ');
    }

    /**
     * @brief Checks if a character is lowercase.
     * @param c The character to check.
     * @return True if the character is lowercase, false otherwise.
     */
    constexpr bool is_lower(char c) {
        return (c >= 'a' && c <= 'z');
    }

    /**
     * @brief Checks if a character is uppercase.
     * @param c The character to check.
     * @return True if the character is uppercase, false otherwise.
     */
    constexpr bool is_upper(char c) {
        return (c >= 'A' && c <= 'Z');
    }

    /**
     * @brief Checks if a character is a digit.
     * @param c The character to check.
     * @return True if the character is a digit, false otherwise.
     */
    constexpr bool is_digit(char c) {
        return (c >= '0' && c <= '9');
    }

    /**
     * @brief Checks if a character is printable.
     * @param c The character to check.
     * @return True if the character is printable, false otherwise.
     */
    constexpr bool is_print(char c) {
        return (c >= 32 && c <= 127);
    }

    /**
     * @brief Checks if a character is a control character.
     * @param c The character to check.
     * @return True if the character is a control character, false otherwise.
     */
    constexpr bool is_contr(char c) {
        return (c < 32 || c == 127);
    }

    /**
     * @brief Checks if a character is null.
     * @param c The character to check.
     * @return True if the character is null, false otherwise.
     */
    constexpr bool is_null(char c) {
        return (c == '\0');
    }

    /**
     * @brief Checks if a character is ASCII.
     * @param c The character to check.
     * @return True if the character is ASCII, false otherwise.
     */
    constexpr bool is_ascii(char c) {
        return (c <= 127);
    }

    /**
     * @brief Converts a character to uppercase.
     * @param c The character to convert.
     * @return The uppercase character.
     */
    constexpr char to_upper(char c) {
        return is_lower(c) ? (c - 'a' + 'A') : c;
    }

    /**
     * @brief Converts a character to lowercase.
     * @param c The character to convert.
     * @return The lowercase character.
     */
    constexpr char to_lower(char c) {
        return is_upper(c) ? (c - 'A' + 'a') : c;
    }

    /**
     * @brief Checks if a character is alphanumeric.
     * @param c The character to check.
     * @return True if the character is alphanumeric, false otherwise.
     */
    constexpr bool is_alnum(char c) {
        return (is_alpha(c) || is_digit(c));
    }

    /**
     * @brief Checks if a character is punctuation.
     * @param c The character to check.
     * @return True if the character is punctuation, false otherwise.
     */
    constexpr bool is_punct(char c){
        return (is_print(c) && !is_space(c) && !is_alnum(c));
    }

    /**
     * @brief Converts a string_t to a boolean.
     * @param buffer The string_t to convert.
     * @return The boolean value.
     */
    bool to_bool(const string_t& buffer);

    /**
     * @brief Converts a string_t to a character.
     * @param buffer The string_t to convert.
     * @return The character value.
     */
    char to_char(const string_t& buffer);

    /**
     * @brief Converts a string_t to a wide character.
     * @param buffer The string_t to convert.
     * @return The wide character value.
     */
    wchar to_wchar(const string_t& buffer);

    /**
     * @brief Converts a string_t to an 8-bit unsigned integer.
     * @param buffer The string_t to convert.
     * @return The 8-bit unsigned integer value.
     */
    u8 to_u8(const string_t& buffer);

    /**
     * @brief Converts a string_t to a 16-bit unsigned integer.
     * @param buffer The string_t to convert.
     * @return The 16-bit unsigned integer value.
     */
    u16 to_u16(const string_t& buffer);

    /**
     * @brief Converts a string_t to a 32-bit unsigned integer.
     * @param buffer The string_t to convert.
     * @return The 32-bit unsigned integer value.
     */
    u32 to_u32(const string_t& buffer);

    /**
     * @brief Converts a string_t to a 64-bit unsigned integer.
     * @param buffer The string_t to convert.
     * @return The 64-bit unsigned integer value.
     */
    u64 to_u64(const string_t& buffer);

    /**
     * @brief Converts a string_t to an 8-bit signed integer.
     * @param buffer The string_t to convert.
     * @return The 8-bit signed integer value.
     */
    s8 to_s8(const string_t& buffer);

    /**
     * @brief Converts a string_t to a 16-bit signed integer.
     * @param buffer The string_t to convert.
     * @return The 16-bit signed integer value.
     */
    s16 to_s16(const string_t& buffer);

    /**
     * @brief Converts a string_t to a 32-bit signed integer.
     * @param buffer The string_t to convert.
     * @return The 32-bit signed integer value.
     */
    s32 to_s32(const string_t& buffer);

    /**
     * @brief Converts a string_t to a 64-bit signed integer.
     * @param buffer The string_t to convert.
     * @return The 64-bit signed integer value.
     */
    s64 to_s64(const string_t& buffer);

    /**
     * @brief Converts a string_t to a float.
     * @param buffer The string_t to convert.
     * @return The float value.
     */
    f32 to_f32(const string_t& buffer);

    /**
     * @brief Converts a string_t to a f64.
     * @param buffer The string_t to convert.
     * @return The f64 value.
     */
    f64 to_f64(const string_t& buffer);

    /**
     * @brief Converts a string_t to a ld.
     * @param buffer The string_t to convert.
     * @return The ld value.
     */
    ld to_lf(const string_t& buffer);

    /**
     * @brief Converts a string_t to an address.
     * @param buffer The string_t to convert.
     * @return The address value.
     */
    void* to_addr(const string_t& buffer);
}

}

/* ========================================================================= */

#include "string.inl"

/* ========================================================================= */

#endif /* CORE_STRING_HPP */
