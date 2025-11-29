#include "utf.hpp"

namespace core {
namespace string {
    
    string_t utf32_to_utf8(u32 codepoint) {
        string_t utf8(5);
        if (codepoint <= 0x7F)
            utf8[0] = static_cast<char>(codepoint);
        else if (codepoint <= 0x7FF) {
            utf8[0] = static_cast<char>(0xC0 | ((codepoint >> 6) & 0x1F));
            utf8[1] = static_cast<char>(0x80 | (codepoint & 0x3F));
        } else if (codepoint <= 0xFFFF) {
            utf8[0] = static_cast<char>(0xE0 | ((codepoint >> 12) & 0x0F));
            utf8[1] = static_cast<char>(0x80 | ((codepoint >> 6) & 0x3F));
            utf8[2] = static_cast<char>(0x80 | (codepoint & 0x3F));
        } else {
            utf8[0] = static_cast<char>(0xF0 | ((codepoint >> 18) & 0x07));
            utf8[1] = static_cast<char>(0x80 | ((codepoint >> 12) & 0x3F));
            utf8[2] = static_cast<char>(0x80 | ((codepoint >> 6) & 0x3F));
            utf8[3] = static_cast<char>(0x80 | (codepoint & 0x3F));
        }
        return utf8;
    }

}
}