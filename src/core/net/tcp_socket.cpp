#include "tcp_socket.hpp"

namespace core::net {

tcp_socket_t::tcp_socket_t(event_loop_t *loop)
{
}

tcp_socket_t::~tcp_socket_t()
{
}

void tcp_socket_t::connect(const string_t &host, u16 port, function_t<void()> callback)
{
}

void tcp_socket_t::write(const string_t &data, function_t<void()> on_write_done_cb)
{
}

void tcp_socket_t::read_some(function_t<void(string_t)> on_read_cb)
{
}

void tcp_socket_t::close()
{
}

void tcp_socket_t::handle_read()
{
}

void tcp_socket_t::handle_write()
{
}

} /* namespace core::net */