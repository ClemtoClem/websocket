#ifndef CORE_NET_REQUEST_HPP
#define CORE_NET_REQUEST_HPP

/* ========================================================================= */

#include "../string.hpp"
#include "../map.hpp"

/* ========================================================================= */

namespace core::net {
    
using headers_t = map_t<string_t, string_t>;

class request_t {
public:
    string_t  method;  // GET, POST, PUT, DELETE
    string_t  path;    // /users/1
    string_t  version; // HTTP/1.1
    headers_t headers;
    string_t  body;
};

} /* namespace core::net */

/* ========================================================================= */

#endif /* CORE_NET_REQUEST_HPP */