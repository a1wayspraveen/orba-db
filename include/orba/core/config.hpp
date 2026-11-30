#pragma once

#include "orba/core/error.hpp"

#include <cstddef>
#include <string>

namespace orba::core {

struct EngineConfig {
    std::string database_path = "orba.db";
    std::size_t page_size = 4096;
    std::size_t buffer_pool_capacity = 128;

    Error validate() const;
};

}