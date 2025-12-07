#include "response.hpp"

namespace core::net {

void Response::set_content(const String& data, const String& mime_type) {
    this->body = data;
    this->headers.insert("Content-Type", mime_type);
    this->headers.insert("Content-Length", string::to_u64(data.length()));
}

} // namespace core::net