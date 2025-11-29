#ifndef CORE_PTR_HPP
#define CORE_PTR_HPP

/* ========================================================================= */

#include "coroutine.hpp"

/* ========================================================================= */

namespace core {

/**
 * @brief Smart-pointer
 */
template<typename T>
class ptr_t {
public:
    static ptr_t<T> make(const u64& size);                      // allocation
    
    static ptr_t<T> make(const T* raw);                         // allocation + copie d’un élément
    
    static ptr_t<T> make(const T* raw, const u64& size);        // allocation + copie d’un tableau
    
    static ptr_t<T> make(const u64& size, const T& value);      // allocation + remplissage

    /**
     * @brief Default constructor.
     */
    ptr_t() noexcept;

    /**
     * @brief Constructs a ptr_t from an existing array with unknown size.
     * @param raw pointer to the array.
     */
    ptr_t(T* raw) noexcept;

    /**
     * @brief Constructs a ptr_t from an existing array.
     * @param raw pointer to the array.
     * @param size The size of the array.
     */
    ptr_t(T* raw, u64 size) noexcept;

    /**
     * @brief Constructs a ptr_t from an existing array.
     * @param raw pointer to the array.
     * @param size The size of the array.
     * @param offset The offset on the array.
     */
    ptr_t(T* raw, u64 size, u64 offset) noexcept;

    /**
     * @brief Destructor.
     */
    virtual ~ptr_t() noexcept;

    /* --------------------------------------------------------------------- */

    /**
     * @brief Copy constructor.
     * @param other The ptr_t to copy from.
     */
    ptr_t(const ptr_t<T> &other) noexcept;
    
    /**
     * @brief Move constructor.
     * @param other The ptr_t to move from.
     */
    ptr_t(ptr_t<T> &&other) noexcept;

    /* --------------------------------------------------------------------- */

    /**
     * @brief Assignment operator.
     * @param other The ptr_t to copy from.
     * @return Reference to this ptr_t.
     */
    ptr_t& operator=(const ptr_t<T> &other) noexcept;

    /**
     * @brief Move assignment operator.
     * @param other The ptr_t to move from.
     * @return Reference to this ptr_t.
     */
    ptr_t& operator=(ptr_t<T> &&other) noexcept;

    /**
     * @brief Boolean conversion operator.
     * @return True if the ptr_t has a value.
     */
    explicit operator bool(void) const;

    /**
     * @brief Raw pointer conversion operator.
     * @return The raw pointer to the data.
     */
    explicit operator T*(void) const;

    /**
     * @brief Arrow operator.
     * @return The raw pointer to the data.
     */
    T* operator->() const noexcept;

    /**
     * @brief Dereference operator.
     * @return Reference to the first element.
     */
    T& operator*() const noexcept;

    /**
     * @brief Address-of operator.
     * @return The raw pointer to the data.
     */
    T* operator&() const noexcept;
    
    /**
     * @brief Array index operator.
     * @param index The index.
     * @return Reference to the element at the specified index.
     */
    T& operator[](u64 index) const noexcept;
    
    /**
     * @brief Gets address to index operator.
     * @param index The index.
     * @return Address to the element at the specified index.
     */
    T* operator()(u64 index) const noexcept;

    bool operator==(const ptr_t<T>& other) const;

    bool operator==(T *raw) const;

    bool operator!=(const ptr_t<T>& other) const;

    bool operator!=(T *raw) const;

    /* --------------------------------------------------------------------- */

    /**
     * @brief Checks if the ptr_t has a value.
     * @return True if the ptr_t has a value.
     */
    bool has_value() const noexcept;

    /**
     * @brief Gets the size of the array.
     * @return The size of the array.
     */
    u64 size() const noexcept;

    /**
     * @brief Gets the reference count.
     * @return The reference count.
     */
    u64 count() const noexcept;

    /**
     * @brief Checks if the array is empty.
     * @return True if the array is empty.
     */
    bool empty() const noexcept;

    /**
     * @brief Checks if the pointer is null.
     * @return True if the pointer is null.
     */
    bool null() const noexcept;

    /* --------------------------------------------------------------------- */

    /**
     * @brief Gets the offset.
     * @return The offset of the array.
     */
    u64 offset() const noexcept;

    /**
     * @brief Sets a new offset for the pointer.
     * @param offset The new offset.
     * @return true if the offset was set, false otherwise (out of bounds).
     */
    bool set_offset(u64 offset) noexcept;

    /**
     * @brief Increments the offset by a specified delta.
     * @param delta The value to add to the offset.
     * @return true if the offset was incremented, false otherwise (out of bounds).
     */
    bool operator+=(const u64& delta) noexcept;

    /**
     * @brief Decrements the offset by a specified delta.
     * @param delta The value to subtract from the offset.
     * @return true if the offset was decremented, false otherwise (out of bounds).
     */
    bool operator-=(const u64& delta) noexcept;

    /* --------------------------------------------------------------------- */

    /**
     * @brief Gets the end iterator of the array.
     * @return The end iterator.
     */
    T* end() const noexcept;

    /**
     * @brief Gets the begin iterator of the array.
     * @return The begin iterator.
     */
    T* begin() const noexcept;

    /**
     * @brief Frees the ptr_t, decrementing the reference count.
     */
    void free() const noexcept;

    /**
     * @brief Resets the ptr_t, releasing any allocated memory.
     */
    void reset() noexcept;

    /* --------------------------------------------------------------------- */
    
    /**
     * @brief Resizes the array to a specified size.
     * @param n The new size of the array.
     * @param offset Offset to copy array
     */
    void resize(u64 n, u64 offset=0) noexcept;

    /* --------------------------------------------------------------------- */
    
    /**
     * @brief Gets the raw pointer to the data.
     * @return The raw pointer to the data.
     */
    T* get() const noexcept;

    /* --------------------------------------------------------------------- */
    
    /**
     * @brief Fills the array with a specified value.
     * @param c The value to fill the array with.
     */
    void fill(const T& c) const noexcept;
    
    /**
     * @brief Creates a copy of the ptr_t.
     * @return A new ptr_t that is a copy of this ptr_t.
     */
    ptr_t copy() const noexcept;

    /* --------------------------------------------------------------------- */

private:

    /**
     * @brief Copies the contents of another ptr_t.
     * @param other The ptr_t to copy from.
     */
    void _copy_(const ptr_t<T>& other) noexcept;

    /**
     * @brief Moves the contents of another ptr_t.
     * @param other The ptr_t to move from.
     */
    void _move_(ptr_t<T>&& other) noexcept;
    
    /* --------------------------------------------------------------------- */

    T*   value_     = nullptr;
    u64* size_      = nullptr;
    u64* offset_    = nullptr;
    u64* ref_count_ = nullptr;
};

}

/* ========================================================================= */

#include "ptr.inl"

/* ========================================================================= */

#endif /* CORE_PTR_HPP */