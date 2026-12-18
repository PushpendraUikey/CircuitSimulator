#include "core/circuit.h"

#include <utility>

namespace core {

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

} // namespace core
