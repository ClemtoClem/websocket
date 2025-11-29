#include "response.hpp"

namespace core::net {

void response_t::set_content(const string_t& data, const string_t& mime_type) {
    this->body = data;
    this->headers.insert("Content-Type", mime_type);
    this->headers.insert("Content-Length", string::to_u64(data.length()));
}

} // namespace core::net