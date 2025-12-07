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
using Handler = Function<void(request_t&, Response&)>;

class Router {
private:
    // Une map pour les routes GET, une pour les POST, etc.
    Map<String, Handler> get_routes_;
    Map<String, Handler> post_routes_;
    
public:
    void on(const String& method, const String& path, Handler handler);

    // Trouve et exécute le bon handler pour une requête
    void handle(request_t& req, Response& res);
};

} /* namespace core::net */

/* ========================================================================= */

#endif /* CORE_NET_ROUTER_HPP */