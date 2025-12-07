#include "thread.hpp"

/* ========================================================================= */

namespace core {

template<class F>
inline Thread::Thread(F&& func) : function_(type::forward<F>(func)) {
#if _KERNEL == CORE_KERNEL_WINDOWS
    thread_handle_ = CreateThread(nullptr, 0, thread_func, this, 0, nullptr);
#elif _KERNEL == CORE_KERNEL_POSIX
    pthread_create(&thread_handle_, nullptr, thread_func, this);
#endif
}

inline Thread::~Thread() {
    join();
}

inline void Thread::join() {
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

inline void Thread::detach() {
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

}