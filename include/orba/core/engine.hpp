#pragma once

#include "orba/core/config.hpp"
#include "orba/core/error.hpp"

namespace orba::core {

enum class EngineState {
    Stopped,
    Running
};

class Engine {
public:
    explicit Engine(EngineConfig config = {});

    Error initialize();
    Error shutdown();

    EngineState state() const noexcept;
    bool is_running() const noexcept;

    const EngineConfig& config() const noexcept;

private:
    EngineConfig config_;
    EngineState state_;
};

}