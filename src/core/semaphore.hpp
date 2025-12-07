#ifndef CORE_SEMAPHORE_HPP
#define CORE_SEMAPHORE_HPP

#include "coroutine.hpp"
#include "atomic.hpp"

#if _KERNEL == CORE_KERNEL_WINDOWS
#include <windows.h>
#elif _KERNEL == CORE_KERNEL_POSIX
#include <semaphore.h>
#endif

namespace core {

/**
 * @brief A cross-platform semaphore class.
 */
class Semaphore {
public:
    /**
     * @brief Constructor for Semaphore.
     * @param initial_count The initial count.
     */
    Semaphore(u32 initial_count);

    /**
     * @brief Destructor for Semaphore.
     */
    ~Semaphore();

    /**
     * @brief Waits on the semaphore.
     */
    void wait();

    /**
     * @brief Posts to the semaphore.
     */
    void post();

    /**
     * @brief Gets the current count of the semaphore.
     * @return The current count.
     */
    u32 get_count() const;

private:
#if _KERNEL == CORE_KERNEL_WINDOWS
    HANDLE semaphore_;
#elif _KERNEL == CORE_KERNEL_POSIX
    sem_t semaphore_;
#endif
    Atomic<u32> count_;
};

}

#endif /* CORE_SEMAPHORE_HPP */
