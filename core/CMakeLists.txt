# Circuit model and simulation. Must never depend on Qt.
add_library(core STATIC
    src/circuit.cpp
    src/signal_state.cpp
    src/version.cpp
)

target_include_directories(core PUBLIC include)

target_compile_definitions(core PRIVATE CORE_VERSION="${PROJECT_VERSION}")
