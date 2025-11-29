#include "string.hpp"
#include "memory.hpp"

namespace core {

string_t::string_t() noexcept : vector_t<char>() {}

string_t::string_t(const char& c) noexcept : vector_t<char>(c) {}

string_t::string_t(const char* str) noexcept {
    if (str == nullptr) {
        return;
    }
    resize(str::len(str));
    str::copy(obj->data_, str);
}

string_t::string_t(const char* str, u64 count, u64 pos) noexcept {
    if (str == nullptr || count == 0) {
        return;
    }
    resize(count);
    str::copy(obj->data_, count, str + pos);
}

string_t::string_t(const u64 &n, char c) noexcept : vector_t<char>(n, c) {}

string_t::string_t(const string_t &other) noexcept : vector_t<char>(other) {}

string_t::string_t(const string_t& other, u64 count, u64 pos) noexcept {
    if (other.empty() || count == 0 || pos >= other.length()) {
        return;
    }

    u64 max_copy = min(count, other.length() - pos);
    resize(max_copy);
    str::copy(obj->data_, max_copy, (const char*)other.obj->data_(pos));
}

string_t::string_t(const ptr_t<char>& buffer) noexcept : vector_t<char>(buffer) {}

string_t::~string_t() {}

string_t& string_t::operator=(const char* other) {
    resize(str::len(other));
    str::copy(obj->data_, other);
    return *this;
}

string_t& string_t::operator=(const string_t& other) {
    vector_t<char>::operator=(other);
    return *this;
}

const char* string_t::get() const {
    return obj->data_.has_value() ? obj->data_(0) : "";
}

ptr_t<char>& string_t::ptr() const {
    return obj->data_;
}

string_t string_t::operator+=(const string_t& oth) {
    u64 newSize = size() + oth.size();
    resize(newSize);
    str::cat(obj->data_, oth.get());
    return *this;
}

bool string_t::operator==(const string_t& oth) const noexcept {
    return str::cmp(obj->data_, oth.obj->data_) == 0;
}

bool string_t::operator!=(const string_t& oth) const noexcept {
    return !(*this == oth);
}

void string_t::insert(const u64& index, const char* value, const u64& len) noexcept {
    if (index > size()) return;

    u64 newSize = size() + len;
    resize(newSize);
    for (u64 i = newSize - 1; i >= index + len; --i) {
        obj->data_[i] = obj->data_[i - len];
    }
    str::copy(obj->data_(index), len, value);
}

void string_t::insert(const u64& index, const string_t& value) noexcept {
    insert(index, value.get(), value.size());
}

ptr_t<s32> string_t::find(const string_t& data, const u64& offset) const noexcept {
    ptr_t<s32> positions(new s32[size()]);
    u64 posCount = 0;
    const char* substr = data.get();
    u64 substrLen = data.size();
    const char* str = obj->data_(offset);
    const char* end = obj->data_(size() - substrLen + 1);

    while (str < end) {
        if (str::cmp(str, substr, substrLen) == 0) {
            positions[posCount++] = static_cast<s32>(str - obj->data_(0));
            str += substrLen;
        } else {
            ++str;
        }
    }

    positions.resize(posCount);
    return positions;
}

ptr_t<s32> string_t::find(const char& data, const u64& offset) const noexcept {
    ptr_t<s32> positions(new s32[size()]);
    u64 posCount = 0;
    const char* str = obj->data_(offset);
    const char* end = obj->data_(size());

    while (str < end) {
        if (*str == data) {
            positions[posCount++] = static_cast<s32>(str - obj->data_(0));
        }
        ++str;
    }

    positions.resize(posCount);
    return positions;
}

void string_t::verify_length() noexcept {
    if (obj) {
        obj->length_ = str::len(obj->data_.get());
    }
}

s32 string_t::compare(const string_t& other) const noexcept {
    return str::cmp(obj->data_, other.obj->data_);
}

string_t string_t::sub(const u64& offset, const u64& len) const noexcept {
    return string_t(obj->data_(offset), len);
}

string_t string_t::reverse() const noexcept {
    string_t reversed(*this);
    u64 len = size();
    for (u64 i = 0; i < len / 2; ++i) {
        char temp = reversed[i];
        reversed[i] = reversed[len - i - 1];
        reversed[len - i - 1] = temp;
    }
    return reversed;
}

string_t string_t::replace(function_t<bool(char)> func, const char& targ) const noexcept {
    string_t result(*this);
    for (u64 i = 0; i < result.size(); ++i) {
        if (func(result[i])) {
            result[i] = targ;
        }
    }
    return result;
}

string_t string_t::sort(function_t<bool(char,char)> func) const noexcept {
    string_t sorted(*this);
    for (u64 i = 0; i < sorted.size(); ++i) {
        for (u64 j = i + 1; j < sorted.size(); ++j) {
            if (func(sorted[i], sorted[j])) {
                char temp = sorted[i];
                sorted[i] = sorted[j];
                sorted[j] = temp;
            }
        }
    }
    return sorted;
}

string_t operator+(const string_t& str1, const string_t& str2) {
    string_t result(str1);
    result += str2;
    return result;
}

string_t operator+(const char* str1, const string_t& str2) {
    string_t result(str1);
    result += str2;
    return result;
}

string_t operator+(const string_t& str1, const char* str2) {
    string_t result(str1);
    string_t tmp(str2);
    result += tmp;
    return result;
}

bool operator==(const string_t& str1, const char* str2) {
    string_t tmp(str2);
    return str1 == tmp;
}

bool operator==(const char* str1, const string_t& str2) {
    string_t tmp(str1);
    return str2 == tmp;
}

bool operator!=(const string_t& str1, const char* str2) {
    string_t tmp(str2);
    return str1 != tmp;
}

bool operator!=(const char* str1, const string_t& str2) {
    string_t tmp(str1);
    return str2 != tmp;
}

} // namespace core