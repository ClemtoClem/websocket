#include "array.hpp"
namespace core {

template<typename T>
inline Array<T>::Array() noexcept : data_(nullptr, 0) {}

template<typename T>
inline Array<T>::Array(u64 size) : data_(new T[size], size) {}

template<typename T>
inline Array<T>::Array(const Array &other) {
    _copy_(other);
}

template<typename T>
inline Array<T>::~Array() {}

template<typename T>
inline Array<T>& Array<T>::operator=(const Array& other) noexcept {
    if (this != &other) {
        data_.free();
        _copy_(other);
    }
    return *this;
}

template<typename T>
inline T& Array<T>::operator[](u64 i) noexcept {
    return data_[i];
}

template<typename T>
inline const T& Array<T>::operator[](u64 i) const noexcept {
    return data_[i];
}

template<typename T>
inline u64 Array<T>::size() const noexcept {
    return data_.size();
}

template<typename T>
inline bool Array<T>::empty() const noexcept {
    return data_.empty();
}

template<typename T>
inline void Array<T>::resize(u64 n) noexcept {
    data_.resize(n);
}

template<typename T>
inline void Array<T>::fill(const T& c) noexcept {
    data_.fill(c);
}

template<typename T>
inline void Array<T>::invert() noexcept {
    u64 n = size();
    for (u64 i = 0; i < n / 2; ++i) {
        T temp = data_[i];
        data_[i] = data_[n - i - 1];
        data_[n - i - 1] = temp;
    }
}

template<typename T>
inline void Array<T>::set(Array<T> other, u64 pos, u64 begin) const noexcept {
    for (u64 i = begin; i < other.size(); i++) {
        if (i+pos < size()) {
            data_[i+pos] = other[i];
        } else {
            break;
        }
    }
}

template<typename T>
inline Optional<Array<T>> Array<T>::sub(u64 begin, u64 len) const noexcept {
    if (begin + len > size()) {
        return Optional<Array<T>>();
    }

    Array sub_array(len);
    for (u64 i = 0; i < len; ++i) {
        sub_array[i] = data_[begin + i];
    }
    return Optional<Array<T>>(sub_array);
}

template<typename T>
inline T* Array<T>::begin() const noexcept {
    return data_.begin();
}

template<typename T>
inline T* Array<T>::end() const noexcept {
    return data_.end();
}

template <typename T>
inline const T *Array<T>::c_arr() const noexcept {
    return &data_;
}

template <typename T>
inline void Array<T>::_copy_(const Array &other) noexcept {
    data_ = other.data_;
}

}