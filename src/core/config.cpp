#include "orba/core/config.hpp"

namespace orba::core {

Error EngineConfig::validate() const {
    if (database_path.empty()) {
        return Error(
            ErrorCode::InvalidArgument,
            "Database path cannot be empty"
        );
    }

    if (page_size < 512 || (page_size & (page_size - 1)) != 0) {
        return Error(
            ErrorCode::InvalidArgument,
            "Page size must be a power of two and at least 512 bytes"
        );
    }

    if (buffer_pool_capacity == 0) {
        return Error(
            ErrorCode::InvalidArgument,
            "Buffer pool capacity must be greater than zero"
        );
    }

    return Error(ErrorCode::Success, "");
}

}