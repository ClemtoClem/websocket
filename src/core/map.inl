#include "map.hpp"

namespace core {

template <typename Key, typename Value>
inline map_t<Key, Value>::map_t() noexcept {
    obj = ptr_t<OBJECT>(new OBJECT{});
}

template <typename Key, typename Value>
inline void map_t<Key, Value>::insert(const Key& key, const Value& value) {
    obj->queue_.push_back(pair_t<Key, Value>(key, value));
}


template<typename Key, typename Value>
inline optional_t<Value> map_t<Key, Value>::get(u64 index) {
    return optional_t<Value>();
}

template <typename Key, typename Value>
inline optional_t<Value> map_t<Key, Value>::at(const Key& key) {
    for (u64 i = 0; i < obj->queue_.size(); ++i) {
        if (obj->queue_[i].has_value()) {
            if (obj->queue_[i].value().first == key) {
                return optional_t<Value>(obj->queue_[i].value().second);
            }
        }
    }
    return optional_t<Value>(); // Return an empty optional
}

template <typename Key, typename Value>
inline optional_t<Value> map_t<Key, Value>::operator[](const Key &key) {
    return obj->queue_.at(key);
}

template <typename Key, typename Value>
inline bool map_t<Key, Value>::contains(const Key& key) const {
    for (u64 i = 0; i < obj->queue_.size(); ++i) {
        if (obj->queue_[i].has_value()) {
            if (obj->queue_[i].value().first == key) {
                return true;
            }
        }
    }
    return false;
}

template <typename Key, typename Value>
inline bool map_t<Key, Value>::remove(const Key& key) {
    for (u64 i = 0; i < obj->queue_.size(); ++i) {
        if (obj->queue_[i].has_value()) {
            if (obj->queue_[i].value().first == key) {
                obj->queue_.remove(i); // Remove the element at index i
                return true;
            }
        }
    }
    return false;
}

template <typename Key, typename Value>
inline u64 map_t<Key, Value>::size() const {
    return obj->queue_.size();
}

template <typename Key, typename Value>
inline bool map_t<Key, Value>::empty() const {
    return obj->queue_.empty();
}

template <typename Key, typename Value>
inline void map_t<Key, Value>::clear() {
    obj->queue_ = queue_t<pair_t<Key, Value>>(); // Clear the queue_
}

template<typename Key, typename Value>
inline void map_t<Key, Value>::_copy_(const map_t& other) noexcept {
    obj = other.obj;
}

}