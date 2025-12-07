#ifndef CORE_THREAD_HPP
#define CORE_THREAD_HPP

/* ========================================================================= */

#include "coroutine.hpp"
#include "function.hpp"

#if _KERNEL == CORE_KERNEL_WINDOWS
#include <windows.h>
#elif _KERNEL == CORE_KERNEL_POSIX
#include <pthread.h>
#endif

/* ========================================================================= */

namespace core {

/**
 * @class Thread
 * @brief A cross-platform thread class.
 */
class Thread {
public:
    /**
     * @brief Constructs a Thread with a given function.
     * @tparam F The type of the callable object.
     * @param func The callable object to be executed by the thread.
     */
    template<class F>
    Thread(F&& func);

    /**
     * @brief Destructor for Thread.
     */
    ~Thread();

    /**
     * @brief Joins the thread.
     */
    void join();

    /**
     * @brief Detaches the thread.
     */
    void detach();

private:
    Function<void()> function_;

#if _KERNEL == CORE_KERNEL_WINDOWS
    HANDLE thread_handle_;
#elif _KERNEL == CORE_KERNEL_POSIX
    pthread_t thread_handle_;
#endif

    /**
     * @brief Static function to be used as the thread entry point.
     * @param arg The Thread instance.
     * @return The thread exit code.
     */
#if _KERNEL == CORE_KERNEL_WINDOWS
    static DWORD WINAPI thread_func(LPVOID arg) {
        Thread* thread = static_cast<Thread*>(arg);
        thread->function_();
        return 0;
    }
#elif _KERNEL == CORE_KERNEL_POSIX
    static void* thread_func(void* arg) {
        Thread* thread = static_cast<Thread*>(arg);
        thread->function_();
        return nullptr;
    }
#endif
};

}

/* ========================================================================= */

#include "thread.inl"

/* ========================================================================= */

#endif /* CORE_THREAD_HPP */
