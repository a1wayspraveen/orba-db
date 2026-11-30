#pragma once

#include "orba/core/error.hpp"

#include <stdexcept>
#include <utility>
#include <variant>

namespace orba::core {

template <typename T>
class Result {
public:
    static Result success(T value) {
        return Result(std::move(value));
    }

    static Result failure(Error error) {
        return Result(std::move(error));
    }

    bool is_ok() const noexcept {
        return std::holds_alternative<T>(data_);
    }

    bool is_error() const noexcept {
        return !is_ok();
    }

    const T& value() const {
        if (is_error()) {
            throw std::logic_error("Cannot access value of failed result");
        }

        return std::get<T>(data_);
    }

    T& value() {
        if (is_error()) {
            throw std::logic_error("Cannot access value of failed result");
        }

        return std::get<T>(data_);
    }

    const Error& error() const {
        if (is_ok()) {
            throw std::logic_error("Cannot access error of successful result");
        }

        return std::get<Error>(data_);
    }

private:
    explicit Result(T value)
        : data_(std::in_place_type<T>, std::move(value)) {}

    explicit Result(Error error)
        : data_(std::in_place_type<Error>, std::move(error)) {}

    std::variant<T, Error> data_;
};

}