#include "memory.hpp"
#include "types.hpp"
#include "ptr.hpp"

/* ========================================================================= */

namespace core {
    template<typename T>
    inline ptr_t<T> ptr_t<T>::make(const u64& size) {
        ptr_t<T> alloc = ptr_t<T>(new T[size], size); // allocation
        mem::fill(alloc, size, static_cast<T>(0)); // remplit le tableau avec des zéro
        return alloc;
    }

    template<typename T>
    inline ptr_t<T> ptr_t<T>::make(const T* raw) {
        T* alloc = new T[1];
        *alloc = *raw; // copie du seul élément
        return ptr_t<T>(alloc, 1);
    }

    template<typename T>
    inline ptr_t<T> ptr_t<T>::make(const T* raw, const u64& size) {
        ptr_t<T> alloc = ptr_t<T>(new T[size], size);
        mem::copy(alloc, size, raw); // copie le tableau
        return alloc;
    }

    template<typename T>
    inline ptr_t<T> ptr_t<T>::make(const u64& size, const T& value) {
        ptr_t<T> alloc = ptr_t<T>(new T[size], size);
        mem::fill(alloc, size, value); // remplit le tableau
        return alloc;
    }

    template<typename T>
    inline ptr_t<T>::ptr_t() noexcept : value_(nullptr), size_(nullptr), offset_(nullptr), ref_count_(nullptr) {}

    template<typename T>
    inline ptr_t<T>::ptr_t(T* raw) noexcept : value_(raw), size_(new u64(1)), offset_(new u64(0)), ref_count_(new u64(1)) {}

    template<typename T>
    inline ptr_t<T>::ptr_t(T* raw, u64 size) noexcept : value_(raw), size_(new u64(size)), offset_(new u64(0)), ref_count_(new u64(1)) {}

    template<typename T>
    inline ptr_t<T>::ptr_t(T* raw, u64 size, u64 offset) noexcept : value_(raw), size_(new u64(size)), offset_(new u64(offset)), ref_count_(new u64(1)) {}

    template <typename T>
    inline ptr_t<T>::~ptr_t() noexcept {
        reset();
    }

    template<typename T>
    inline ptr_t<T>::ptr_t(const ptr_t<T> &other) noexcept {
        _copy_(other);
    }

    template <typename T>
    inline ptr_t<T>::ptr_t(ptr_t<T> &&other) noexcept {
        _move_(type::move(other));
    }

    template<typename T>
    inline ptr_t<T>& ptr_t<T>::operator=(const ptr_t<T>& other) noexcept {
        if (this->value_ != &other) {
            _copy_(other);
        }
        return *this;
    }

    template<typename T>
    inline ptr_t<T>& ptr_t<T>::operator=(ptr_t<T>&& other) noexcept {
        if (this->value_ != &other) {
            _move_(type::move(other));
        }
        return *this;
    }

    template<typename T>
    inline ptr_t<T>::operator bool() const {
        return value_ != nullptr;
    }

    template<typename T>
    inline ptr_t<T>::operator T*() const {
        return value_;
    }

    template<typename T>
    inline T* ptr_t<T>::operator->() const noexcept {
        return value_;
    }

    template<typename T>
    inline T& ptr_t<T>::operator*() const noexcept {
        return *value_;
    }

    template<typename T>
    inline T* ptr_t<T>::operator&() const noexcept {
        return value_;
    }

    template<typename T>
    inline T& ptr_t<T>::operator[](u64 index) const noexcept {
        u64 absolute_index = index + (*offset_);
        if (absolute_index >= *size_) {
            if (*size_ > 0) return value_[0];
        }
        return value_[absolute_index];
    }

    template <typename T>
    inline T* ptr_t<T>::operator()(u64 index) const noexcept {
        if (index + offset() >= size()) return nullptr;
        return value_ + offset() + index;
    }

    template <typename T>
    inline bool ptr_t<T>::operator==(const ptr_t<T> &other) const {
        return value_ == other.value_;
    }

    template<typename T>
    inline bool ptr_t<T>::operator==(T *raw) const {
        return value_ == raw;
    }

    template<typename T>
    inline bool ptr_t<T>::operator!=(const ptr_t<T>& other) const {
        return value_ != other.value_;
    }

    template<typename T>
    inline bool ptr_t<T>::operator!=(T *raw) const {
        return value_ != raw;
    }

