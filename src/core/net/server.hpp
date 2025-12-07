#ifndef CORE_NET_SERVER_HPP
#define CORE_NET_SERVER_HPP

/* ========================================================================= */

#include "../event_loop.hpp"
#include "tcp_socket.hpp"
#include "router.hpp"
#include "http_parser.hpp" // Un parser d'état, complexe à écrire

/* ========================================================================= */

namespace core::net {

class Server {
private:
    //EventLoop loop_;
    //TCPSocket listen_socket_; // Le socket d'écoute
    //Router router_;
    
    // Map des connexions actives
    // Map<int_fd, client_connection_t> active_connections_;

public:
    Server();
    
    // Fonctions pour définir les routes
    void get(const String& path, Handler handler);
    void post(const String& path, Handler handler);

    // Lance le serveur
    void listen(const String& host, u16 port);

private:
    // Appelé par l'event loop quand un client se connecte
    void on_new_connection();
    
    // Appelé par l'event loop quand un client envoie des données
    void on_client_data(int client_fd, String data);
};

} /* namespace core::net */

/* ========================================================================= */

#endif /* CORE_NET_SERVER_HPP */