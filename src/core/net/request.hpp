#ifndef CORE_NET_REQUEST_HPP
#define CORE_NET_REQUEST_HPP

/* ========================================================================= */

#include "../string.hpp"
#include "../map.hpp"

/* ========================================================================= */

namespace core::net {
    
using Headers = Map<String, String>;

class request_t {
public:
    String  method;  // GET, POST, PUT, DELETE
    String  path;    // /users/1
    String  version; // HTTP/1.1
    Headers headers;
    String  body;
};

} /* namespace core::net */

/* ========================================================================= */

#endif /* CORE_NET_REQUEST_HPP */