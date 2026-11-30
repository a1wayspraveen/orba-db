#include "orba/core/result.hpp"

#include <cassert>
#include <iostream>
#include <string>

using namespace orba::core;

int main() {
    auto success = Result<int>::success(100);

    assert(success.is_ok());
    assert(success.value() == 100);

    auto failure = Result<int>::failure(
        Error(ErrorCode::FileNotFound, "Database file not found")
    );

    assert(failure.is_error());
    assert(failure.error().code() == ErrorCode::FileNotFound);
    assert(failure.error().message() == "Database file not found");

    std::cout << "Result<T> tests passed successfully!" << '\n';

    return 0;
}