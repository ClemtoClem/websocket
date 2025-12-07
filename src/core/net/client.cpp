#include "client.hpp"

namespace core::net {

Client::Client() {
}

Client::~Client()
{
}

void Client::get(const String &url, ClientCallback callback)
{
}

void Client::post(const String &url, const String &body, const String &content_type, ClientCallback callback)
{
}

} /* namespace core::net */
