#ifndef CORE_VECTOR_HPP
#define CORE_VECTOR_HPP

/* ========================================================================= */

#include "coroutine.hpp"
#include "ptr.hpp"
#include "optional.hpp"

/* ========================================================================= */

namespace core {

/**
 * @brief A class to manage dynamic vectors.
 */
template<typename T>
class vector_t {
public:
    /**
     * @brief Default constructor.
     */
    vector_t() noexcept;

    /**
     * @brief Constructor from a single element.
     * @param element The element.
     */
    vector_t(const T& element) noexcept;

    /**
     * @brief Constructor from a pointer.
     * @param ptr The pointer.
     */
    vector_t(const ptr_t<T>& ptr) noexcept;

    explicit vector_t(u64 size);

    /**
     * @brief Constructor from a C-style array.
     * @param array The C-style array.
     * @param size The size of the array.
     */
    vector_t(const T* array, u64 size) noexcept;

    /**
     * @brief Copy constructor.
     * @param other The vector_t to copy from.
     */
    vector_t(const vector_t &other) noexcept;

     /**
     * @brief Constructs a vector_t with a specified size filled with a value.
     * @param n The size of the vector.
     * @param value The value to fill the vector with.
     */
    vector_t(const u64& n, const T& value) noexcept;

    /**
     * @brief Destructor.
     */
    ~vector_t() = default;

    /* --------------------------------------------------------------------- */

    /**
     * @brief Assignment operator.
     * @param other The vector_t to copy from.
     * @return Reference to this vector_t.
     */
    vector_t& operator=(const vector_t& other) noexcept;

    /**
     * @brief Array index operator.
     * @param n The index.
     * @return The element at the specified index.
     */
    T operator[](u64 n) const noexcept;

    /**
     * @brief Array index operator.
     * @param n The index.
     * @return Reference to the element at the specified index.
     */
    T& operator[](u64 n) noexcept;

    /* --------------------------------------------------------------------- */

    /**
     * @brief Gets the allocated size of the vector.
     * @return The size of the vector.
     */
    u64 size() const noexcept;

    /**
     * @brief Gets the length of the vector.
     * @return The length of the vector.
     */
    u64 length() const noexcept;

    /**
     * @brief Checks if the vector is empty.
     * @return True if the vector is empty.
     */
    bool empty() const noexcept;

    /* --------------------------------------------------------------------- */

    /**
     * @brief Resizes the vector to a specified size.
     * @param n The new size of the vector.
     */
    void resize(u64 n) noexcept;

    /**
     * @brief Fills the vector with a specified element.
     * @param element The element to fill with.
     */
    void fill(const T& element) const noexcept;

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
     * @brief Equality operator.
     * @param oth The vector_t to compare with.
     * @return True if this vector_t is equal to the other.
     */
    bool operator==(const vector_t& oth) const noexcept;

    /**
     * @brief Inequality operator.
     * @param oth The vector_t to compare with.
     * @return True if this vector_t is not equal to the other.
     */
    bool operator!=(const vector_t& oth) const noexcept;

    /**
     * @brief Inserts a value at a specified index.
     * @param index The index to insert at.
     * @param value The value to insert.
     */
    void insert(u64 index, const T &value) noexcept;

    /**
     * @brief Clears the vector.
     */
    void clear() noexcept;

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
     * @brief Gets the end address of the vector.
     * @return The end address.
     */
    T* last() const noexcept;

    /* --------------------------------------------------------------------- */

    /**
     * @brief Gets the C-style vector of the vector_t.
     * @return The C-style array.
     */
    const T* get() const noexcept;

    /**
     * @brief Gets the pointer to the array.
     * @return The pointer.
     */
    ptr_t<T>& ptr() const noexcept;

    /* --------------------------------------------------------------------- */

protected:
    struct OBJECT {
        ptr_t<T> data_;
        u64 length_ = 0;
    };
    ptr_t<OBJECT> obj;

    void _copy_(const vector_t& other) noexcept;
};

}

/* ========================================================================= */

#include "vector.inl"

/* ========================================================================= */

#endif /* CORE_VECTOR_HPP */