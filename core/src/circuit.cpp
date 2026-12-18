#include "core/circuit.h"

#include <algorithm>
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

bool Circuit::removeBlock(BlockId id)
{
    auto it = std::ranges::find_if(blocks_, [id](const Block& block) {
        return block.id == id;
    });
    if (it == blocks_.end()) {
        return false;
    }

    // Drop the block's wires too, so no wire is left pointing at a block
    // that no longer exists.
    std::erase_if(wires_, [id](const Wire& wire) {
        return wire.from.block == id || wire.to.block == id;
    });
    blocks_.erase(it);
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

bool Circuit::removeWire(const Wire& wire)
{
    auto it = std::ranges::find(wires_, wire);
    if (it == wires_.end()) {
        return false;
    }
    wires_.erase(it);
    return true;
}

} // namespace core
