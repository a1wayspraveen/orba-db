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
)

target_include_directories(orba PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

if(MSVC)
    target_compile_options(orba PRIVATE /W4 /WX)
else()
    target_compile_options(orba PRIVATE -Wall -Wextra -Wpedantic)
endif()