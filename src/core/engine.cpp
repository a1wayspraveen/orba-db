#include "orba/core/engine.hpp"

namespace orba::core {

Engine::Engine(EngineConfig config)
    : config_(config), state_(EngineState::Stopped) {}

Error Engine::initialize() {
    if (is_running()) {
        return Error(
            ErrorCode::InvalidArgument,
            "Database engine is already running"
        );
    }

    Error validation = config_.validate();

    if (!validation.is_ok()) {
        return validation;
    }

    state_ = EngineState::Running;

    return Error(ErrorCode::Success, "");
}

Error Engine::shutdown() {
    if (!is_running()) {
        return Error(ErrorCode::Success, "");
    }

    state_ = EngineState::Stopped;

    return Error(ErrorCode::Success, "");
}

EngineState Engine::state() const noexcept {
    return state_;
}

bool Engine::is_running() const noexcept {
    return state_ == EngineState::Running;
}

const EngineConfig& Engine::config() const noexcept {
    return config_;
}

}