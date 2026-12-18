#include "core/circuit.h"

#include <string>
#include <utility>

namespace core {

namespace {

// Returns the block's pin with this name, or nullptr if there is none.
const Pin* findPin(const Block& block, const std::string& name)
{
    for (const Pin& pin : block.pins) {
        if (pin.name == name) {
            return &pin;
        }
    }
    return nullptr;
}

} // namespace

bool Circuit::addBlock(Block block)
{
    if (findBlock(block.id) != nullptr) {
        return false;
    }
    blocks_.push_back(std::move(block));
    return true;
}

const Block* Circuit::findBlock(BlockId id) const
{
    for (const Block& block : blocks_) {
        if (block.id == id) {
            return &block;
        }
    }
    return nullptr;
}

AddWireResult Circuit::addWire(Wire wire)
{
    // Each check relies on the one before it: a pin can only be looked up
    // on a block that exists, and only a pin that exists has a direction.
    const Block* fromBlock = findBlock(wire.from.block);
    const Block* toBlock = findBlock(wire.to.block);
    if (fromBlock == nullptr || toBlock == nullptr) {
        return AddWireResult::UnknownBlock;
    }

    const Pin* fromPin = findPin(*fromBlock, wire.from.pin);
    const Pin* toPin = findPin(*toBlock, wire.to.pin);
    if (fromPin == nullptr || toPin == nullptr) {
        return AddWireResult::UnknownPin;
    }

    if (fromPin->direction != PinDirection::Output) {
        return AddWireResult::FromNotOutput;
    }
    if (toPin->direction != PinDirection::Input) {
        return AddWireResult::ToNotInput;
    }

    // An input can have only one driver. This also rejects adding the same
    // wire twice, since a duplicate has the same `to` end.
    for (const Wire& existing : wires_) {
        if (existing.to == wire.to) {
            return AddWireResult::InputAlreadyConnected;
        }
    }

    wires_.push_back(std::move(wire));
    return AddWireResult::Ok;
}

} // namespace core
