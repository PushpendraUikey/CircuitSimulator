#include "core/circuit.h"

#include <catch2/catch_test_macros.hpp>

TEST_CASE("new circuit is empty")
{
    const core::Circuit circuit;

    REQUIRE(circuit.blocks().empty());
    REQUIRE(circuit.findBlock(1) == nullptr);
}

TEST_CASE("circuit finds added blocks by id")
{
    core::Circuit circuit;

    REQUIRE(circuit.addBlock(core::Block(1, "AND", {})));
    REQUIRE(circuit.addBlock(core::Block(2, "OR", {})));

    const core::Block* second = circuit.findBlock(2);
    REQUIRE(second != nullptr);
    REQUIRE(second->type == "OR");
    REQUIRE(circuit.findBlock(3) == nullptr);
}

TEST_CASE("circuit keeps blocks in the order they were added")
{
    core::Circuit circuit;
    circuit.addBlock(core::Block(5, "AND", {}));
    circuit.addBlock(core::Block(2, "OR", {}));

    REQUIRE(circuit.blocks().size() == 2);
    REQUIRE(circuit.blocks()[0].id == 5);
    REQUIRE(circuit.blocks()[1].id == 2);
}

TEST_CASE("circuit rejects a duplicate block id and keeps the original")
{
    core::Circuit circuit;
    circuit.addBlock(core::Block(1, "AND", {}));

    REQUIRE_FALSE(circuit.addBlock(core::Block(1, "OR", {})));
    REQUIRE(circuit.blocks().size() == 1);
    REQUIRE(circuit.findBlock(1)->type == "AND");
}
