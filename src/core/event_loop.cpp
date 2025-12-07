#include "event_loop.hpp"
#include "coroutine.hpp" // Pour _POLL
#include "stdio.hpp"     // Pour le débogage

#if _POLL == CORE_POLL_EPOLL
    #include <sys/epoll.h>
    #include <unistd.h>
#elif _POLL == CORE_POLL_KPOLL
    #include <sys/event.h>
#elif _POLL == CORE_POLL_WPOLL
    #include <winsock2.h>
#endif

namespace core {

// Structure pour lier un handle à ses callbacks
struct monitored_handle_t {
    IOHandle* handle;
    Function<void()> on_readable;
    Function<void()> on_writable;
};

// Map pour lier un file descriptor (int) à sa structure
static Map<int, monitored_handle_t> handle_map;
static int poll_fd = -1; // Le descripteur epoll/kqueue

EventLoop::EventLoop() {
#if _POLL == CORE_POLL_EPOLL
    poll_fd = epoll_create1(0);
    if (poll_fd == -1) {
        stdio::cerr() << "Impossible de créer l'instance epoll\n";
    }
#endif
    // ... implémentation pour kqueue, IOCP, etc.
}

EventLoop::~EventLoop() {
#if _POLL == CORE_POLL_EPOLL
    if (poll_fd != -1) ::close(poll_fd);
#endif
}

void EventLoop::register_handle(
    IOHandle* handle, 
    Function<void()> on_readable,
    Function<void()> on_writable
) {
    int fd = handle->get_fd();
    monitored_handle_t info = {handle, on_readable, on_writable};
    handle_map.insert(fd, info);

#if _POLL == CORE_POLL_EPOLL
    struct epoll_event ev;
    ev.events = EPOLLIN | EPOLLOUT | EPOLLET; // Lecture, Ecriture, Edge-Triggered
    ev.data.fd = fd;
    if (epoll_ctl(poll_fd, EPOLL_CTL_ADD, fd, &ev) == -1) {
        stdio::perr("Echec de epoll_ctl: ADD");
    }
#endif
    // ... implémentation pour kqueue, IOCP, etc.
}

void EventLoop::unregister_handle(IOHandle* handle) {
    int fd = handle->get_fd();
#if _POLL == CORE_POLL_EPOLL
    if (epoll_ctl(poll_fd, EPOLL_CTL_DEL, fd, nullptr) == -1) {
        stdio::perr("Echec de epoll_ctl: DEL");
    }
#endif
    handle_map.remove(fd);
}

void EventLoop::run() {
    // La boucle principale
#if _POLL == CORE_POLL_EPOLL
    const int MAX_EVENTS = 128;
    struct epoll_event events[MAX_EVENTS];

    while (true) { // Boucle infinie (simplifié)
        int n_events = epoll_wait(poll_fd, events, MAX_EVENTS, -1); // Bloque
        
        for (int i = 0; i < n_events; ++i) {
            int fd = events[i].data.fd;
            auto opt_handle_info = handle_map.at(fd);

            if (!opt_handle_info.has_value()) continue;
            monitored_handle_t& info = opt_handle_info.value();

            if (events[i].events & EPOLLIN) {
                if (info.on_readable.has_value()) {
                    info.on_readable.emit();
                }
            }
            if (events[i].events & EPOLLOUT) {
                if (info.on_writable.has_value()) {
                    info.on_writable.emit();
                }
            }
            // ... gérer EPOLLERR, EPOLLHUP etc.
        }
    }
#endif
}

// poll() serait similaire à run(), mais avec un timeout de 0
// à epoll_wait() pour être non-bloquant.
void EventLoop::poll() {// La boucle principale
#if _POLL == CORE_POLL_EPOLL
    const int MAX_EVENTS = 128;
    struct epoll_event events[MAX_EVENTS];

    while (true) { // Boucle infinie (simplifié)
        int n_events = epoll_wait(poll_fd, events, MAX_EVENTS, 0); // Bloque
        
        for (int i = 0; i < n_events; ++i) {
            int fd = events[i].data.fd;
            auto opt_handle_info = handle_map.at(fd);

            if (!opt_handle_info.has_value()) continue;
            monitored_handle_t& info = opt_handle_info.value();

            if (events[i].events & EPOLLIN) {
                if (info.on_readable.has_value()) {
                    info.on_readable.emit();
                }
            }
            if (events[i].events & EPOLLOUT) {
                if (info.on_writable.has_value()) {
                    info.on_writable.emit();
                }
            }
            // ... gérer EPOLLERR, EPOLLHUP etc.
        }
    }
#endif
}

} // namespace core