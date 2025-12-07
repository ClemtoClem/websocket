#ifndef CORE_SYSTEM_DEVICE_KEYBOARD_HPP
#define CORE_SYSTEM_DEVICE_KEYBOARD_HPP

/* ========================================================================= */

#include "../../string.hpp"
#include "../../ptr.hpp"

/* ========================================================================= */

namespace core::system {
    
class Keyboard: public Device {
public:
    Keyboard() {}
    ~Keyboard() {}
    bool Connect() override {}
    bool Disconnect() override {}
    bool IsConnected() const override {}
    String GetType() const override {}
    String GetName() const override {}
    String GetSystemPath() const override {}
    void ProcessEvents() override {}

protected:
    struct HOLD {
        bool connected_;
    
    };

    Pointer<HOLD> hold_; /**< Pointer to the node. */

    void _copy_(const Keyboard& other) noexcept {
        hold_ = other.hold_;
    }
};

} // namespace core::system

/* ========================================================================= */

#endif /* CORE_SYSTEM_DEVICE_KEYBOARD_HPP */