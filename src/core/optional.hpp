#ifndef CORE_OPTIONAL_HPP
#define CORE_OPTIONAL_HPP

namespace core {

/**
 * @brief A class to represent an optional value.
 *
 * This class can either hold a value of type T or be empty.
 *
 * @tparam T The type of the value.
 */
template <typename T>
class optional_t {
public:
    /**
     * @brief Default constructor. Creates an empty optional.
     */
    optional_t() : has_value_(false) {}

    /**
     * @brief Constructor that initializes the optional with a value.
     * @param value The value to store.
     */
    optional_t(const T& value) : has_value_(true), value_(value) {}

    /**
     * @brief Checks if the optional has a value.
     * @return True if the optional has a value.
     */
    bool has_value() const {
        return has_value_;
    }

    /**
     * @brief Gets the value stored in the optional.
     * @return The stored value.
     */
    T& value() {
        return value_;
    }

    /**
     * @brief Gets the value stored in the optional (const version).
     * @return The stored value.
     */
    const T& value() const {
        return value_;
    }

private:
    bool has_value_; /**< Indicates whether the optional has a value. */
    T value_;        /**< The stored value. */
};

}

#endif /* CORE_OPTIONAL_HPP */
