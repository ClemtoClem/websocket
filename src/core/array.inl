#include "array.hpp"
namespace core {

template<typename T>
inline array_t<T>::array_t() noexcept : data_(nullptr, 0) {}

template<typename T>
inline array_t<T>::array_t(u64 size) : data_(new T[size], size) {}

template<typename T>
inline array_t<T>::array_t(const array_t &other) {
    _copy_(other);
}

template<typename T>
inline array_t<T>::~array_t() {}

template<typename T>
inline array_t<T>& array_t<T>::operator=(const array_t& other) noexcept {
    if (this != &other) {
        data_.free();
        _copy_(other);
    }
    return *this;
}

template<typename T>
inline T& array_t<T>::operator[](u64 i) noexcept {
    return data_[i];
}

template<typename T>
inline const T& array_t<T>::operator[](u64 i) const noexcept {
    return data_[i];
}

template<typename T>
inline u64 array_t<T>::size() const noexcept {
    return data_.size();
}

template<typename T>
inline bool array_t<T>::empty() const noexcept {
    return data_.empty();
}

template<typename T>
inline void array_t<T>::resize(u64 n) noexcept {
    data_.resize(n);
}

template<typename T>
inline void array_t<T>::fill(const T& c) noexcept {
    data_.fill(c);
}

template<typename T>
inline void array_t<T>::invert() noexcept {
    u64 n = size();
    for (u64 i = 0; i < n / 2; ++i) {
        T temp = data_[i];
        data_[i] = data_[n - i - 1];
        data_[n - i - 1] = temp;
    }
}

template<typename T>
inline void array_t<T>::set(array_t<T> other, u64 pos, u64 begin) const noexcept {
    for (u64 i = begin; i < other.size(); i++) {
        if (i+pos < size()) {
            data_[i+pos] = other[i];
        } else {
            break;
        }
    }
}

template<typename T>
inline optional_t<array_t<T>> array_t<T>::sub(u64 begin, u64 len) const noexcept {
    if (begin + len > size()) {
        return optional_t<array_t<T>>();
    }

    array_t sub_array(len);
    for (u64 i = 0; i < len; ++i) {
        sub_array[i] = data_[begin + i];
    }
    return optional_t<array_t<T>>(sub_array);
}

template<typename T>
inline T* array_t<T>::begin() const noexcept {
    return data_.begin();
}

template<typename T>
inline T* array_t<T>::end() const noexcept {
    return data_.end();
}

template <typename T>
inline const T *array_t<T>::c_arr() const noexcept {
    return &data_;
}

template <typename T>
inline void array_t<T>::_copy_(const array_t &other) noexcept {
    data_ = other.data_;
}

}