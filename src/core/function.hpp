#ifndef CORE_FUNCTION_HPP
#define CORE_FUNCTION_HPP

#include "coroutine.hpp"
#include "ptr.hpp"

namespace core {

// Définition principale (pour une signature de fonction)
template<typename Signature>
class function_t;

/**
 * @class function_t
 * @brief A generic function wrapper class.
 *
 * This class provides a way to store and invoke callable objects with a specified return type and argument types.
 *
 * @tparam V The return type of the function.
 * @tparam T The types of the function arguments.
 */
template<typename V, typename... T>
class function_t<V(T...)> {
public:

    /**
     * @brief Constructs a function_t from a callable object.
     * @tparam F The type of the callable object.
     * @param f The callable object.
     */
    template<class F>
    function_t(F f) : func_ptr_(new func_impl<F>(f)) {}

    /**
     * @brief Default constructor.
     */
    function_t() noexcept : func_ptr_(nullptr) {}

    /**
     * @brief Destructor.
     */
    virtual ~function_t() noexcept = default;

    /* --------------------------------------------------------------------- */

    /**
     * @brief Checks if the function_t has a value.
     * @return True if the function_t has a value, false otherwise.
     */
    bool has_value() const noexcept { return func_ptr_.has_value(); }

    /**
     * @brief Gets the reference count.
     * @return The reference count.
     */
    u64 count() const noexcept { return func_ptr_.count(); }

    /**
     * @brief Checks if the function_t is empty.
     * @return True if the function_t is empty, false otherwise.
     */
    bool empty() const noexcept { return func_ptr_.null(); }

    /**
     * @brief Frees the stored function.
     */
    void free() const noexcept { func_ptr_.free(); }

    /* --------------------------------------------------------------------- */

    /**
     * @brief Boolean conversion operator.
     * @return True if the function_t is null.
     */
    explicit operator bool(void) const noexcept { return func_ptr_.null(); }

    /**
     * @brief Invokes the stored function with the given arguments.
     * @param arg The arguments to pass to the function.
     * @return The result of the function invocation.
     */
    V operator()(const T&... arg) const {
        if (func_ptr_ == nullptr) return V();
        return func_ptr_->invoke(arg...);
    }

    /**
     * @brief Invokes the stored function with the given arguments.
     * @param arg The arguments to pass to the function.
     * @return The result of the function invocation.
     */
    V emit(const T&... arg) const {
        if (func_ptr_ == nullptr) return V();
        return func_ptr_->invoke(arg...);
    }

private:

    /**
     * @class func_base
     * @brief Base class for function implementations.
     */
    class func_base {
    public:
        /**
         * @brief Destructor.
         */
        virtual ~func_base() {}

        /**
         * @brief Invokes the function with the given arguments.
         * @param arg The arguments to pass to the function.
         * @return The result of the function invocation.
         */
        virtual V invoke(const T&... arg) const = 0;
    };

    /* --------------------------------------------------------------------- */

    /**
     * @class func_impl
     * @brief Implementation class for storing a callable object.
     * @tparam F The type of the callable object.
     */
    template<class F>
    class func_impl : public func_base {
    public:
        /**
         * @brief Constructs a func_impl with a callable object.
         * @param f The callable object.
         */
        func_impl(const F& f) : func(f) {}

        /**
         * @brief Invokes the stored callable object with the given arguments.
         * @param arg The arguments to pass to the callable object.
         * @return The result of the callable object invocation.
         */
        virtual V invoke(const T&... arg) const { return func(arg...); }

    private:
        F func; /**< The stored callable object. */
    };

    /* --------------------------------------------------------------------- */

    ptr_t<func_base> func_ptr_; /**< ptr_t to the stored function. */
};

}

#endif /* CORE_FUNCTION_HPP */