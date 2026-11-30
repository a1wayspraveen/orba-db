#include "orba/storage/database_file.hpp"

#include <cassert>
#include <cstddef>
#include <filesystem>
#include <iostream>

using namespace orba::storage;

int main() {
    const std::string database_path = "storage_test.orba";

    std::filesystem::remove(database_path);

    DatabaseFile database;

    assert(!database.is_open());

    auto creation = database.create(database_path);

    assert(creation.is_ok());
    assert(database.is_open());
    assert(database.path() == database_path);

    Page page(0);

    page.data()[0] = std::byte{65};
    page.data()[1] = std::byte{66};
    page.data()[2] = std::byte{67};

    auto write_result = database.write_page(page);

    assert(write_result.is_ok());
    assert(database.flush().is_ok());

    auto read_result = database.read_page(0);

    assert(read_result.is_ok());
    assert(read_result.value().id() == 0);
    assert(read_result.value().data()[0] == std::byte{65});
    assert(read_result.value().data()[1] == std::byte{66});
    assert(read_result.value().data()[2] == std::byte{67});

    assert(database.close().is_ok());
    assert(!database.is_open());

    DatabaseFile reopened_database;

    assert(reopened_database.open(database_path).is_ok());

    auto reopened_page = reopened_database.read_page(0);

    assert(reopened_page.is_ok());
    assert(reopened_page.value().data()[0] == std::byte{65});
    assert(reopened_page.value().data()[1] == std::byte{66});
    assert(reopened_page.value().data()[2] == std::byte{67});

    assert(reopened_database.close().is_ok());

    DatabaseFile existing_database;

    assert(!existing_database.create(database_path).is_ok());

    std::filesystem::remove(database_path);

    std::cout << "DatabaseFile tests passed successfully!" << '\n';

    return 0;
}
