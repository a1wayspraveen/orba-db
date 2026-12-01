#pragma once

#include "orba/core/error.hpp"
#include "orba/core/result.hpp"
#include "orba/storage/database_file.hpp"
#include "orba/storage/database_header.hpp"
#include "orba/storage/page.hpp"

#include <cstdint>
#include <string>

namespace orba::storage {

class StorageManager {
public:
    StorageManager() = default;

    StorageManager(const StorageManager&) = delete;
    StorageManager& operator=(const StorageManager&) = delete;

    core::Error create_database(const std::string& path);
    core::Error open_database(const std::string& path);
    core::Error close_database();
    core::Error flush();

    core::Result<Page> read_page(PageId id);
    core::Error write_page(const Page& page);

    core::Result<PageId> allocate_page();
    core::Result<std::uint64_t> page_count();

    bool is_open() const noexcept;
    const std::string& database_path() const noexcept;

private:
    DatabaseFile database_file_;
    DatabaseHeader header_;
};

}