#ifndef EVENT_LOOP_HPP
#define EVENT_LOOP_HPP

#include "function.hpp"
#include "map.hpp" // Pour stocker les handles

namespace core {

    // Représente un handle surveillable (socket, pipe, etc.)
    class IOHandle {
    public:
        virtual ~IOHandle() = default;
        virtual int get_fd() const = 0; // Retourne le descripteur natif
    };

    class EventLoop {
    private:
        // Map pour lier un descripteur à des callbacks
        // ex: Map<int_fd, Function<void()>> on_readable_callbacks;

        // Le handle de polling natif (epoll_fd, kqueue_fd, etc.)

    public:
        EventLoop();
        ~EventLoop();

        // Enregistre un handle pour un événement
        void register_handle(
            IOHandle* handle, 
            Function<void()> on_readable,
            Function<void()> on_writable
        );

        // Désenregistre un handle
        void unregister_handle(IOHandle* handle);

        // Fait tourner la boucle (bloquant)
        void run();

        // Fait tourner la boucle une fois (non-bloquant)
        void poll();
    };
}

#endif /* EVENT_LOOP_HPP */