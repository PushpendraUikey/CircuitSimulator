#include "core/signal_state.h"

#include <catch2/catch_test_macros.hpp>

TEST_CASE("signal state reads a pin that was never set as off")
{
    const core::SignalState state; // const: get must not change the state

    REQUIRE_FALSE(state.get({1, "Y"}));
}

TEST_CASE("signal state returns the value last set")
{
    core::SignalState state;

    state.set({1, "Y"}, true);
    REQUIRE(state.get({1, "Y"}));

    state.set({1, "Y"}, false);
    REQUIRE_FALSE(state.get({1, "Y"}));
}

TEST_CASE("signal state keeps each pin's value separate")
{
    core::SignalState state;

    state.set({1, "Y"}, true);

    REQUIRE(state.get({1, "Y"}));
    REQUIRE_FALSE(state.get({1, "Q"})); // same block, other pin
    REQUIRE_FALSE(state.get({2, "Y"})); // same pin name, other block
}

TEST_CASE("signal state clear turns every pin off")
{
    core::SignalState state;
    state.set({1, "Y"}, true);
    state.set({2, "Q"}, true);

    state.clear();

    REQUIRE_FALSE(state.get({1, "Y"}));
    REQUIRE_FALSE(state.get({2, "Q"}));
}
