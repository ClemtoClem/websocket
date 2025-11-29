#ifndef CORE_MAP_HPP
#define CORE_MAP_HPP

/* ========================================================================= */

#include "coroutine.hpp"
#include "ptr.hpp"
#include "pair.hpp"
#include "queue.hpp"
#include "optional.hpp"

/* ========================================================================= */

namespace core {

/**
 * @brief A class to represent a map (dictionary) of key-value pairs.
 *
 * @tparam Key The type of the key.
 * @tparam Value The type of the value.
 */
template <typename Key, typename Value>
class map_t {
public:
    map_t() noexcept;

    /* --------------------------------------------------------------------- */

    /**
     * @brief Inserts a key-value pair into the map.
     * @param key The key.
     * @param value The value.
     */
    void insert(const Key& key, const Value& value);

    /**
     * @brief Accesses the value at a specified index.
     * @param index The index of the value to access.
     * @return A optional_t to the value at the specified index.
     */
    optional_t<Value> get(u64 index);

    /**
     * @brief Retrieves the value associated with a key.
     * @param key The key.
     * @return An optional containing the value associated with the key, or an empty optional if the key is not found.
     */
    optional_t<Value> at(const Key& key);

    /**
     * @brief Overload of the [] operator to access the value associated with a key.
     * @param key The key.
     * @return An optional containing the value associated with the key, or an empty optional if the key is not found.
     */
    optional_t<Value> operator[](const Key& key);

    /* --------------------------------------------------------------------- */

    /**
     * @brief Checks if the map contains a key.
     * @param key The key.
     * @return True if the map contains the key.
     */
    bool contains(const Key& key) const;

    /**
     * @brief Removes a key-value pair from the map.
     * @param key The key.
     * @return True if the node has removed, false otherwise.
     */
    bool remove(const Key& key);

    /**
     * @brief Gets the size of the map.
     * @return The size of the map.
     */
    u64 size() const;

    /**
     * @brief Checks if the map is empty.
     * @return True if the map is empty.
     */
    bool empty() const;

    /**
     * @brief Clears the map.
     */
    void clear();

protected:

    struct OBJECT {
        queue_t<pair_t<Key, Value>> queue_; /**< Queue of key-value pairs. */
    };

    ptr_t<OBJECT> obj; /**< Pointer to the node. */

    void _copy_(const map_t& other) noexcept;
};

}

/* ========================================================================= */

#include "map.inl"

/* ========================================================================= */

#endif /* CORE_MAP_HPP */
