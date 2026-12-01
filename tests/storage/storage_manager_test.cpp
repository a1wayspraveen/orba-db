#include "orba/storage/storage_manager.hpp"

#include <cassert>
#include <cstddef>
#include <filesystem>
#include <iostream>

using namespace orba::storage;

int main() {
    const std::string database_path = "storage_manager_test.orba";

    std::filesystem::remove(database_path);

    StorageManager storage;

    assert(!storage.is_open());
    assert(!storage.page_count().is_ok());

    assert(storage.create_database(database_path).is_ok());
    assert(storage.is_open());

    auto initial_count = storage.page_count();

    assert(initial_count.is_ok());
    assert(initial_count.value() == 1);

    auto first_page_id = storage.allocate_page();

    assert(first_page_id.is_ok());
    assert(first_page_id.value() == 1);

    auto second_page_id = storage.allocate_page();

    assert(second_page_id.is_ok());
    assert(second_page_id.value() == 2);

    auto count = storage.page_count();

    assert(count.is_ok());
    assert(count.value() == 3);

    assert(!storage.read_page(0).is_ok());
    assert(!storage.write_page(Page(0)).is_ok());

    Page page(1);

    page.data()[0] = std::byte{65};
    page.data()[1] = std::byte{66};

    assert(storage.write_page(page).is_ok());
    assert(storage.flush().is_ok());

    auto read_result = storage.read_page(1);

    assert(read_result.is_ok());
    assert(read_result.value().id() == 1);
    assert(read_result.value().data()[0] == std::byte{65});
    assert(read_result.value().data()[1] == std::byte{66});

    assert(storage.close_database().is_ok());
    assert(!storage.is_open());

    StorageManager reopened_storage;

    assert(reopened_storage.open_database(database_path).is_ok());

    auto reopened_count = reopened_storage.page_count();

    assert(reopened_count.is_ok());
    assert(reopened_count.value() == 3);

    auto reopened_page = reopened_storage.read_page(1);

    assert(reopened_page.is_ok());
    assert(reopened_page.value().data()[0] == std::byte{65});
    assert(reopened_page.value().data()[1] == std::byte{66});

    auto third_page_id = reopened_storage.allocate_page();

    assert(third_page_id.is_ok());
    assert(third_page_id.value() == 3);

    assert(reopened_storage.close_database().is_ok());

    std::filesystem::remove(database_path);

    std::cout << "StorageManager tests passed successfully!" << '\n';

    return 0;
}