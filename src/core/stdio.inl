#include <cstdio>  // For printf, scanf, fprintf
#include <cerrno>  // For errno

/* ========================================================================= */

namespace core {
namespace stdio {

    inline s32 perr(const char *args) {
        if (args == nullptr) return 0;
        return std::fputs(args, stderr);
    }

    inline s32 perr(const string_t &args) {
        if (args.empty()) return 0;
        return std::fputs(args.get(), stderr);
    }

    inline s32 pout(const char *args) {
        if (args == nullptr) return 0;
        return std::fputs(args, stdout);
    }

    inline s32 pout(const string_t &args) {
        if (args.empty()) return 0;
        return std::fputs(args.get(), stdout);
    }

    template <class V, class... T>
    inline s32 scan(const V &argc, const T &...args) {
        return std::scanf((const char *)argc, args...);
    }

    inline s32 set_position(s32 x, s32 y) {
        return std::printf("\033[%d;%dH", x, y);
    }

    inline s32 gotoxy(s32 x, s32 y) {
        return set_position(x, y);
    }

    inline s32 format(u32 format) {
        switch (format) {
            case TextFormat::NORMAL:
                return std::fputs("\033[0m", stdout);
            case TextFormat::BOLD:
                return std::fputs("\033[1m", stdout);
            case TextFormat::UNDERSCORE:
                return std::fputs("\033[4m", stdout);
            case TextFormat::INVERSE:
                return std::fputs("\033[7m", stdout);
        }
        return -1;
    }

    inline s32 underscore() {
        return format(TextFormat::UNDERSCORE);
    }

    inline s32 bold() {
        return format(TextFormat::BOLD);
    }

    inline s32 inverse() {
        return format(TextFormat::INVERSE);
    }

    inline s32 reset() {
        return format(TextFormat::NORMAL);
    }

    inline s32 clear() {
        return std::fputs("\033[2J", stdout);
    }

    inline s32 background(u32 color) {
        if (color & 0x10) {
            std::fputs("\033[1m", stdout);
            color &= 0x0f;
        }
        switch (color) {
            case Color::BLACK:
                return std::fputs("\033[40m", stdout);
            case Color::WHITE:
                return std::fputs("\033[47m", stdout);
            case Color::GREEN:
                return std::fputs("\033[42m", stdout);
            case Color::RED:
                return std::fputs("\033[41m", stdout);
            case Color::BLUE:
                return std::fputs("\033[44m", stdout);
            case Color::CYAN:
                return std::fputs("\033[46m", stdout);
            case Color::YELLOW:
                return std::fputs("\033[43m", stdout);
            case Color::MAGENTA:
                return std::fputs("\033[45m", stdout);
        }
        return -1;
    }

    inline s32 foreground(u32 color) {
        if (color & 0x10) {
            std::fputs("\033[1m", stdout);
            color &= 0x0f;
        }
        switch (color) {
            case Color::BLACK:
                return std::fputs("\033[30m", stdout);
            case Color::WHITE:
                return std::fputs("\033[37m", stdout);
            case Color::GREEN:
                return std::fputs("\033[32m", stdout);
            case Color::RED:
                return std::fputs("\033[31m", stdout);
            case Color::BLUE:
                return std::fputs("\033[34m", stdout);
            case Color::CYAN:
                return std::fputs("\033[36m", stdout);
            case Color::YELLOW:
                return std::fputs("\033[33m", stdout);
            case Color::MAGENTA:
                return std::fputs("\033[35m", stdout);
        }
        return -1;
    }

    inline s32 error(const char *msg) {
        foreground(Color::RED);
        s32 result = std::fputs("[ERROR] ", stdout); std::fputs(msg, stdout);
        reset();
        return result;
    }

    inline s32 info(const char *msg) {
        foreground(Color::CYAN);
        s32 result = std::fputs("[INFO] ", stdout); std::fputs(msg, stdout);
        reset();
        return result;
    }

    inline s32 done(const char *msg) {
        foreground(Color::GREEN);
        s32 result = std::fputs("[DONE] ", stdout); std::fputs(msg, stdout);
        reset();
        return result;
    }

    inline s32 warn(const char *msg) {
        foreground(Color::YELLOW);
        s32 result = std::fputs("[WARN] ", stdout); std::fputs(msg, stdout);
        reset();
        return result;
    }

} // namespace stdio
} // namespace core
