#pragma once

#include "core/wire.h"

#include <map>

namespace core {

// The current on/off value of each output pin while a circuit runs.
// Kept apart from Circuit: the circuit is what was drawn, this is what is
// happening now, and it is never saved.
class SignalState {
public:
    // Value of the pin; false if it was never set (a PLC starts with all off).
    bool get(const PinRef& pin) const;

    void set(const PinRef& pin, bool value);

    // Sets every pin back to off.
    void clear();

private:
    // A pin with no entry is off, so only pins that were set take space.
    std::map<PinRef, bool> values_;
};

} // namespace core
