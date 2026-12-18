#include "core/signal_state.h"

namespace core {

bool SignalState::get(const PinRef& pin) const
{
    // find, not values_[pin]: [] would insert a missing pin, and get is const.
    auto it = values_.find(pin);
    if (it == values_.end()) {
        return false;
    }
    return it->second;
}

void SignalState::set(const PinRef& pin, bool value)
{
    values_[pin] = value;
}

void SignalState::clear()
{
    // A missing pin reads as off, so an empty map means everything is off.
    values_.clear();
}

} // namespace core
