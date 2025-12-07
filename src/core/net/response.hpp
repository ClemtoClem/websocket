#ifndef CORE_NET_RESPONSE_HPP
#define CORE_NET_RESPONSE_HPP

#include "../string.hpp"
#include "../map.hpp"

/* ========================================================================= */

namespace core::net {
    
using Headers = Map<String, String>;

class Response {
public:
    u16 status_code; // 200, 404
    String status_message; // OK, Not Found
    Headers headers;
    String body;

    // Fonction utilitaire
    void set_content(const String& data, const String& mime_type);
};

} /* namespace core::net */

/* ========================================================================= */

#endif /* CORE_NET_RESPONSE_HPP */