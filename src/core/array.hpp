#ifndef CORE_ARRAY_HPP
#define CORE_ARRAY_HPP

#include "coroutine.hpp"
#include "ptr.hpp"
#include "optional.hpp"

namespace core {

/**
 * @brief A class to manage dynamic arrays.
 */
template<typename T>
class array_t {
public:
    array_t() noexcept;

    explicit array_t(u64 size);

    array_t(const array_t &other);

    ~array_t();

    /* --------------------------------------------------------------------- */

    /**
     * @brief Assignment operator.
     * @param other The array_t to copy from.
     * @return Reference to this array_t.
     */
    array_t& operator=(const array_t& other) noexcept;

    /**
     * @brief Array index operator.
     * @param i The index.
     * @return Reference to the element at the specified index.
     */
    T& operator[](u64 i) noexcept;

    /**
     * @brief Array index operator.
     * @param i The index.
     * @return Reference to the element at the specified index.
     */
    const T& operator[](u64 i) const noexcept;

    /* --------------------------------------------------------------------- */

    /**
     * @brief Gets the size of the array.
     * @return The size of the array.
     */
    u64 size() const noexcept;

    /**
     * @brief Checks if the array is empty.
     * @return True if the array is empty.
     */
    bool empty() const noexcept;

    /* --------------------------------------------------------------------- */

    /**
     * @brief Resizes the array to a specified size.
     * @param n The new size of the array.
     */
    void resize(u64 n) noexcept;

    /**
     * @brief Fills the array with a specified value.
     * @param c The value to fill the array with.
     */
    void fill(const T& c) noexcept;

    /**
     * @brief Inverts the array.
     */
    void invert() noexcept;

    /**
     * @brief Copy a part other array.
     * @param pos The position to start copy value.
     * @param begin The staring position to read in other array.
     * @return The sub-array.
     */
    void set(array_t<T> other, u64 pos = 0, u64 begin = 0) const noexcept;

    /**
     * @brief Extracts a sub-array.
     * @param begin The starting index.
     * @param len The length of the sub-array.
     * @return The sub-array.
     */
    optional_t<array_t<T>> sub(u64 begin, u64 len) const noexcept;

    /**
     * @brief Gets the begin address of the array.
     * @return The begin address.
     */
    T* begin() const noexcept;

    /**
     * @brief Gets the end address of the array.
     * @return The end address.
     */
    T* end() const noexcept;

    /* --------------------------------------------------------------------- */

    /**
     * @brief Gets the C-style array of the array_t.
     * @return The C-style array.
     */
    const T* c_arr() const noexcept;

    /* --------------------------------------------------------------------- */

private:
    ptr_t<T> data_;

    void _copy_(const array_t& other) noexcept;

};

} /* namespace core */

#include "array.inl"

#endif /* CORE_ARRAY_HPP */
