#include "orba/storage/database_header.hpp"

#include <cassert>
#include <cstddef>
#include <iostream>

using namespace orba::storage;

int main() {
    Page metadata_page(0);

    DatabaseHeader header;

    assert(header.format_version() == 1);
    assert(header.page_size() == PAGE_SIZE);
    assert(header.next_page_id() == 1);

    assert(header.write_to(metadata_page).is_ok());

    auto read_result = DatabaseHeader::read_from(metadata_page);

    assert(read_result.is_ok());
    assert(read_result.value().format_version() == 1);
    assert(read_result.value().page_size() == PAGE_SIZE);
    assert(read_result.value().next_page_id() == 1);

    header.set_next_page_id(5);

    assert(header.write_to(metadata_page).is_ok());

    auto updated_result = DatabaseHeader::read_from(metadata_page);

    assert(updated_result.is_ok());
    assert(updated_result.value().next_page_id() == 5);

    Page invalid_page(0);

    auto invalid_result = DatabaseHeader::read_from(invalid_page);

    assert(!invalid_result.is_ok());

    Page wrong_id_page(1);

    assert(!header.write_to(wrong_id_page).is_ok());
    assert(!DatabaseHeader::read_from(wrong_id_page).is_ok());

    std::cout << "DatabaseHeader tests passed successfully!" << '\n';

    return 0;
}