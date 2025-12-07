#ifndef CORE_NET_TCP_SOCKET_HPP
#define CORE_NET_TCP_SOCKET_HPP

/* ========================================================================= */

#include "types.hpp"
#include "../string.hpp"
#include "../function.hpp"
#include "../event_loop.hpp"

/* ========================================================================= */

namespace core::net {

class TCPSocket : public IOHandle {
private:
    int socket_fd_ = -1;
    EventLoop* loop_;

    // Callbacks pour les opérations asynchrones
    Function<void()> on_connect_cb_;
    Function<void(String)> on_read_cb_;
    Function<void(int_error_code)> on_error_cb_;

public:
    TCPSocket(EventLoop* loop);
    ~TCPSocket();

    int get_fd() const override { return socket_fd_; }

    // Opérations asynchrones
    void connect(const String& host, u16 port, Function<void()> callback);
    void write(const String& data, Function<void()> on_write_done_cb);
    void read_some(Function<void(String)> on_read_cb);
    void close();

    // Fonctions internes appelées par l'event_loop
    void handle_read();
    void handle_write();
};

} /* namespace core::net */

/* ========================================================================= */

#endif /* CORE_NET_TCP_SOCKET_HPP */