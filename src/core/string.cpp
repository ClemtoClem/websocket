#include "string.hpp"
#include "memory.hpp"

namespace core {

String::String() noexcept : Vector<char>() {}

String::String(const char& c) noexcept : Vector<char>(c) {}

String::String(const char* str) noexcept {
    if (str == nullptr) {
        return;
    }
    resize(str::len(str));
    str::copy(hold_->data, str);
}

String::String(const char* str, u64 count, u64 pos) noexcept {
    if (str == nullptr || count == 0) {
        return;
    }
    resize(count);
    str::copy(hold_->data, count, str + pos);
}

String::String(const u64 &n, char c) noexcept : Vector<char>(n, c) {}

String::String(const String &other) noexcept : Vector<char>(other) {}

String::String(const String& other, u64 count, u64 pos) noexcept {
    if (other.empty() || count == 0 || pos >= other.length()) {
        return;
    }

    u64 max_copy = min(count, other.length() - pos);
    resize(max_copy);
    str::copy(hold_->data, max_copy, (const char*)other.hold_->data(pos));
}

String::String(const Pointer<char>& buffer) noexcept : Vector<char>(buffer) {}

String::~String() {}

String& String::operator=(const char* other) {
    resize(str::len(other));
    str::copy(hold_->data, other);
    return *this;
}

String& String::operator=(const String& other) {
    Vector<char>::operator=(other);
    return *this;
}

const char* String::get() const {
    return hold_->data.has_value() ? hold_->data(0) : "";
}

Pointer<char>& String::ptr() const {
    return hold_->data;
}

String String::operator+=(const String& oth) {
    u64 newSize = size() + oth.size();
    resize(newSize);
    str::cat(hold_->data, oth.get());
    return *this;
}

bool String::operator==(const String& oth) const noexcept {
    return str::cmp(hold_->data, oth.hold_->data) == 0;
}

bool String::operator!=(const String& oth) const noexcept {
    return !(*this == oth);
}

void String::insert(const u64& index, const char* value, const u64& len) noexcept {
    if (index > size()) return;

    u64 newSize = size() + len;
    resize(newSize);
    for (u64 i = newSize - 1; i >= index + len; --i) {
        hold_->data[i] = hold_->data[i - len];
    }
    str::copy(hold_->data(index), len, value);
}

void String::insert(const u64& index, const String& value) noexcept {
    insert(index, value.get(), value.size());
}

Pointer<s32> String::find(const String& data, const u64& offset) const noexcept {
    Pointer<s32> positions(new s32[size()]);
    u64 posCount = 0;
    const char* substr = data.get();
    u64 substrLen = data.size();
    const char* str = hold_->data(offset);
    const char* end = hold_->data(size() - substrLen + 1);

    while (str < end) {
        if (str::cmp(str, substr, substrLen) == 0) {
            positions[posCount++] = static_cast<s32>(str - hold_->data(0));
            str += substrLen;
        } else {
            ++str;
        }
    }

    positions.resize(posCount);
    return positions;
}

Pointer<s32> String::find(const char& data, const u64& offset) const noexcept {
    Pointer<s32> positions(new s32[size()]);
    u64 posCount = 0;
    const char* str = hold_->data(offset);
    const char* end = hold_->data(size());

    while (str < end) {
        if (*str == data) {
            positions[posCount++] = static_cast<s32>(str - hold_->data(0));
        }
        ++str;
    }

    positions.resize(posCount);
    return positions;
}

void String::verify_length() noexcept {
    if (hold_) {
        hold_->length = str::len(hold_->data.get());
    }
}

s32 String::compare(const String& other) const noexcept {
    return str::cmp(hold_->data, other.hold_->data);
}

String String::sub(const u64& offset, const u64& len) const noexcept {
    return String(hold_->data(offset), len);
}

String String::reverse() const noexcept {
    String reversed(*this);
    u64 len = size();
    for (u64 i = 0; i < len / 2; ++i) {
        char temp = reversed[i];
        reversed[i] = reversed[len - i - 1];
        reversed[len - i - 1] = temp;
    }
    return reversed;
}

String String::replace(Function<bool(char)> func, const char& targ) const noexcept {
    String result(*this);
    for (u64 i = 0; i < result.size(); ++i) {
        if (func(result[i])) {
            result[i] = targ;
        }
    }
    return result;
}

String String::sort(Function<bool(char,char)> func) const noexcept {
    String sorted(*this);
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

String operator+(const String& str1, const String& str2) {
    String result(str1);
    result += str2;
    return result;
}

String operator+(const char* str1, const String& str2) {
    String result(str1);
    result += str2;
    return result;
}

String operator+(const String& str1, const char* str2) {
    String result(str1);
    String tmp(str2);
    result += tmp;
    return result;
}

bool operator==(const String& str1, const char* str2) {
    String tmp(str2);
    return str1 == tmp;
}

bool operator==(const char* str1, const String& str2) {
    String tmp(str1);
    return str2 == tmp;
}

bool operator!=(const String& str1, const char* str2) {
    String tmp(str2);
    return str1 != tmp;
}

bool operator!=(const char* str1, const String& str2) {
    String tmp(str1);
    return str2 != tmp;
}

} // namespace core