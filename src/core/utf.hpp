#ifndef CORE_UFT_HPP
#define CORE_UFT_HPP

#include "string.hpp"

namespace core {
namespace string {

    string_t utf32_to_utf8(u32 codepoint);

}
}

#endif