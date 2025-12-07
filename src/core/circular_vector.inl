#include "circular_vector.hpp"

namespace core {

template<typename T>
inline CircularVector<T>::CircularVector() noexcept {
    hold_ = Pointer<HOLD>(new HOLD{});
}

template<typename T>
inline CircularVector<T>::CircularVector(u64 size) {
    hold_ = Pointer<HOLD>(new HOLD{});
    hold_->data = Pointer<T>::make(size);
    hold_->length = size;
    hold_->head = hold_->tail = 0;
    hold_->full_ = false;
}

template<typename T>
inline CircularVector<T>::CircularVector(const CircularVector &other) {
    _copy_(other);
}

template<typename T>
inline CircularVector<T>::~CircularVector() {
    // Destruction automatique par Pointer
}

template<typename T>
inline CircularVector<T>& CircularVector<T>::operator=(const CircularVector& other) noexcept {
    if (this != &other)
        _copy_(other);
    return *this;
}

template<typename T>
inline T& CircularVector<T>::operator[](u64 i) const noexcept {
    return hold_->data[(hold_->head + i) % hold_->length];
}

template<typename T>
inline u64 CircularVector<T>::size() const noexcept {
    return hold_->data.size();
}

template<typename T>
inline u64 CircularVector<T>::length() const noexcept {
    if (hold_->full_)
        return hold_->length;
    if (hold_->tail >= hold_->head)
        return hold_->tail - hold_->head;
    return hold_->length - hold_->head + hold_->tail;
}

template<typename T>
inline bool CircularVector<T>::empty() const noexcept {
    return !hold_->full_ && hold_->head == hold_->tail;
}

template<typename T>
inline bool CircularVector<T>::full() const noexcept {
    return hold_->full_;
}

template<typename T>
inline void CircularVector<T>::resize(u64 n) noexcept {
    CircularVector<T> tmp(n);
    u64 count = size();
    for (u64 i = 0; i < count && i < n; ++i)
        tmp.push_back((*this)[i]);
    *this = tmp;
}

template<typename T>
inline void CircularVector<T>::fill(const T& c) noexcept {
    for (u64 i = 0; i < hold_->length; ++i)
        hold_->data[i] = c;
    hold_->head = 0;
    hold_->tail = 0;
    hold_->full_ = true;
}

template<typename T>
inline void CircularVector<T>::rotate(int positions) noexcept {
    if (hold_->length == 0) return;
    hold_->head = (hold_->head + positions + hold_->length) % hold_->length;
    hold_->tail = (hold_->head + size()) % hold_->length;
}

template<typename T>
inline void CircularVector<T>::push_back(const T& c) noexcept {
    hold_->data[hold_->tail] = c;
    if (hold_->full_)
        hold_->head = (hold_->head + 1) % hold_->length;
    hold_->tail = (hold_->tail + 1) % hold_->length;
    hold_->full_ = (hold_->head == hold_->tail);
}

template<typename T>
inline void CircularVector<T>::push_front(const T& c) noexcept {
    hold_->head = (hold_->head + hold_->length - 1) % hold_->length;
    hold_->data[hold_->head] = c;
    if (hold_->full_)
        hold_->tail = (hold_->tail + hold_->length - 1) % hold_->length;
    hold_->full_ = (hold_->head == hold_->tail);
}

template<typename T>
inline Optional<T> CircularVector<T>::pop_back() noexcept {
    if (empty()) return Optional<T>();
    hold_->tail = (hold_->tail + hold_->length - 1) % hold_->length;
    hold_->full_ = false;
    return Optional<T>(hold_->data[hold_->tail]);
}

template<typename T>
Optional<T> CircularVector<T>::pop_front() noexcept {
    if (empty()) return Optional<T>();
    T val = hold_->data[hold_->head];
    hold_->head = (hold_->head + 1) % hold_->length;
    hold_->full_ = false;
    return Optional<T>(val);
}

template<typename T>
void CircularVector<T>::insert(const u64& index, const T& value) noexcept {
    u64 idx = (hold_->head + index) % hold_->length;
    hold_->data[idx] = value;
}

template<typename T>
T* CircularVector<T>::begin() const noexcept {
    return &hold_->data[hold_->head];
}

template<typename T>
T* CircularVector<T>::end() const noexcept {
    return &hold_->data[hold_->tail];
}

template<typename T>
T* CircularVector<T>::first() const noexcept {
    return &hold_->data[0];
}

template<typename T>
T* CircularVector<T>::last() const noexcept {
    return &hold_->data[hold_->length - 1];
}

template<typename T>
const T* CircularVector<T>::c_arr() const noexcept {
    return hold_->data.get();
}

template<typename T>
void CircularVector<T>::_copy_(const CircularVector& other) noexcept {
    hold_ = Pointer<HOLD>(new HOLD{});
    hold_->data = other.hold_->data;
    hold_->length = other.hold_->length;
    hold_->head = other.hold_->head;
    hold_->tail = other.hold_->tail;
    hold_->full_ = other.hold_->full_;
}

} // namespace core
