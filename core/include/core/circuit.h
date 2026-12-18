#pragma once

#include "core/block.h"

#include <vector>

namespace core {

// Holds the blocks of a circuit and keeps it consistent: every block id
// is unique.
class Circuit {
public:
    // Adds the block. Returns false, and changes nothing, if a block with
    // the same id is already in the circuit.
    bool addBlock(Block block);

    // Returns the block with this id, or nullptr if there is none.
    // The pointer is only valid until the circuit is next changed.
    const Block* findBlock(BlockId id) const;

    // All blocks, in the order they were added.
    const std::vector<Block>& blocks() const { return blocks_; }

private:
    std::vector<Block> blocks_;
};

} // namespace core
