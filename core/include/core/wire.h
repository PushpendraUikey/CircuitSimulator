#pragma once

#include "core/block.h"

#include <compare>
#include <string>
#include <utility>

namespace core {

// Names one pin of one block in a circuit.
struct PinRef {
    PinRef(BlockId blockId, std::string pinName)
        : block(blockId), pin(std::move(pinName))
    {
    }

    auto operator<=>(const PinRef&) const = default;

    BlockId block;
    std::string pin;
};

// Carries a signal from an output pin to an input pin. One output feeding
// several inputs is several wires.
struct Wire {
    Wire(PinRef source, PinRef target)
        : from(std::move(source)), to(std::move(target))
    {
    }

    bool operator==(const Wire&) const = default;

    PinRef from; // an output pin
    PinRef to;   // an input pin
};

} // namespace core
