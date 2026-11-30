cmake_minimum_required(VERSION 3.20)

project(ORBA_DB
    VERSION 0.1.0
    DESCRIPTION "ORBA DB - Engineered for Data."
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(orba
    src/main.cpp
    src/core/error.cpp
    src/core/config.cpp
)

target_include_directories(orba PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

add_executable(orba_result_test
    tests/core/result_test.cpp
    src/core/error.cpp
)

target_include_directories(orba_result_test PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

add_executable(orba_config_test
    tests/core/config_test.cpp
    src/core/config.cpp
    src/core/error.cpp
)

target_include_directories(orba_config_test PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

enable_testing()

add_test(NAME ResultTest COMMAND orba_result_test)
add_test(NAME ConfigTest COMMAND orba_config_test)