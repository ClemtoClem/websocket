#ifndef CORE_NET_RESPONSE_HPP
#define CORE_NET_RESPONSE_HPP

#include "../string.hpp"
#include "../map.hpp"

/* ========================================================================= */

namespace core::net {
    
using headers_t = map_t<string_t, string_t>;

class response_t {
public:
    u16 status_code; // 200, 404
    string_t status_message; // OK, Not Found
    headers_t headers;
    string_t body;

    // Fonction utilitaire
    void set_content(const string_t& data, const string_t& mime_type);
};

} /* namespace core::net */

/* ========================================================================= */

#endif /* CORE_NET_RESPONSE_HPP */