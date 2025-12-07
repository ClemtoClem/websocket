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
class Array {
public:
    Array() noexcept;

    explicit Array(u64 size);

    Array(const Array &other);

    ~Array();

    /* --------------------------------------------------------------------- */

    /**
     * @brief Assignment operator.
     * @param other The Array to copy from.
     * @return Reference to this Array.
     */
    Array& operator=(const Array& other) noexcept;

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
    void set(Array<T> other, u64 pos = 0, u64 begin = 0) const noexcept;

    /**
     * @brief Extracts a sub-array.
     * @param begin The starting index.
     * @param len The length of the sub-array.
     * @return The sub-array.
     */
    Optional<Array<T>> sub(u64 begin, u64 len) const noexcept;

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
     * @brief Gets the C-style array of the Array.
     * @return The C-style array.
     */
    const T* c_arr() const noexcept;

    /* --------------------------------------------------------------------- */

private:
    Pointer<T> data_;

    void _copy_(const Array& other) noexcept;

};

} /* namespace core */

#include "array.inl"

#endif /* CORE_ARRAY_HPP */
