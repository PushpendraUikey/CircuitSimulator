#include "core/circuit.h"

#include <catch2/catch_test_macros.hpp>

namespace {

using core::AddWireResult;
using core::Block;
using core::Pin;
using core::PinDirection;
using core::PinRef;
using core::Wire;

// Two-input gate (A, B in; Y out) and one-input gate (A in; Y out).
Block twoInputGate(core::BlockId id, const char* type)
{
    return Block(id, type, {Pin("A", PinDirection::Input),
                            Pin("B", PinDirection::Input),
                            Pin("Y", PinDirection::Output)});
}

Block oneInputGate(core::BlockId id, const char* type)
{
    return Block(id, type, {Pin("A", PinDirection::Input),
                            Pin("Y", PinDirection::Output)});
}

// Block 1 is an AND gate, block 2 an OR gate, block 3 a NOT gate. No wires.
core::Circuit threeGates()
{
    core::Circuit circuit;
    circuit.addBlock(twoInputGate(1, "AND"));
    circuit.addBlock(twoInputGate(2, "OR"));
    circuit.addBlock(oneInputGate(3, "NOT"));
    return circuit;
}

} // namespace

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

TEST_CASE("circuit adds a valid wire")
{
    core::Circuit circuit = threeGates();
    const Wire wire({1, "Y"}, {2, "A"});

    REQUIRE(circuit.addWire(wire) == AddWireResult::Ok);
    REQUIRE(circuit.wires().size() == 1);
    REQUIRE(circuit.wires()[0] == wire);
}

TEST_CASE("circuit rejects a wire with an unknown block")
{
    core::Circuit circuit = threeGates();

    REQUIRE(circuit.addWire(Wire({9, "Y"}, {2, "A"})) == AddWireResult::UnknownBlock);
    REQUIRE(circuit.addWire(Wire({1, "Y"}, {9, "A"})) == AddWireResult::UnknownBlock);
    REQUIRE(circuit.wires().empty());
}

TEST_CASE("circuit rejects a wire with an unknown pin")
{
    core::Circuit circuit = threeGates();

    REQUIRE(circuit.addWire(Wire({1, "Z"}, {2, "A"})) == AddWireResult::UnknownPin);
    REQUIRE(circuit.addWire(Wire({1, "Y"}, {2, "Z"})) == AddWireResult::UnknownPin);
    REQUIRE(circuit.wires().empty());
}

TEST_CASE("circuit rejects a wire from an input pin")
{
    core::Circuit circuit = threeGates();

    REQUIRE(circuit.addWire(Wire({1, "A"}, {2, "B"})) == AddWireResult::FromNotOutput);
    REQUIRE(circuit.wires().empty());
}

TEST_CASE("circuit rejects a wire to an output pin")
{
    core::Circuit circuit = threeGates();

    REQUIRE(circuit.addWire(Wire({1, "Y"}, {2, "Y"})) == AddWireResult::ToNotInput);
    REQUIRE(circuit.wires().empty());
}

TEST_CASE("circuit rejects a second driver for an input and keeps the first")
{
    core::Circuit circuit = threeGates();
    const Wire first({1, "Y"}, {2, "A"});
    REQUIRE(circuit.addWire(first) == AddWireResult::Ok);

    REQUIRE(circuit.addWire(Wire({3, "Y"}, {2, "A"})) == AddWireResult::InputAlreadyConnected);
    REQUIRE(circuit.wires().size() == 1);
    REQUIRE(circuit.wires()[0] == first);
}

TEST_CASE("circuit rejects the same wire twice")
{
    core::Circuit circuit = threeGates();
    REQUIRE(circuit.addWire(Wire({1, "Y"}, {2, "A"})) == AddWireResult::Ok);

    REQUIRE(circuit.addWire(Wire({1, "Y"}, {2, "A"})) == AddWireResult::InputAlreadyConnected);
    REQUIRE(circuit.wires().size() == 1);
}

TEST_CASE("circuit lets one output drive several inputs")
{
    core::Circuit circuit = threeGates();

    REQUIRE(circuit.addWire(Wire({1, "Y"}, {2, "A"})) == AddWireResult::Ok);
    REQUIRE(circuit.addWire(Wire({1, "Y"}, {3, "A"})) == AddWireResult::Ok);
    REQUIRE(circuit.wires().size() == 2);
}

TEST_CASE("circuit lets a block feed its own input")
{
    core::Circuit circuit = threeGates();

    REQUIRE(circuit.addWire(Wire({1, "Y"}, {1, "A"})) == AddWireResult::Ok);
    REQUIRE(circuit.wires().size() == 1);
}
