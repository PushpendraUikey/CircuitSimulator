#include "core/pin.h"

#include <catch2/catch_test_macros.hpp>

#include <string>
#include <type_traits>

TEST_CASE("pin keeps its name and direction")
{
    const core::Pin input("IN1", core::PinDirection::Input);
    const core::Pin output("OUT", core::PinDirection::Output);

    REQUIRE(input.name == "IN1");
    REQUIRE(input.direction == core::PinDirection::Input);
    REQUIRE(output.name == "OUT");
    REQUIRE(output.direction == core::PinDirection::Output);
}

TEST_CASE("pin cannot be created without a direction")
{
    STATIC_REQUIRE_FALSE(std::is_default_constructible_v<core::Pin>);
    STATIC_REQUIRE_FALSE(std::is_constructible_v<core::Pin, std::string>);
}
