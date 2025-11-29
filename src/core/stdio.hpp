#ifndef CORE_STDIO_HPP
#define CORE_STDIO_HPP

/* ========================================================================= */

#include "coroutine.hpp"
#include "string.hpp"
#include "types.hpp"
#include "utf.hpp"
#include <stdio.h>
#include <string.h>

/* ========================================================================= */

namespace core {
namespace stdio {

enum LogLevel {
    DEBUG,
    INFO,
    DONE,
    WARN,
    ERROR,
    OUT,
};

enum Color {
    BLACK,
    WHITE,
    GREEN,
    RED,
    BLUE,
    CYAN,
    YELLOW,
    MAGENTA
};

enum TextFormat {
    NORMAL,
    BOLD,
    UNDERSCORE,
    INVERSE
};

/* --------------------------------------------------------------------- */

/**
 * @brief Prints an error message to stderr.
 *
 * @param args The string to print.
 * @return The number of characters printed.
 */
s32 perr(const char *args);

/**
 * @brief Prints an error message to stderr.
 *
 * @param args The string to print.
 * @return The number of characters printed.
 */
s32 perr(const string_t &args);

/**
 * @brief Prints a message to stdout.
 *
 * @param args The string to print.
 * @return The number of characters printed.
 */
s32 pout(const char *args);

/**
 * @brief Prints a message to stdout.
 *
 * @param args The string to print.
 * @return The number of characters printed.
 */
s32 pout(const string_t &args);

/**
 * @brief Scans input based on a format string.
 *
 * @tparam V The type of the format string.
 * @tparam T The types of the arguments.
 * @param argc The format string.
 * @param args The arguments to scan.
 * @return The number of items successfully scanned.
 */
template <class V, class... T>
s32 scan(const V &argc, const T &...args);

/* --------------------------------------------------------------------- */

/**
 * @brief Sets the cursor position in the terminal.
 *
 * @param x The row position.
 * @param y The column position.
 * @return The number of characters printed.
 */
s32 set_position(s32 x, s32 y);

/* --------------------------------------------------------------------- */

/**
 * @brief Moves the cursor to a specific position in the terminal.
 *
 * @param x The row position.
 * @param y The column position.
 * @return The number of characters printed.
 */
s32 gotoxy(s32 x, s32 y);

/**
 * @brief Enables underscore text formatting.
 *
 * @return The number of characters printed.
 */
s32 underscore();

/**
 * @brief Enables bold text formatting.
 *
 * @return The number of characters printed.
 */
s32 bold();

/**
 * @brief Enables inverse text formatting.
 *
 * @return The number of characters printed.
 */
s32 inverse();

/**
 * @brief Resets text formatting.
 *
 * @return The number of characters printed.
 */
s32 reset();

/**
 * @brief Clears the terminal screen.
 *
 * @return The number of characters printed.
 */
s32 clear();

/* --------------------------------------------------------------------- */

/**
 * @brief Sets the background color for text.
 *
 * @param color The color to set.
 * @return The number of characters printed.
 */
s32 background(u32 color);

/**
 * @brief Sets the foreground color for text.
 *
 * @param color The color to set.
 * @return The number of characters printed.
 */
s32 foreground(u32 color);

/**
 * @brief Applies text formatting based on the specified format.
 *
 * @param format The text format to apply.
 * @return The number of characters printed.
 */
s32 format(u32 format);

/* --------------------------------------------------------------------- */

/**
 * @brief Logs an error message with red color.
 *
 * @param msg The error message to log.
 * @return The number of characters printed.
 */
s32 error(const char *msg);

/**
 * @brief Logs an informational message with cyan color.
 *
 * @param msg The informational message to log.
 * @return The number of characters printed.
 */
s32 info(const char *msg);

/**
 * @brief Logs a completion message with green color.
 *
 * @param msg The completion message to log.
 * @return The number of characters printed.
 */
s32 done(const char *msg);

/**
 * @brief Logs a warning message with yellow color.
 *
 * @param msg The warning message to log.
 * @return The number of characters printed.
 */
s32 warn(const char *msg);

/* --------------------------------------------------------------------- */

template <LogLevel level>
class ostream_t {
public:
    ostream_t() {
        foreground(get_color());
        pout(log_prefix());
    }

    ~ostream_t() {
        reset();
    }

    ostream_t& operator<<(char* str) {
        pout(str);
        return *this;
    }

    ostream_t& operator<<(const char* str) {
        pout(str);
        return *this;
    }

    ostream_t& operator<<(const string_t& str) {
        pout(str.get());
        return *this;
    }

