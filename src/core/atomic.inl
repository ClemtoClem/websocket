#include "coroutine.hpp"
#include "types.hpp"

namespace core {

template<typename T>
T atomic_t<T>::load() const noexcept {
    static_assert(type::is_integral<T>(), "atomic_t<T> only supports integer types");
#if _KERNEL == CORE_KERNEL_WINDOWS
    if constexpr (sizeof(T) == 4)
        return InterlockedCompareExchange(reinterpret_cast<volatile LONG*>(&value_), 0, 0);
    else if constexpr (sizeof(T) == 8)
        return InterlockedCompareExchange64(reinterpret_cast<volatile LONGLONG*>(&value_), 0, 0);
#elif _KERNEL == CORE_KERNEL_POSIX
    return __atomic_load_n(&value_, __ATOMIC_SEQ_CST);
#endif
}

template<typename T>
void atomic_t<T>::store(T value) noexcept {
    static_assert(type::is_integral<T>(), "atomic_t<T> only supports integer types");
#if _KERNEL == CORE_KERNEL_WINDOWS
    if constexpr (sizeof(T) == 4)
        InterlockedExchange(reinterpret_cast<volatile LONG*>(&value_), value);
    else if constexpr (sizeof(T) == 8)
        InterlockedExchange64(reinterpret_cast<volatile LONGLONG*>(&value_), value);
#elif _KERNEL == CORE_KERNEL_POSIX
    __atomic_store_n(&value_, value, __ATOMIC_SEQ_CST);
#endif
}

template<typename T>
T atomic_t<T>::exchange(T value) noexcept {
    static_assert(type::is_integral<T>(), "atomic_t<T> only supports integer types");
#if _KERNEL == CORE_KERNEL_WINDOWS
    if constexpr (sizeof(T) == 4)
        return InterlockedExchange(reinterpret_cast<volatile LONG*>(&value_), value);
    else if constexpr (sizeof(T) == 8)
        return InterlockedExchange64(reinterpret_cast<volatile LONGLONG*>(&value_), value);
#elif _KERNEL == CORE_KERNEL_POSIX
    return __atomic_exchange_n(&value_, value, __ATOMIC_SEQ_CST);
#endif
}

template<typename T>
bool atomic_t<T>::compare_exchange(T expected, T desired) noexcept {
    static_assert(type::is_integral<T>(), "atomic_t<T> only supports integer types");
#if _KERNEL == CORE_KERNEL_WINDOWS
    if constexpr (sizeof(T) == 4)
        return InterlockedCompareExchange(reinterpret_cast<volatile LONG*>(&value_), desired, expected) == expected;
    else if constexpr (sizeof(T) == 8)
        return InterlockedCompareExchange64(reinterpret_cast<volatile LONGLONG*>(&value_), desired, expected) == expected;
#elif _KERNEL == CORE_KERNEL_POSIX
    return __atomic_compare_exchange_n(&value_, &expected, desired, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
#endif
}

template<typename T>
T atomic_t<T>::fetch_add(T delta) noexcept {
    static_assert(type::is_integral<T>(), "atomic_t<T> only supports integer types");
#if _KERNEL == CORE_KERNEL_WINDOWS
    if constexpr (sizeof(T) == 4)
        return InterlockedExchangeAdd(reinterpret_cast<volatile LONG*>(&value_), delta);
    else if constexpr (sizeof(T) == 8)
        return InterlockedExchangeAdd64(reinterpret_cast<volatile LONGLONG*>(&value_), delta);
#elif _KERNEL == CORE_KERNEL_POSIX
    return __atomic_fetch_add(&value_, delta, __ATOMIC_SEQ_CST);
#endif
}

template<typename T>
T atomic_t<T>::fetch_sub(T delta) noexcept {
    return fetch_add(-delta);
}

// --------- OPERATORS -----------

template<typename T>
atomic_t<T> atomic_t<T>::operator=(const T& value) noexcept {
    store(value);
    return *this;
}

template<typename T>
atomic_t<T> atomic_t<T>::operator=(const atomic_t& other) noexcept {
    store(other.load());
    return *this;
}

template<typename T>
atomic_t<T> atomic_t<T>::operator++() noexcept {
    fetch_add(1);
    return *this;
}

template<typename T>
atomic_t<T> atomic_t<T>::operator--() noexcept {
    fetch_sub(1);
    return *this;
}

template<typename T>
atomic_t<T> atomic_t<T>::operator+=(const T& value) noexcept {
    fetch_add(value);
    return *this;
}

template<typename T>
atomic_t<T> atomic_t<T>::operator+=(const atomic_t& other) noexcept {
    fetch_add(other.load());
    return *this;
}

template<typename T>
atomic_t<T> atomic_t<T>::operator-=(const T& value) noexcept {
    fetch_sub(value);
    return *this;
}

template<typename T>
atomic_t<T> atomic_t<T>::operator-=(const atomic_t& other) noexcept {
    fetch_sub(other.load());
    return *this;
}

template<typename T>
atomic_t<T> atomic_t<T>::operator&=(const T& value) noexcept {
    T old = load();
    T result;
    do {
        result = old & value;
    } while (!compare_exchange(old, result));
    return *this;
}

template<typename T>
atomic_t<T> atomic_t<T>::operator&=(const atomic_t& other) noexcept {
    return *this &= other.load();
}

template<typename T>
atomic_t<T> atomic_t<T>::operator|=(const T& value) noexcept {
    T old = load();
    T result;
    do {
        result = old | value;
    } while (!compare_exchange(old, result));
    return *this;
}

template<typename T>
atomic_t<T> atomic_t<T>::operator|=(const atomic_t& other) noexcept {
    return *this |= other.load();
}

template<typename T>
atomic_t<T> atomic_t<T>::operator^=(const T& value) noexcept {
    T old = load();
    T result;
    do {
        result = old ^ value;
    } while (!compare_exchange(old, result));
    return *this;
}

template<typename T>
atomic_t<T> atomic_t<T>::operator^=(const atomic_t& other) noexcept {
    return *this ^= other.load();
}

}