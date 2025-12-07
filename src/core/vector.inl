#include "vector.hpp"

/* ========================================================================= */

namespace core {

template<typename T>
inline Vector<T>::Vector() noexcept {
    hold_ = Pointer<HOLD>(new HOLD{});
}

template<typename T>
inline Vector<T>::Vector(const T& element) noexcept {
    hold_ = Pointer<HOLD>(new HOLD{});
    hold_->data = Pointer<T>::make(1);
    hold_->data[0] = element;
}

template<typename T>
inline Vector<T>::Vector(const Pointer<T>& ptr) noexcept {
    hold_ = Pointer<HOLD>(new HOLD{});
    hold_->data = ptr;
    hold_->length = ptr.size();
}

template<typename T>
inline Vector<T>::Vector(u64 size) {
    hold_ = Pointer<HOLD>(new HOLD{});
    hold_->data = Pointer<T>::make(size);
    hold_->length = size;
}

template<typename T>
inline Vector<T>::Vector(const T* array, u64 size) noexcept {
    hold_ = Pointer<HOLD>(new HOLD{});
    if (array == nullptr || size == 0) {
        hold_->data = nullptr;
        return;
    }
    hold_->data = Pointer<T>::make(array, size);
}

template<typename T>
inline Vector<T>::Vector(const Vector &other) noexcept {
    _copy_(other);
}

template<typename T>
inline Vector<T>::Vector(const u64& n, const T& value) noexcept {
    hold_ = Pointer<HOLD>(new HOLD{});
    if (n == 0) {
        hold_->data = nullptr;
        return;
    }
    hold_->data = Pointer<T>::make(n, value);
}

template<typename T>
inline Vector<T>& Vector<T>::operator=(const Vector &other) noexcept {
    if (this != &other)
        _copy_(other);
    return *this;
}

template<typename T>
inline T Vector<T>::operator[](u64 n) const noexcept {
    return hold_->data[n];
}

template<typename T>
inline T& Vector<T>::operator[](u64 n) noexcept {
    return hold_->data[n];
}

template<typename T>
u64 Vector<T>::size() const noexcept {
    return hold_ ? hold_->data.size() : 0;
}

template<typename T>
inline u64 Vector<T>::length() const noexcept {
    return hold_ ? hold_->length : 0;
}

template<typename T>
inline bool Vector<T>::empty() const noexcept {
    return length() == 0;
}

template<typename T>
inline void Vector<T>::resize(u64 n) noexcept {
    hold_->data.resize(n);
}

template<typename T>
inline void Vector<T>::fill(const T& element) const noexcept {
    hold_->data.fill(element);
}

template<typename T>
inline void Vector<T>::push_front(const T& c) noexcept {
    resize(hold_->length + 1);
    for (u64 i = hold_->length - 1; i > 0; --i)
        hold_->data[i] = hold_->data[i - 1];
    hold_->data[0] = c;
}

template<typename T>
inline void Vector<T>::push_back(const T& c) noexcept {
    resize(hold_->length + 1);
    hold_->data[hold_->length - 1] = c;
}

template<typename T>
inline Optional<T> Vector<T>::pop_front() noexcept {
    if (empty()) return Optional<T>();

    T val = hold_->data[0];
    for (u64 i = 0; i < hold_->length - 1; ++i)
        hold_->data[i] = hold_->data[i + 1];
    resize(hold_->length - 1);
    return Optional<T>(val);
}

template<typename T>
inline Optional<T> Vector<T>::pop_back() noexcept {
    if (empty()) return Optional<T>();

    T val = hold_->data[hold_->length - 1];
    resize(hold_->length - 1);
    return Optional<T>(val);
}

template<typename T>
inline bool Vector<T>::operator==(const Vector<T>& oth) const noexcept {
    return (mem::cmp(hold_->data, oth.hold_->data) == 0);
}

template<typename T>
inline bool Vector<T>::operator!=(const Vector& oth) const noexcept {
    return !(*this == oth);
}

template<typename T>
inline void Vector<T>::insert(u64 index, const T &value) noexcept {
    if (index > hold_->length)
        return;

    resize(hold_->length + 1);
    for (u64 i = hold_->length - 1; i > index; --i)
        hold_->data[i] = hold_->data[i - 1];
    hold_->data[index] = value;
}

template<typename T>
T* Vector<T>::begin() const noexcept {
    return hold_->data.has_value() ? (T*)hold_->data : nullptr;
}

template<typename T>
inline T* Vector<T>::end() const noexcept {
    return begin() + hold_->length;
}

template<typename T>
inline T* Vector<T>::last() const noexcept {
    return hold_->length ? &hold_->data[hold_->length - 1] : nullptr;
}

template<typename T>
inline const T* Vector<T>::get() const noexcept {
    return hold_->data.has_value() ? (T*)hold_->data : nullptr;
}

template<typename T>
inline Pointer<T>& Vector<T>::ptr() const noexcept {
    return hold_->data;
}

template<typename T>
inline void Vector<T>::_copy_(const Vector &other) noexcept {
    hold_ = other.hold_;
}

}
