#pragma once

#include <string>

namespace orba::core {

enum class ErrorCode {
    Success = 0,
    InvalidArgument,
    FileNotFound,
    FileOpenFailure,
    FileReadFailure,
    FileWriteFailure,
    Corruption,
    NotImplemented,
    InternalError
};

class Error {
public:
    Error(ErrorCode code, std::string message);

    ErrorCode code() const noexcept;
    const std::string& message() const noexcept;
    bool is_ok() const noexcept;

private:
    ErrorCode code_;
    std::string message_;
};

}