    template<typename T>
    constexpr ostream_t& operator<<(const T& value) {
        char buffer[BUFFER_SIZE];
        if constexpr (type::is_integral<T>()) {
            if constexpr (type::is_unsigned<T>()) {
                switch (sizeof(T)) {
                    case 1:  snprintf(buffer, BUFFER_SIZE, "%hhu", static_cast<unsigned char>(value)); break;
                    case 2:  snprintf(buffer, BUFFER_SIZE, "%hu",  static_cast<unsigned short>(value)); break;
                    case 4:  snprintf(buffer, BUFFER_SIZE, "%u",   static_cast<unsigned int>(value)); break;
                    case 8:  snprintf(buffer, BUFFER_SIZE, "%lu",  static_cast<unsigned long>(value)); break;
                    default: snprintf(buffer, BUFFER_SIZE, "%llu", static_cast<unsigned long long>(value)); break;
                }
            } else {
                switch (sizeof(T)) {
                    case 1:  snprintf(buffer, BUFFER_SIZE, "%hhd", static_cast<signed char>(value)); break;
                    case 2:  snprintf(buffer, BUFFER_SIZE, "%hd",  static_cast<short>(value)); break;
                    case 4:  snprintf(buffer, BUFFER_SIZE, "%d",   static_cast<int>(value)); break;
                    case 8:  snprintf(buffer, BUFFER_SIZE, "%ld",  static_cast<long>(value)); break;
                    default: snprintf(buffer, BUFFER_SIZE, "%lld", static_cast<long long>(value)); break;
                }
            }
        } elif constexpr (type::is_floating_point<T>()) {
            switch (sizeof(T)) {
                case 4:  snprintf(buffer, BUFFER_SIZE, "%f",  static_cast<float>(value)); break;
                case 8:  snprintf(buffer, BUFFER_SIZE, "%lf", static_cast<double>(value)); break;
                default: snprintf(buffer, BUFFER_SIZE, "%Lf", static_cast<long double>(value)); break;
            }
        } elif constexpr (type::is_character<T>()) {
            if constexpr (type::is_same<T, char>() || type::is_same<T, schar>() || type::is_same<T, uchar>()) {
                snprintf(buffer, BUFFER_SIZE, "%c", static_cast<char>(value));
            } elif constexpr (type::is_same<T, uchar16>() || type::is_same<T, schar16>()) {
                // Affichage UTF-16 (en hexadécimal ou avec conversion selon ton encodage cible)
                snprintf(buffer, BUFFER_SIZE, "U+%04x", static_cast<u16>(value));
            } elif constexpr (type::is_same<T, uchar32>() || type::is_same<T, schar32>()) {
                string_t utf8 = string::utf32_to_utf8(static_cast<u32>(value));
                strncpy(buffer, utf8.get(), BUFFER_SIZE);
            } else {
                snprintf(buffer, BUFFER_SIZE, "[CHAR?] %x", value);
            }
        } elif (type::is_ptr<T>()) {
            if constexpr (value == nullptr) snprintf(buffer, BUFFER_SIZE, "null");
            else snprintf(buffer, BUFFER_SIZE, "%p", static_cast<void *>(value));
        } elif (type::is_void<T>()) {
            snprintf(buffer, BUFFER_SIZE, "null");
        } else {
            snprintf(buffer, BUFFER_SIZE, "[UNPRINTABLE]");
        }
        pout(buffer);
        return *this;
    }

private:
    const char* log_prefix() {
        switch (level) {
            case DEBUG: return "[DEBUG] ";
            case INFO:  return "[INFO] ";
            case DONE:  return "[DONE] ";
            case WARN:  return "[WARN] ";
            case ERROR: return "[ERROR] ";
            default:    return "";
        }
    }

    Color get_color() {
        switch (level) {
            case DEBUG: return BLUE;
            case INFO:  return CYAN;
            case DONE:  return GREEN;
            case WARN:  return YELLOW;
            case ERROR: return RED;
            default:    return WHITE;
        }
    }
};

typedef ostream_t<LogLevel::DEBUG>  cdebug;
typedef ostream_t<LogLevel::INFO>   cinfo;
typedef ostream_t<LogLevel::DONE>   cdone;
typedef ostream_t<LogLevel::WARN>   cwarn;
typedef ostream_t<LogLevel::ERROR>  cerr;
typedef ostream_t<LogLevel::OUT>    cout;

} // namespace stdio
} // namespace core

/* ========================================================================= */

#include "stdio.inl"

/* ========================================================================= */

#endif /* CORE_STDIO_HPP */
