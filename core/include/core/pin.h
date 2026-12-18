#pragma once

#include <string>
#include <utility>

namespace core {

enum class PinDirection {
    Input,
    Output,
};

// A connection point on a block. Describes the pin only: live signal values
// belong to the simulation, not to the circuit model.
struct Pin {
    // Both values are required, so a pin can't get a direction by accident.
    Pin(std::string pinName, PinDirection pinDirection)
        : name(std::move(pinName)), direction(pinDirection)
    {
    }

    std::string name;
    PinDirection direction;
};

} // namespace core
