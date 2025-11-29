#ifndef CORE_ATOMIC_HPP
#define CORE_ATOMIC_HPP

#include "coroutine.hpp"

#if _KERNEL == CORE_KERNEL_WINDOWS
    #include <windows.h>
#elif _KERNEL == CORE_KERNEL_POSIX
    #include <unistd.h>
#endif

namespace core {

template<typename T>
class atomic_t {
public:
    atomic_t() noexcept : value_(0) {}
    atomic_t(T value) noexcept : value_(value) {}

    T load() const noexcept;
    void store(T value) noexcept;
    T exchange(T value) noexcept;
    bool compare_exchange(T expected, T desired) noexcept;
    T fetch_add(T delta) noexcept;
    T fetch_sub(T delta) noexcept;

    atomic_t operator=(const T& value) noexcept;
    atomic_t operator=(const atomic_t& other) noexcept;

    atomic_t operator++() noexcept;
    atomic_t operator--() noexcept;

    atomic_t operator+=(const T& value) noexcept;
    atomic_t operator+=(const atomic_t& other) noexcept;

    atomic_t operator-=(const T& value) noexcept;
    atomic_t operator-=(const atomic_t& other) noexcept;

    atomic_t operator&=(const T& value) noexcept;
    atomic_t operator&=(const atomic_t& other) noexcept;

    atomic_t operator|=(const T& value) noexcept;
    atomic_t operator|=(const atomic_t& other) noexcept;

    atomic_t operator^=(const T& value) noexcept;
    atomic_t operator^=(const atomic_t& other) noexcept;

private:
    volatile T value_;
};

}

#include "atomic.inl"

#endif /* CORE_ATOMIC_HPP */