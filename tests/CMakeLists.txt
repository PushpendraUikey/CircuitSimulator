include(FetchContent)

FetchContent_Declare(Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG        v3.16.1
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(Catch2)

add_executable(core_tests
    block_test.cpp
    circuit_test.cpp
    pin_test.cpp
    signal_state_test.cpp
    version_test.cpp
    wire_test.cpp
)

target_link_libraries(core_tests PRIVATE core Catch2::Catch2WithMain)
target_compile_definitions(core_tests PRIVATE EXPECTED_VERSION="${PROJECT_VERSION}")

# Registers every TEST_CASE with CTest.
list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
include(Catch)
catch_discover_tests(core_tests)
