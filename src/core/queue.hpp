#ifndef CORE_QUEUE_HPP
#define CORE_QUEUE_HPP

/* ========================================================================= */

#include "coroutine.hpp"
#include "ptr.hpp"
#include "optional.hpp"

/* ========================================================================= */

namespace core {

/**
 * @class queue_t
 * @brief A generic queue implementation.
 *
 * This class provides a generic queue implementation with various functionalities
 * such as insertion, deletion, sorting, and more.
 *
 * @tparam V The type of elements stored in the queue.
 */
template <class V>
class queue_t {
protected:
    /**
     * @class OBJECT
     * @brief Node structure for the queue.
     *
     * Each node contains data and pointers to the next and previous nodes.
     */
    class OBJECT {
    public:
        OBJECT *next = nullptr; /**< Pointer to the next node. */
        OBJECT *prev = nullptr; /**< Pointer to the previous node. */
        V data;               /**< Data stored in the node. */

        /**
         * @brief Constructor for OBJECT.
         * @param value The data value to be stored in the node.
         */
        OBJECT(V value) : data(value) {}
    };

    /**
     * @struct HOLD
     * @brief Structure to hold queue state.
     *
     * Contains pointers to the first, active, and last nodes, and the length of the queue.
     */
    struct HOLD {
        OBJECT *first = nullptr;  /**< Pointer to the first node. */
        OBJECT *active = nullptr; /**< Pointer to the active node. */
        OBJECT *last = nullptr;   /**< Pointer to the last node. */
        u64 size = 0;        /**< Length of the queue. */
    };

    ptr_t<HOLD> obj; /**< Pointer to the queue state structure. */

public:
    queue_t();

    /* --------------------------------------------------------------------- */

    /**
     * @brief Adds an element to the front of the queue.
     * @param value The value to add.
     */
    void push_front(const V& value);

    /**
     * @brief Adds an element to the back of the queue.
     * @param value The value to add.
     */
    void push_back(const V& value);

    /**
     * @brief Removes an element from the front of the queue.
     */
    void pop_front();

    /**
     * @brief Removes an element from the back of the queue.
     */
    void pop_back();

    /* --------------------------------------------------------------------- */

    /**
     * @brief Removes an element at a specified position in the queue.
     * @param index The position of the element to remove.
     * @return True if the element was successfully removed.
     */
    bool remove(u64 index);

    /**
     * @brief Removes a number of nodes starting from a specified position in the queue.
     * @param begin The starting position.
     * @param len The number of nodes to remove.
     * @return True if the nodes were successfully removed.
     */
    bool remove(u64 begin, u64 len);

    /* --------------------------------------------------------------------- */

    /**
     * @brief Retrieves the value at the front of the queue.
     * @param success Indicates whether the operation was successful.
     * @return The value at the front.
     */
    V& front(bool& success);

    /**
     * @brief Retrieves the value at the back of the queue.
     * @param success Indicates whether the operation was successful.
     * @return The value at the back.
     */
    V& back(bool& success);

    /* --------------------------------------------------------------------- */

    /**
     * @brief Inserts a value at a specified position in the queue.
     * @param index The position at which to insert the value.
     * @param value The value to insert.
     * @return True if the value was successfully inserted.
     */
    bool insert(u64 index, const V& value);

    /**
     * @brief Swaps two values in the queue.
     * @param index1 The index of the first value.
     * @param index2 The index of the second value.
     * @return True if the values were successfully swapped.
     */
    bool swap(u64 index1, u64 index2);

    /* --------------------------------------------------------------------- */

    /**
     * @brief Gets the size of the queue.
     * @return The size of the queue.
     */
    u64 size() const;

    /**
     * @brief Checks if the queue is empty.
     * @return True if the queue is empty.
     */
    bool empty() const;

    /* --------------------------------------------------------------------- */

    /**
     * @brief Extracts a sub-queue from the queue.
     * @param begin The starting index.
     * @param len The length of the sub-queue.
     * @return A new queue containing the sub-queue.
     */
    queue_t<V> sub(u64 begin, u64 len);

    /* --------------------------------------------------------------------- */

    /**
     * @brief Accesses the value at a specified index.
     * @param index The index of the value to access.
     * @return A optional_t to the value at the specified index.
     */
    optional_t<V> at(u64 index);

    /**
     * @brief Accesses the value at a specified index.
     * @param index The index of the value to access.
     * @return A optional_t to the value at the specified index.
     */
    optional_t<V> operator[](u64 index);

    /**
     * @brief Retrieves the node at a specified index.
     * @param index The index of the node to retrieve.
     * @return Pointer to the node at the specified index.
     */
    OBJECT* get(u64 index);

    /* --------------------------------------------------------------------- */

    /**
     * @brief Starts iteration from the top of the queue.
     * @return Pointer to the first node.
     */
    OBJECT* iter_from_top();

    /**
     * @brief Starts iteration from the back of the queue.
     * @return Pointer to the last node.
     */
    OBJECT* iter_from_back();

    /**
     * @brief Moves to the next node in the queue.
     * @return Pointer to the next node.
     */
    OBJECT* next() const noexcept;

    /**
     * @brief Moves to the previous node in the queue.
     * @return Pointer to the previous node.
     */
    OBJECT* prev() const noexcept;

    /**
     * @brief Retrieves the active node.
     * @return Pointer to the active node.
     */
    OBJECT* get();
};

}

/* ========================================================================= */

#include "queue.inl"

#endif /* CORE_QUEUE_HPP */