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
    src/core/engine.cpp
    src/storage/page.cpp
    src/storage/database_file.cpp
    src/storage/database_header.cpp
    src/storage/storage_manager.cpp
)

add_executable(orba_result_test
    tests/core/result_test.cpp
    src/core/error.cpp
)

add_executable(orba_config_test
    tests/core/config_test.cpp
    src/core/config.cpp
    src/core/error.cpp
)

add_executable(orba_engine_test
    tests/core/engine_test.cpp
    src/core/engine.cpp
    src/core/config.cpp
    src/core/error.cpp
)

add_executable(orba_page_test
    tests/storage/page_test.cpp
    src/storage/page.cpp
)

add_executable(orba_database_file_test
    tests/storage/database_file_test.cpp
    src/storage/database_file.cpp
    src/storage/page.cpp
    src/core/error.cpp
)

add_executable(orba_storage_manager_test
    tests/storage/storage_manager_test.cpp
    src/storage/storage_manager.cpp
    src/storage/database_header.cpp
    src/storage/database_file.cpp
    src/storage/page.cpp
    src/core/error.cpp
)

add_executable(orba_database_header_test
    tests/storage/database_header_test.cpp
    src/storage/database_header.cpp
    src/storage/page.cpp
    src/core/error.cpp
)

foreach(target
    orba
    orba_result_test
    orba_config_test
    orba_engine_test
    orba_page_test
    orba_database_file_test
    orba_storage_manager_test
    orba_database_header_test
)
    target_include_directories(${target} PRIVATE
        ${PROJECT_SOURCE_DIR}/include
    )

    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /WX)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endforeach()

enable_testing()

add_test(NAME ResultTest COMMAND orba_result_test)
add_test(NAME ConfigTest COMMAND orba_config_test)
add_test(NAME EngineTest COMMAND orba_engine_test)
add_test(NAME PageTest COMMAND orba_page_test)
add_test(NAME DatabaseFileTest COMMAND orba_database_file_test)
add_test(NAME StorageManagerTest COMMAND orba_storage_manager_test)
add_test(NAME DatabaseHeaderTest COMMAND orba_database_header_test)
