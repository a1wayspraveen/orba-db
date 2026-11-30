#include "orba/core/config.hpp"

#include <cassert>
#include <iostream>

using namespace orba::core;

int main() {
    EngineConfig default_config;

    assert(default_config.validate().is_ok());

    EngineConfig empty_path;
    empty_path.database_path = "";

    assert(empty_path.validate().code() == ErrorCode::InvalidArgument);

    EngineConfig invalid_page_size;
    invalid_page_size.page_size = 5000;

    assert(invalid_page_size.validate().code() == ErrorCode::InvalidArgument);

    EngineConfig zero_page_size;
    zero_page_size.page_size = 0;

    assert(zero_page_size.validate().code() == ErrorCode::InvalidArgument);

    EngineConfig zero_buffer_pool;
    zero_buffer_pool.buffer_pool_capacity = 0;

    assert(zero_buffer_pool.validate().code() == ErrorCode::InvalidArgument);

    EngineConfig custom_config;
    custom_config.database_path = "test.orba";
    custom_config.page_size = 8192;
    custom_config.buffer_pool_capacity = 256;

    assert(custom_config.validate().is_ok());

    std::cout << "Configuration tests passed successfully!" << '\n';

    return 0;
}