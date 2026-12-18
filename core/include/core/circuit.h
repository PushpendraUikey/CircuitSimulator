#pragma once

#include "core/wire.h"

#include <vector>

namespace core {

// Why Circuit::addWire accepted or rejected a wire.
enum class AddWireResult {
    Ok,
    UnknownBlock,          // from.block or to.block isn't in the circuit
    UnknownPin,            // the block exists but has no pin with that name
    FromNotOutput,         // wire.from names an input pin
    ToNotInput,            // wire.to names an output pin
    InputAlreadyConnected, // another wire already drives wire.to
};

// Holds the blocks and wires of a circuit and keeps it consistent: every
// block id is unique, and every wire runs from an existing output pin to an
// existing input pin that nothing else drives.
class Circuit {
public:
    // Adds the block. Returns false, and changes nothing, if a block with
    // the same id is already in the circuit.
    bool addBlock(Block block);

    // Removes the block and every wire connected to it. Returns false, and
    // changes nothing, if there is no block with this id.
    bool removeBlock(BlockId id);

    // Returns the block with this id, or nullptr if there is none.
    // The pointer is only valid until the circuit is next changed.
    const Block* findBlock(BlockId id) const;

    // All blocks, in the order they were added.
    const std::vector<Block>& blocks() const { return blocks_; }

    // Adds the wire if both ends exist and it runs from an output to an
    // unconnected input. Otherwise changes nothing and says why. A block may
    // feed its own input; that is feedback, which latches rely on.
    AddWireResult addWire(Wire wire);

    // Removes the wire. Returns false, and changes nothing, if the circuit
    // has no such wire.
    bool removeWire(const Wire& wire);

    // All wires, in the order they were added.
    const std::vector<Wire>& wires() const { return wires_; }

private:
    std::vector<Block> blocks_;
    std::vector<Wire> wires_;
};

} // namespace core
