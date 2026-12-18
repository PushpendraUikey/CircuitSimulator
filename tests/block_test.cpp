#include "core/block.h"

#include <catch2/catch_test_macros.hpp>

#include <string>
#include <type_traits>

TEST_CASE("block keeps its id, type and pins in order")
{
    const core::Block gate(7, "AND",
                           {core::Pin("A", core::PinDirection::Input),
                            core::Pin("B", core::PinDirection::Input),
                            core::Pin("Q", core::PinDirection::Output)});

    REQUIRE(gate.id == 7);
    REQUIRE(gate.type == "AND");
    REQUIRE(gate.pins.size() == 3);
    REQUIRE(gate.pins[0].name == "A");
    REQUIRE(gate.pins[1].name == "B");
    REQUIRE(gate.pins[2].name == "Q");
    REQUIRE(gate.pins[2].direction == core::PinDirection::Output);
}

TEST_CASE("block can have no pins")
{
    const core::Block empty(1, "LABEL", {});

    REQUIRE(empty.pins.empty());
}

TEST_CASE("block cannot be created without an id and type")
{
    STATIC_REQUIRE_FALSE(std::is_default_constructible_v<core::Block>);
    STATIC_REQUIRE_FALSE(std::is_constructible_v<core::Block, std::string>);
}
