#include "core/version.h"

#include <catch2/catch_test_macros.hpp>

TEST_CASE("version matches the CMake project version")
{
    REQUIRE(core::version() == EXPECTED_VERSION);
}
