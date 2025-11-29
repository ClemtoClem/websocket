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
class circular_vector_t {
public:
    circular_vector_t() noexcept;

    explicit circular_vector_t(u64 size);

    circular_vector_t(const circular_vector_t &other);

    ~circular_vector_t();

    /* --------------------------------------------------------------------- */

    /**
     * @brief Assignment operator.
     * @param other The circular_vector_t to copy from.
     * @return Reference to this circular_vector_t.
     */
    circular_vector_t& operator=(const circular_vector_t& other) noexcept;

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
     * @return The removed value in optional_t.
     */
    optional_t<T> pop_front() noexcept;

    /**
     * @brief Removes a value from the back of the string.
     * @return The removed value in optional_t.
     */
    optional_t<T> pop_back() noexcept;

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
     * @brief Gets the C-style vector of the vector_t.
     * @return The C-style vector.
     */
    const T* c_arr() const noexcept;

    /* --------------------------------------------------------------------- */

protected:
    struct OBJECT {
        ptr_t<T> data_;
        u64 length_ = 0;
        u64 head_ = 0;   // Index of the first element
        u64 tail_ = 0;   // Index of the last element
    };
    ptr_t<OBJECT> obj;

    void _copy_(const circular_vector_t& other) noexcept;
};

}

#include "circular_vector.inl"

#endif /* CORE_CIRCULAR_BUFFER_HPP */
