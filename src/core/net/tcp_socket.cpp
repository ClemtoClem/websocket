#include "tcp_socket.hpp"

namespace core::net {

TCPSocket::TCPSocket(EventLoop *loop)
{
}

TCPSocket::~TCPSocket()
{
}

void TCPSocket::connect(const String &host, u16 port, Function<void()> callback)
{
}

void TCPSocket::write(const String &data, Function<void()> on_write_done_cb)
{
}

void TCPSocket::read_some(Function<void(String)> on_read_cb)
{
}

void TCPSocket::close()
{
}

void TCPSocket::handle_read()
{
}

void TCPSocket::handle_write()
{
}

} /* namespace core::net */