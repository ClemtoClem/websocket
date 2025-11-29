#include "server.hpp"

namespace core::net {

server_t::server_t() {
}

void server_t::get(const string_t &path, handler_t handler)
{
}

void server_t::post(const string_t &path, handler_t handler)
{
}

void server_t::listen(const string_t &host, u16 port)
{
}

void server_t::on_new_connection()
{
}

void server_t::on_client_data(int client_fd, string_t data)
{
}

} /* namespace core::net */