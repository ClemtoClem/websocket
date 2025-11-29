#ifndef CORE_NET_TCP_SOCKET_HPP
#define CORE_NET_TCP_SOCKET_HPP

/* ========================================================================= */

#include "types.hpp"
#include "../string.hpp"
#include "../function.hpp"
#include "../event_loop.hpp"

/* ========================================================================= */

namespace core::net {

class tcp_socket_t : public io_handle_t {
private:
    int socket_fd_ = -1;
    event_loop_t* loop_;

    // Callbacks pour les opérations asynchrones
    function_t<void()> on_connect_cb_;
    function_t<void(string_t)> on_read_cb_;
    function_t<void(int_error_code)> on_error_cb_;

public:
    tcp_socket_t(event_loop_t* loop);
    ~tcp_socket_t();

    int get_fd() const override { return socket_fd_; }

    // Opérations asynchrones
    void connect(const string_t& host, u16 port, function_t<void()> callback);
    void write(const string_t& data, function_t<void()> on_write_done_cb);
    void read_some(function_t<void(string_t)> on_read_cb);
    void close();

    // Fonctions internes appelées par l'event_loop
    void handle_read();
    void handle_write();
};

} /* namespace core::net */

/* ========================================================================= */

#endif /* CORE_NET_TCP_SOCKET_HPP */