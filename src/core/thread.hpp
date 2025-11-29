#ifndef CORE_THREAD_HPP
#define CORE_THREAD_HPP

#include "coroutine.hpp"
#include "function.hpp"

#if _KERNEL == CORE_KERNEL_WINDOWS
#include <windows.h>
#elif _KERNEL == CORE_KERNEL_POSIX
#include <pthread.h>
#endif

namespace core {

/**
 * @class thread_t
 * @brief A cross-platform thread class.
 */
class thread_t {
public:
    /**
     * @brief Constructs a thread_t with a given function.
     * @tparam F The type of the callable object.
     * @param func The callable object to be executed by the thread.
     */
    template<class F>
    thread_t(F&& func) : function_(type::forward<F>(func)) {
#if _KERNEL == CORE_KERNEL_WINDOWS
        thread_handle_ = CreateThread(nullptr, 0, thread_func, this, 0, nullptr);
#elif _KERNEL == CORE_KERNEL_POSIX
        pthread_create(&thread_handle_, nullptr, thread_func, this);
#endif
    }

    /**
     * @brief Destructor for thread_t.
     */
    ~thread_t() {
        join();
    }

    /**
     * @brief Joins the thread.
     */
    void join() {
#if _KERNEL == CORE_KERNEL_WINDOWS
        if (thread_handle_) {
            WaitForSingleObject(thread_handle_, INFINITE);
            CloseHandle(thread_handle_);
            thread_handle_ = nullptr;
        }
#elif _KERNEL == CORE_KERNEL_POSIX
        if (thread_handle_) {
            pthread_join(thread_handle_, nullptr);
            thread_handle_ = 0;
        }
#endif
    }

    /**
     * @brief Detaches the thread.
     */
    void detach() {
#if _KERNEL == CORE_KERNEL_WINDOWS
        if (thread_handle_) {
            CloseHandle(thread_handle_);
            thread_handle_ = nullptr;
        }
#elif _KERNEL == CORE_KERNEL_POSIX
        if (thread_handle_) {
            pthread_detach(thread_handle_);
            thread_handle_ = 0;
        }
#endif
    }

private:
    function_t<void()> function_;

#if _KERNEL == CORE_KERNEL_WINDOWS
    HANDLE thread_handle_;
#elif _KERNEL == CORE_KERNEL_POSIX
    pthread_t thread_handle_;
#endif

    /**
     * @brief Static function to be used as the thread entry point.
     * @param arg The thread_t instance.
     * @return The thread exit code.
     */
#if _KERNEL == CORE_KERNEL_WINDOWS
    static DWORD WINAPI thread_func(LPVOID arg) {
        thread_t* thread = static_cast<thread_t*>(arg);
        thread->function_();
        return 0;
    }
#elif _KERNEL == CORE_KERNEL_POSIX
    static void* thread_func(void* arg) {
        thread_t* thread = static_cast<thread_t*>(arg);
        thread->function_();
        return nullptr;
    }
#endif
};

}

#endif /* CORE_THREAD_HPP */
