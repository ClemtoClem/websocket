#ifndef CORE_SYSTEM_DEVICE_HPP
#define CORE_SYSTEM_DEVICE_HPP

/* ========================================================================= */

#include "../../string.hpp"

/* ========================================================================= */

namespace core::system {
    
class Device {
public:
    virtual ~Device() = default;
    virtual bool Connect() = 0;
    virtual bool Disconnect() = 0;
    virtual bool IsConnected() const = 0;
    virtual String GetType() const = 0;
    virtual String GetName() const = 0;
    virtual String GetSystemPath() const = 0;
    virtual void ProcessEvents() = 0;
};

} // namespace core::system

/* ========================================================================= */

#endif /* CORE_SYSTEM_DEVICE_HPP */