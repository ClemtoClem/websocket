#ifndef CORE_NET_SERVER_HPP
#define CORE_NET_SERVER_HPP

/* ========================================================================= */

#include "../event_loop.hpp"
#include "tcp_socket.hpp"
#include "router.hpp"
#include "http_parser.hpp" // Un parser d'état, complexe à écrire

/* ========================================================================= */

namespace core::net {

class server_t {
private:
    //event_loop_t loop_;
    //tcp_socket_t listen_socket_; // Le socket d'écoute
    //router_t router_;
    
    // Map des connexions actives
    // map_t<int_fd, client_connection_t> active_connections_;

public:
    server_t();
    
    // Fonctions pour définir les routes
    void get(const string_t& path, handler_t handler);
    void post(const string_t& path, handler_t handler);

    // Lance le serveur
    void listen(const string_t& host, u16 port);

private:
    // Appelé par l'event loop quand un client se connecte
    void on_new_connection();
    
    // Appelé par l'event loop quand un client envoie des données
    void on_client_data(int client_fd, string_t data);
};

} /* namespace core::net */

/* ========================================================================= */

#endif /* CORE_NET_SERVER_HPP */