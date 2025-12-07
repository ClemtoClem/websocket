#ifndef CORE_CIRCULAR_BUFFER_HPP
#define CORE_CIRCULAR_BUFFER_HPP

#include "coroutine.hpp"
#include "ptr.hpp"
#include "optional.hpp"

namespace core {

/**
 * @brief A class to manage circular dynamic vectors.
 */
template<typename T>
class CircularVector {
public:
    CircularVector() noexcept;

    explicit CircularVector(u64 size);

    CircularVector(const CircularVector &other);

    ~CircularVector();

    /* --------------------------------------------------------------------- */

    /**
     * @brief Assignment operator.
     * @param other The CircularVector to copy from.
     * @return Reference to this CircularVector.
     */
    CircularVector& operator=(const CircularVector& other) noexcept;

    /**
     * @brief vector index operator.
     * @param i The index.
     * @return Reference to the element at the specified index.
     */
    T& operator[](u64 i) const noexcept;

    /* --------------------------------------------------------------------- */

    /**
     * @brief Gets the size of the vector.
     * @return The size of the vector.
     */
    u64 size() const noexcept;

    /**
     * @brief Gets the capacity of the vector.
     * @return The capacity of the vector.
     */
    u64 capacity() const noexcept;

    /**
     * @brief Checks if the vector is empty.
     * @return True if the vector is empty.
     */
    bool empty() const noexcept;

    /**
     * @brief Checks if the vector is full.
     * @return True if the vector is full.
     */
    bool full() const noexcept;

    /* --------------------------------------------------------------------- */

    /**
     * @brief Resizes the vector to a specified size.
     * @param n The new size of the vector.
     */
    void resize(u64 n) noexcept;

    /**
     * @brief Fills the vector with a specified value.
     * @param c The value to fill the vector with.
     */
    void fill(const T& c) noexcept;

    /**
     * @brief Rotates the vector by a specified number of positions.
     * @param positions The number of positions to rotate.
     */
    void rotate(int positions) noexcept;

    /* --------------------------------------------------------------------- */

    /**
     * @brief Inserts a value at the front of the string.
     * @param c The value to insert.
     */
    void push_front(const T& c) noexcept;

    /**
     * @brief Inserts a value at the back of the string.
     * @param c The value to insert.
     */
    void push_back(const T& c) noexcept;

    /**
     * @brief Removes a value from the front of the string.
     * @return The removed value in Optional.
     */
    Optional<T> pop_front() noexcept;

    /**
     * @brief Removes a value from the back of the string.
     * @return The removed value in Optional.
     */
    Optional<T> pop_back() noexcept;

    /**
     * @brief Inserts a value at a specified index.
     * @param index The index to insert at.
     * @param value The value to insert.
     */
    void insert(const u64 &index, const T &value) noexcept;

    /* --------------------------------------------------------------------- */

    /**
     * @brief Gets the begin address of the vector.
     * @return The begin address.
     */
    T* begin() const noexcept;

    /**
     * @brief Gets the end address of the vector.
     * @return The end address.
     */
    T* end() const noexcept;

    /**
     * @brief Gets the first address of the circular-vector.
     * @return The begin address.
     */
    T* first() const noexcept;

    /**
     * @brief Gets the end address of the circular-vector.
     * @return The end address.
     */
    T* last() const noexcept;

    /* --------------------------------------------------------------------- */

    /**
     * @brief Gets the C-style vector of the Vector.
     * @return The C-style vector.
     */
    const T* c_arr() const noexcept;

    /* --------------------------------------------------------------------- */

protected:
    struct HOLD {
        Pointer<T> data;
        u64 length = 0;
        u64 head = 0;   // Index of the first element
        u64 tail = 0;   // Index of the last element
    };
    Pointer<HOLD> hold_;

    void _copy_(const CircularVector& other) noexcept;
};

}

#include "circular_vector.inl"

#endif /* CORE_CIRCULAR_BUFFER_HPP */
