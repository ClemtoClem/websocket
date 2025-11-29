#ifndef CORE_MUTEX_HPP
#define CORE_MUTEX_HPP

/* ========================================================================= */

#include "coroutine.hpp"

/* ========================================================================= */

#if _KERNEL == CORE_KERNEL_POSIX
    #include <pthread.h>
#elif _KERNEL == CORE_KERNEL_WINDOWS
    #include <windows.h>
    #include <process.h>
#endif

/* ========================================================================= */

class mutex_t {
    /**
     * @brief Constructor
     */
    mutex_t(bool isRecursive = false);

    /**
     * @brief Destructor
     */
    ~mutex_t();

    /**
     * @brief Lock
     */
    bool lock();

    /**
     * @brief Acquires the lock without blocking
     */
    bool try_lock();

    /**
     * @brief Unlock
     */
    bool unlock();

private:
//Data types
#if _KERNEL == CORE_KERNEL_POSIX
    pthread_mutex_t mutex_;
#elif _KERNEL == CORE_KERNEL_WINDOWS
    HANDLE mutex_;
#endif

};

#endif /* CORE_MUTEX_HPP */