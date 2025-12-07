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
class Atomic {
public:
    Atomic() noexcept : value_(0) {}
    Atomic(T value) noexcept : value_(value) {}

    T load() const noexcept;
    void store(T value) noexcept;
    T exchange(T value) noexcept;
    bool compare_exchange(T expected, T desired) noexcept;
    T fetch_add(T delta) noexcept;
    T fetch_sub(T delta) noexcept;

    Atomic operator=(const T& value) noexcept;
    Atomic operator=(const Atomic& other) noexcept;

    Atomic operator++() noexcept;
    Atomic operator--() noexcept;

    Atomic operator+=(const T& value) noexcept;
    Atomic operator+=(const Atomic& other) noexcept;

    Atomic operator-=(const T& value) noexcept;
    Atomic operator-=(const Atomic& other) noexcept;

    Atomic operator&=(const T& value) noexcept;
    Atomic operator&=(const Atomic& other) noexcept;

    Atomic operator|=(const T& value) noexcept;
    Atomic operator|=(const Atomic& other) noexcept;

    Atomic operator^=(const T& value) noexcept;
    Atomic operator^=(const Atomic& other) noexcept;

private:
    volatile T value_;
};

}

#include "atomic.inl"

#endif /* CORE_ATOMIC_HPP */