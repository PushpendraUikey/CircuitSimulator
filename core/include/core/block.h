#pragma once

#include "core/pin.h"

#include <cstdint>
#include <string>
#include <utility>
#include <vector>

namespace core {

// Identifies a block within a circuit. Wires will refer to blocks by this id.
using BlockId = std::uint32_t;

// One element of a circuit, such as an AND gate. Describes the block only:
// its behaviour will live in the simulation engine.
struct Block {
    Block(BlockId blockId, std::string blockType, std::vector<Pin> blockPins)
        : id(blockId), type(std::move(blockType)), pins(std::move(blockPins))
    {
    }

    BlockId id;
    std::string type; // e.g. "AND"; a name, so new block types need no core change
    std::vector<Pin> pins;
};

} // namespace core
