#include "vector.hpp"

/* ========================================================================= */

namespace core {

template<typename T>
inline vector_t<T>::vector_t() noexcept {
    obj = ptr_t<OBJECT>(new OBJECT{});
}

template<typename T>
inline vector_t<T>::vector_t(const T& element) noexcept {
    obj = ptr_t<OBJECT>(new OBJECT{});
    obj->data_ = ptr_t<T>::make(1);
    obj->data_[0] = element;
}

template<typename T>
inline vector_t<T>::vector_t(const ptr_t<T>& ptr) noexcept {
    obj = ptr_t<OBJECT>(new OBJECT{});
    obj->data_ = ptr;
    obj->length_ = ptr.size();
}

template<typename T>
inline vector_t<T>::vector_t(u64 size) {
    obj = ptr_t<OBJECT>(new OBJECT{});
    obj->data_ = ptr_t<T>::make(size);
    obj->length_ = size;
}

template<typename T>
inline vector_t<T>::vector_t(const T* array, u64 size) noexcept {
    obj = ptr_t<OBJECT>(new OBJECT{});
    if (array == nullptr || size == 0) {
        obj->data_ = nullptr;
        return;
    }
    obj->data_ = ptr_t<T>::make(array, size);
}

template<typename T>
inline vector_t<T>::vector_t(const vector_t &other) noexcept {
    _copy_(other);
}

template<typename T>
inline vector_t<T>::vector_t(const u64& n, const T& value) noexcept {
    obj = ptr_t<OBJECT>(new OBJECT{});
    if (n == 0) {
        obj->data_ = nullptr;
        return;
    }
    obj->data_ = ptr_t<T>::make(n, value);
}

template<typename T>
inline vector_t<T>& vector_t<T>::operator=(const vector_t &other) noexcept {
    if (this != &other)
        _copy_(other);
    return *this;
}

template<typename T>
inline T vector_t<T>::operator[](u64 n) const noexcept {
    return obj->data_[n];
}

template<typename T>
inline T& vector_t<T>::operator[](u64 n) noexcept {
    return obj->data_[n];
}

template<typename T>
u64 vector_t<T>::size() const noexcept {
    return obj ? obj->data_.size() : 0;
}

template<typename T>
inline u64 vector_t<T>::length() const noexcept {
    return obj ? obj->length_ : 0;
}

template<typename T>
inline bool vector_t<T>::empty() const noexcept {
    return length() == 0;
}

template<typename T>
inline void vector_t<T>::resize(u64 n) noexcept {
    obj->data_.resize(n);
}

template<typename T>
inline void vector_t<T>::fill(const T& element) const noexcept {
    obj->data_.fill(element);
}

template<typename T>
inline void vector_t<T>::push_front(const T& c) noexcept {
    resize(obj->length_ + 1);
    for (u64 i = obj->length_ - 1; i > 0; --i)
        obj->data_[i] = obj->data_[i - 1];
    obj->data_[0] = c;
}

template<typename T>
inline void vector_t<T>::push_back(const T& c) noexcept {
    resize(obj->length_ + 1);
    obj->data_[obj->length_ - 1] = c;
}

template<typename T>
inline optional_t<T> vector_t<T>::pop_front() noexcept {
    if (empty()) return optional_t<T>();

    T val = obj->data_[0];
    for (u64 i = 0; i < obj->length_ - 1; ++i)
        obj->data_[i] = obj->data_[i + 1];
    resize(obj->length_ - 1);
    return optional_t<T>(val);
}

template<typename T>
inline optional_t<T> vector_t<T>::pop_back() noexcept {
    if (empty()) return optional_t<T>();

    T val = obj->data_[obj->length_ - 1];
    resize(obj->length_ - 1);
    return optional_t<T>(val);
}

template<typename T>
inline bool vector_t<T>::operator==(const vector_t<T>& oth) const noexcept {
    return (mem::cmp(obj->data_, oth.obj->data_) == 0);
}

template<typename T>
inline bool vector_t<T>::operator!=(const vector_t& oth) const noexcept {
    return !(*this == oth);
}

template<typename T>
inline void vector_t<T>::insert(u64 index, const T &value) noexcept {
    if (index > obj->length_)
        return;

    resize(obj->length_ + 1);
    for (u64 i = obj->length_ - 1; i > index; --i)
        obj->data_[i] = obj->data_[i - 1];
    obj->data_[index] = value;
}

template<typename T>
T* vector_t<T>::begin() const noexcept {
    return obj->data_.has_value() ? (T*)obj->data_ : nullptr;
}

template<typename T>
inline T* vector_t<T>::end() const noexcept {
    return begin() + obj->length_;
}

template<typename T>
inline T* vector_t<T>::last() const noexcept {
    return obj->length_ ? &obj->data_[obj->length_ - 1] : nullptr;
}

template<typename T>
inline const T* vector_t<T>::get() const noexcept {
    return obj->data_.has_value() ? (T*)obj->data_ : nullptr;
}

template<typename T>
inline ptr_t<T>& vector_t<T>::ptr() const noexcept {
    return obj->data_;
}

template<typename T>
inline void vector_t<T>::_copy_(const vector_t &other) noexcept {
    obj = other.obj;
}

}
