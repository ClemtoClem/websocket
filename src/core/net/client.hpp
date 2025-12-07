#ifndef CORE_NET_CLIENT_HPP
#define CORE_NET_CLIENT_HPP

/* ========================================================================= */

#include "../thread.hpp"
#include "../event_loop.hpp"
#include "tcp_socket.hpp"
#include "request.hpp"
#include "response.hpp"

/* ========================================================================= */

namespace core::net {
    
using ClientCallback = Function<void(Response&)>;

class Client {
public:
    Client();
    ~Client(); // Doit join() le thread

    // L'interface de requête asynchrone
    void get(const String& url, ClientCallback callback);
    void post(const String& url, const String& body, const String& content_type, ClientCallback callback);
    
    // ... autres méthodes (PUT, DELETE, ...)

private:
    EventLoop loop_;
    //Thread loop_thread_; // Le client aura sa propre boucle d'événements

};

} /* namespace core::net */

/* ========================================================================= */

#endif /* CORE_NET_CLIENT_HPP */