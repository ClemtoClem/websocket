#include "mutex.hpp"

/* ========================================================================= */

mutex_t::mutex_t(bool isRecursive) {
#if _KERNEL == CORE_KERNEL_POSIX
	pthread_mutexattr_t attr;
	pthread_mutexattr_init(&attr);
	pthread_mutexattr_settype(&attr, isRecursive ? PTHREAD_MUTEX_NORMAL : PTHREAD_MUTEX_RECURSIVE);
    pthread_mutex_init(&mutex_, &attr);
    pthread_mutexattr_destroy(&attr);
#elif _KERNEL == CORE_KERNEL_WINDOWS
    mutex_ = CreateMutex(0, FALSE, 0);
#endif
}

mutex_t::~mutex_t() {
#if _KERNEL == CORE_KERNEL_POSIX
    pthread_mutex_destroy(&mutex_);
#elif _KERNEL == CORE_KERNEL_WINDOWS
    CloseHandle(mutex_);
#endif
}

bool mutex_t::lock() {
#if _KERNEL == CORE_KERNEL_POSIX
    return (pthread_mutex_lock(&mutex_) == 0);
#elif _KERNEL == CORE_KERNEL_WINDOWS
    return ((WaitForSingleObject(mutex_, INFINITE)==WAIT_FAILED) ? false : true);
#endif
}

bool mutex_t::try_lock() {
#if _KERNEL == CORE_KERNEL_POSIX
    return (pthread_mutex_trylock(&mutex_) == 0);
#elif _KERNEL == CORE_KERNEL_WINDOWS
    return (WaitForSingleObject(mutex_, 0) == WAIT_OBJECT_0);
#endif
}

bool mutex_t::unlock() {
#if _KERNEL == CORE_KERNEL_POSIX
    return (pthread_mutex_unlock(&mutex_) == 0);
#elif _KERNEL == CORE_KERNEL_WINDOWS
    return (ReleaseMutex(mutex_)==0);
#endif
}