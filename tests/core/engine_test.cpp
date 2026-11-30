#include "orba/core/engine.hpp"

#include <cassert>
#include <iostream>

using namespace orba::core;

int main() {
    Engine engine;

    assert(engine.state() == EngineState::Stopped);
    assert(!engine.is_running());

    Error initialization = engine.initialize();

    assert(initialization.is_ok());
    assert(engine.is_running());
    assert(engine.state() == EngineState::Running);

    Error duplicate_initialization = engine.initialize();

    assert(!duplicate_initialization.is_ok());

    Error shutdown = engine.shutdown();

    assert(shutdown.is_ok());
    assert(!engine.is_running());
    assert(engine.state() == EngineState::Stopped);

    Error repeated_shutdown = engine.shutdown();

    assert(repeated_shutdown.is_ok());

    EngineConfig invalid_config;
    invalid_config.page_size = 5000;

    Engine invalid_engine(invalid_config);

    Error invalid_initialization = invalid_engine.initialize();

    assert(!invalid_initialization.is_ok());
    assert(!invalid_engine.is_running());

    std::cout << "Engine lifecycle tests passed successfully!" << '\n';

    return 0;
}