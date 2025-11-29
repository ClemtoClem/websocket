namespace core {

template<typename T>
inline circular_vector_t<T>::circular_vector_t() noexcept {
    obj = ptr_t<OBJECT>(new OBJECT{});
}

template<typename T>
inline circular_vector_t<T>::circular_vector_t(u64 size) {
    obj = ptr_t<OBJECT>(new OBJECT{});
    obj->data_ = ptr_t<T>::make(size);
    obj->length_ = size;
    obj->head_ = obj->tail_ = 0;
    obj->full_ = false;
}

template<typename T>
inline circular_vector_t<T>::circular_vector_t(const circular_vector_t &other) {
    _copy_(other);
}

template<typename T>
inline circular_vector_t<T>::~circular_vector_t() {
    // Destruction automatique par ptr_t
}

template<typename T>
inline circular_vector_t<T>& circular_vector_t<T>::operator=(const circular_vector_t& other) noexcept {
    if (this != &other)
        _copy_(other);
    return *this;
}

template<typename T>
inline T& circular_vector_t<T>::operator[](u64 i) const noexcept {
    return obj->data_[(obj->head_ + i) % obj->length_];
}

template<typename T>
inline u64 circular_vector_t<T>::size() const noexcept {
    return obj->data_.size();
}

template<typename T>
inline u64 circular_vector_t<T>::length() const noexcept {
    if (obj->full_)
        return obj->length_;
    if (obj->tail_ >= obj->head_)
        return obj->tail_ - obj->head_;
    return obj->length_ - obj->head_ + obj->tail_;
}

template<typename T>
inline bool circular_vector_t<T>::empty() const noexcept {
    return !obj->full_ && obj->head_ == obj->tail_;
}

template<typename T>
inline bool circular_vector_t<T>::full() const noexcept {
    return obj->full_;
}

template<typename T>
inline void circular_vector_t<T>::resize(u64 n) noexcept {
    circular_vector_t<T> tmp(n);
    u64 count = size();
    for (u64 i = 0; i < count && i < n; ++i)
        tmp.push_back((*this)[i]);
    *this = tmp;
}

template<typename T>
inline void circular_vector_t<T>::fill(const T& c) noexcept {
    for (u64 i = 0; i < obj->length_; ++i)
        obj->data_[i] = c;
    obj->head_ = 0;
    obj->tail_ = 0;
    obj->full_ = true;
}

template<typename T>
inline void circular_vector_t<T>::rotate(int positions) noexcept {
    if (obj->length_ == 0) return;
    obj->head_ = (obj->head_ + positions + obj->length_) % obj->length_;
    obj->tail_ = (obj->head_ + size()) % obj->length_;
}

template<typename T>
inline void circular_vector_t<T>::push_back(const T& c) noexcept {
    obj->data_[obj->tail_] = c;
    if (obj->full_)
        obj->head_ = (obj->head_ + 1) % obj->length_;
    obj->tail_ = (obj->tail_ + 1) % obj->length_;
    obj->full_ = (obj->head_ == obj->tail_);
}

template<typename T>
inline void circular_vector_t<T>::push_front(const T& c) noexcept {
    obj->head_ = (obj->head_ + obj->length_ - 1) % obj->length_;
    obj->data_[obj->head_] = c;
    if (obj->full_)
        obj->tail_ = (obj->tail_ + obj->length_ - 1) % obj->length_;
    obj->full_ = (obj->head_ == obj->tail_);
}

template<typename T>
inline optional_t<T> circular_vector_t<T>::pop_back() noexcept {
    if (empty()) return optional_t<T>();
    obj->tail_ = (obj->tail_ + obj->length_ - 1) % obj->length_;
    obj->full_ = false;
    return optional_t<T>(obj->data_[obj->tail_]);
}

template<typename T>
optional_t<T> circular_vector_t<T>::pop_front() noexcept {
    if (empty()) return optional_t<T>();
    T val = obj->data_[obj->head_];
    obj->head_ = (obj->head_ + 1) % obj->length_;
    obj->full_ = false;
    return optional_t<T>(val);
}

template<typename T>
void circular_vector_t<T>::insert(const u64& index, const T& value) noexcept {
    u64 idx = (obj->head_ + index) % obj->length_;
    obj->data_[idx] = value;
}

template<typename T>
T* circular_vector_t<T>::begin() const noexcept {
    return &obj->data_[obj->head_];
}

template<typename T>
T* circular_vector_t<T>::end() const noexcept {
    return &obj->data_[obj->tail_];
}

template<typename T>
T* circular_vector_t<T>::first() const noexcept {
    return &obj->data_[0];
}

template<typename T>
T* circular_vector_t<T>::last() const noexcept {
    return &obj->data_[obj->length_ - 1];
}

template<typename T>
const T* circular_vector_t<T>::c_arr() const noexcept {
    return obj->data_.get();
}

template<typename T>
void circular_vector_t<T>::_copy_(const circular_vector_t& other) noexcept {
    obj = ptr_t<OBJECT>(new OBJECT{});
    obj->data_ = other.obj->data_;
    obj->length_ = other.obj->length_;
    obj->head_ = other.obj->head_;
    obj->tail_ = other.obj->tail_;
    obj->full_ = other.obj->full_;
}

} // namespace core
