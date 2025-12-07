#ifndef CORE_PAIR_HPP
#define CORE_PAIR_HPP

namespace core {

/**
 * @brief A class to represent a key-value pair.
 *
 * @tparam Key The type of the key.
 * @tparam Value The type of the value.
 */
template <typename Key, typename Value>
class Pair {
public:
    Key first;   /**< The key. */
    Value second; /**< The value. */

    /**
     * @brief Constructor for Pair.
     * @param key The key.
     * @param value The value.
     */
    Pair(const Key& key, const Value& value) : first(key), second(value) {}

    /**
     * @brief Creates the Pair from another pair.
     * @param pair Another pair
     */
    Pair(const Pair& other) : first(other.first), second(other.second) {}

    /**
     * @brief Default constructor for Pair.
     */
    Pair() = default;
};

}

#endif /* CORE_PAIR_HPP */
