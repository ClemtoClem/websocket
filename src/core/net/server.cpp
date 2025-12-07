#include "server.hpp"

namespace core::net {

Server::Server() {
}

void Server::get(const String &path, Handler handler)
{
}

void Server::post(const String &path, Handler handler)
{
}

void Server::listen(const String &host, u16 port)
{
}

void Server::on_new_connection()
{
}

void Server::on_client_data(int client_fd, String data)
{
}

} /* namespace core::net */