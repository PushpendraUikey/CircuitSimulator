#include "core/wire.h"

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

TEST_CASE("wire keeps both of its ends")
{
    const core::Wire wire({1, "Q"}, {2, "A"});

    REQUIRE(wire.from.block == 1);
    REQUIRE(wire.from.pin == "Q");
    REQUIRE(wire.to.block == 2);
    REQUIRE(wire.to.pin == "A");
}

TEST_CASE("wires are equal only when both ends match")
{
    const core::Wire wire({1, "Q"}, {2, "A"});

    REQUIRE(wire == core::Wire({1, "Q"}, {2, "A"}));
    REQUIRE_FALSE(wire == core::Wire({1, "Q"}, {2, "B"}));
    REQUIRE_FALSE(wire == core::Wire({3, "Q"}, {2, "A"}));
    REQUIRE_FALSE(wire == core::Wire({2, "A"}, {1, "Q"})); // direction matters
}

TEST_CASE("wire cannot be created without both ends")
{
    STATIC_REQUIRE_FALSE(std::is_default_constructible_v<core::PinRef>);
    STATIC_REQUIRE_FALSE(std::is_default_constructible_v<core::Wire>);
    STATIC_REQUIRE_FALSE(std::is_constructible_v<core::Wire, core::PinRef>);
}
