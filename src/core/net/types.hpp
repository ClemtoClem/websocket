#ifndef CORE_NET_TYPES_HPP
#define CORE_NET_TYPES_HPP

/* ========================================================================= */

#include "../coroutine.hpp"

/* ========================================================================= */

namespace core::net {

// Définition du code d'erreur (nécessaire pour corriger la compilation précédente)
using int_error_code = s32; 

/**
 * @brief États possibles d'un socket.
 */
enum class SocketState {
    Closed,
    Listening,
    Connected,
    Reading,
    Writing
};

} // namespace core::net

/* ========================================================================= */

#endif /* CORE_NET_TYPES_HPP */