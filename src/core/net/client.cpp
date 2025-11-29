#include "client.hpp"

namespace core::net {

client_t::client_t() {
}

client_t::~client_t()
{
}

void client_t::get(const string_t &url, client_callback_t callback)
{
}

void client_t::post(const string_t &url, const string_t &body, const string_t &content_type, client_callback_t callback)
{
}

} /* namespace core::net */
