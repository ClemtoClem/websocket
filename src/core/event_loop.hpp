#ifndef EVENT_LOOP_HPP
#define EVENT_LOOP_HPP

#include "function.hpp"
#include "map.hpp" // Pour stocker les handles

namespace core {

    // Représente un handle surveillable (socket, pipe, etc.)
    class io_handle_t {
    public:
        virtual ~io_handle_t() = default;
        virtual int get_fd() const = 0; // Retourne le descripteur natif
    };

    class event_loop_t {
    private:
        // Map pour lier un descripteur à des callbacks
        // ex: map<int_fd, function_t<void()>> on_readable_callbacks;

        // Le handle de polling natif (epoll_fd, kqueue_fd, etc.)

    public:
        event_loop_t();
        ~event_loop_t();

        // Enregistre un handle pour un événement
        void register_handle(
            io_handle_t* handle, 
            function_t<void()> on_readable,
            function_t<void()> on_writable
        );

        // Désenregistre un handle
        void unregister_handle(io_handle_t* handle);

        // Fait tourner la boucle (bloquant)
        void run();

        // Fait tourner la boucle une fois (non-bloquant)
        void poll();
    };
}

#endif /* EVENT_LOOP_HPP */