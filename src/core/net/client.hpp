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
    
using client_callback_t = function_t<void(response_t&)>;

class client_t {
public:
    client_t();
    ~client_t(); // Doit join() le thread

    // L'interface de requête asynchrone
    void get(const string_t& url, client_callback_t callback);
    void post(const string_t& url, const string_t& body, const string_t& content_type, client_callback_t callback);
    
    // ... autres méthodes (PUT, DELETE, ...)

private:
    event_loop_t loop_;
    //thread_t loop_thread_; // Le client aura sa propre boucle d'événements

};

} /* namespace core::net */

/* ========================================================================= */

#endif /* CORE_NET_CLIENT_HPP */