    template<typename T>
    inline bool ptr_t<T>::has_value() const noexcept {
        return value_ != nullptr;
    }

    template<typename T>
    inline u64 ptr_t<T>::size() const noexcept {
        return size_ ? *size_ : 0;
    }

    template<typename T>
    inline u64 ptr_t<T>::count() const noexcept {
        return ref_count_ ? *ref_count_ : 0;
    }

    template<typename T>
    inline bool ptr_t<T>::empty() const noexcept {
        return size() == 0;
    }

    template<typename T>
    inline bool ptr_t<T>::null() const noexcept {
        return value_ == nullptr;
    }

    template<typename T>
    inline u64 ptr_t<T>::offset() const noexcept {
        return offset_ ? *offset_ : 0;
    }

    template<typename T>
    inline bool ptr_t<T>::set_offset(u64 new_offset) noexcept {
        if (new_offset < *size_) {
            *offset_ = new_offset;
            return true;
        }
        return false;
    }

    template<typename T>
    inline bool ptr_t<T>::operator+=(const u64& delta) noexcept {
        u64 new_offset = *offset_ + delta;
        return set_offset(new_offset);
    }

    template<typename T>
    inline bool ptr_t<T>::operator-=(const u64& delta) noexcept {
        // Éviter l'underflow pour les u64, l'opération new_offset doit être positive
        if (delta <= *offset_) {
            u64 new_offset = *offset_ - delta;
            return set_offset(new_offset);
        }
        return false;
    }

    template<typename T>
    inline T* ptr_t<T>::end() const noexcept {
        return value_ + size();
    }

    template<typename T>
    inline T* ptr_t<T>::begin() const noexcept {
        return value_;
    }

    template<typename T>
    inline void ptr_t<T>::free() const noexcept {
        *ref_count_ = 0;
    }

    template< class T >
    inline void ptr_t<T>::reset() noexcept {
        if (count() == 0) {
            return;
        }

        if (((*ref_count_)--) == 0) {
            if (value_) {
                if (*size_ == 0) {
                    delete value_;
                } else {
                    delete[] value_;
                }
            }
            if (offset_) {
                delete offset_;
            }
            delete ref_count_;
            delete size_;
        }

        size_      = nullptr;
        ref_count_ = nullptr;
        value_     = nullptr;
        offset_    = nullptr;
    }

    template<typename T>
    inline void ptr_t<T>::resize(u64 n, u64 offset) noexcept {
        if (!size_ || !value_) {
            value_ = new T[n];
            mem::zero(value_, n);
            size_ = new u64(n);
            return;
        }

        T* new_value = new T[n];
        u64 copy_size = min(n - offset, *size_);
        for (u64 i = 0; i < copy_size; ++i) {
            new_value[i + offset] = value_[i];
        }
        delete[] value_;
        value_ = new_value;
        *size_ = n;
    }

    template<typename T>
    inline T* ptr_t<T>::get() const noexcept {
        return value_;
    }

    template<typename T>
    inline void ptr_t<T>::fill(const T& c) const noexcept {
        if (value_) {
            for (u64 i = 0; i < size(); ++i) {
                value_[i] = c;
            }
        }
    }

    template<typename T>
    inline ptr_t<T> ptr_t<T>::copy() const noexcept {
        if (count() > 0 && size() == 0) {
            return new T(*value_);
        } else if (count() > 0 && size() > 0) {
            auto n_buffer = pointer_t<T>(size());
            mem::copy(n_buffer, value_, size());
            return n_buffer;
        }
        return nullptr;
    }

    template<typename T>
    inline void ptr_t<T>::_copy_(const ptr_t<T>& other) noexcept {
        if (other.count() == 0UL) {
            return;
        }
        reset();

        value_     = other.value_;
        size_      = other.size_;
        offset_    = other.offset_;
        ref_count_ = other.ref_count_;

        if (ref_count_) {
            (*ref_count_)++;
        }
    }

    template<typename T>
    inline void ptr_t<T>::_move_(ptr_t<T>&& other) noexcept {
        if (other.count() == 0UL) {
            return;
        }
        reset();

        value_     = other.value_;
        size_      = other.size_;
        offset_    = other.offset_;
        ref_count_ = other.ref_count_;

        other.value_     = nullptr;
        other.size_      = nullptr;
        other.offset_    = nullptr;
        other.ref_count_ = nullptr;
    }

} /* namespace core */