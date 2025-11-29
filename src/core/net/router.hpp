#ifndef CORE_NET_ROUTER_HPP
#define CORE_NET_ROUTER_HPP

/* ========================================================================= */

#include "../function.hpp"
#include "../map.hpp"
#include "request.hpp"
#include "response.hpp"

/* ========================================================================= */

namespace core::net {

// Le type de callback que vos utilisateurs fourniront
using handler_t = function_t<void(request_t&, response_t&)>;

class router_t {
private:
    // Une map pour les routes GET, une pour les POST, etc.
    map_t<string_t, handler_t> get_routes_;
    map_t<string_t, handler_t> post_routes_;
    
public:
    void on(const string_t& method, const string_t& path, handler_t handler);

    // Trouve et exécute le bon handler pour une requête
    void handle(request_t& req, response_t& res);
};

} /* namespace core::net */

/* ========================================================================= */

#endif /* CORE_NET_ROUTER_HPP */