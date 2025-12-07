#include "semaphore.hpp"

namespace core {

Semaphore::Semaphore(u32 initial_count) : count_(initial_count) {
#if _KERNEL == CORE_KERNEL_WINDOWS
    semaphore_ = CreateSemaphore(nullptr, initial_count, LONG_MAX, nullptr);
#elif _KERNEL == CORE_KERNEL_POSIX
    sem_init(&semaphore_, 0, initial_count);
#endif
}

Semaphore::~Semaphore() {
#if _KERNEL == CORE_KERNEL_WINDOWS
    CloseHandle(semaphore_);
#elif _KERNEL == CORE_KERNEL_POSIX
    sem_destroy(&semaphore_);
#endif
}

void Semaphore::wait() {
#if _KERNEL == CORE_KERNEL_WINDOWS
    WaitForSingleObject(semaphore_, INFINITE);
#elif _KERNEL == CORE_KERNEL_POSIX
    sem_wait(&semaphore_);
#endif
    count_.fetch_sub(1);
}

void Semaphore::post() {
#if _KERNEL == CORE_KERNEL_WINDOWS
    ReleaseSemaphore(semaphore_, 1, nullptr);
#elif _KERNEL == CORE_KERNEL_POSIX
    sem_post(&semaphore_);
#endif
    count_.fetch_add(1);
}

u32 Semaphore::get_count() const {
    return count_.load();
}

}
