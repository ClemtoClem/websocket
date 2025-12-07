#include "map.hpp"

namespace core {

template <typename Key, typename Value>
inline Map<Key, Value>::Map() noexcept {
    hold_ = Pointer<HOLD>(new HOLD{});
}

template <typename Key, typename Value>
inline void Map<Key, Value>::insert(const Key& key, const Value& value) {
    hold_->queue.push_back(Pair<Key, Value>(key, value));
}


template<typename Key, typename Value>
inline Optional<Value> Map<Key, Value>::get(u64 index) {
    return Optional<Value>();
}

template <typename Key, typename Value>
inline Optional<Value> Map<Key, Value>::at(const Key& key) {
    for (u64 i = 0; i < hold_->queue.size(); ++i) {
        if (hold_->queue[i].has_value()) {
            if (hold_->queue[i].value().first == key) {
                return Optional<Value>(hold_->queue[i].value().second);
            }
        }
    }
    return Optional<Value>(); // Return an empty optional
}

template <typename Key, typename Value>
inline Optional<Value> Map<Key, Value>::operator[](const Key &key) {
    return hold_->queue.at(key);
}

template <typename Key, typename Value>
inline bool Map<Key, Value>::contains(const Key& key) const {
    for (u64 i = 0; i < hold_->queue.size(); ++i) {
        if (hold_->queue[i].has_value()) {
            if (hold_->queue[i].value().first == key) {
                return true;
            }
        }
    }
    return false;
}

template <typename Key, typename Value>
inline bool Map<Key, Value>::remove(const Key& key) {
    for (u64 i = 0; i < hold_->queue.size(); ++i) {
        if (hold_->queue[i].has_value()) {
            if (hold_->queue[i].value().first == key) {
                hold_->queue.remove(i); // Remove the element at index i
                return true;
            }
        }
    }
    return false;
}

template <typename Key, typename Value>
inline u64 Map<Key, Value>::size() const {
    return hold_->queue.size();
}

template <typename Key, typename Value>
inline bool Map<Key, Value>::empty() const {
    return hold_->queue.empty();
}

template <typename Key, typename Value>
inline void Map<Key, Value>::clear() {
    hold_->queue = Queue<Pair<Key, Value>>(); // Clear the queue
}

template<typename Key, typename Value>
inline void Map<Key, Value>::_copy_(const Map& other) noexcept {
    hold_ = other.hold_;
}

}