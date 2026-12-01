#include "orba/storage/storage_manager.hpp"

#include <filesystem>

namespace orba::storage {

core::Error StorageManager::create_database(const std::string& path) {
    return database_file_.create(path);
}

core::Error StorageManager::open_database(const std::string& path) {
    return database_file_.open(path);
}

core::Error StorageManager::close_database() {
    return database_file_.close();
}

core::Error StorageManager::flush() {
    return database_file_.flush();
}

core::Result<Page> StorageManager::read_page(PageId id) {
    if (!is_open()) {
        return core::Result<Page>::failure(
            core::Error(
                core::ErrorCode::InvalidArgument,
                "No database is open"
            )
        );
    }

    return database_file_.read_page(id);
}

core::Error StorageManager::write_page(const Page& page) {
    if (!is_open()) {
        return core::Error(
            core::ErrorCode::InvalidArgument,
            "No database is open"
        );
    }

    return database_file_.write_page(page);
}

core::Result<std::uint64_t> StorageManager::page_count() {
    if (!is_open()) {
        return core::Result<std::uint64_t>::failure(
            core::Error(
                core::ErrorCode::InvalidArgument,
                "No database is open"
            )
        );
    }

    core::Error flush_result = flush();

    if (!flush_result.is_ok()) {
        return core::Result<std::uint64_t>::failure(flush_result);
    }

    std::error_code filesystem_error;

    const std::uintmax_t file_size =
        std::filesystem::file_size(database_path(), filesystem_error);

    if (filesystem_error) {
        return core::Result<std::uint64_t>::failure(
            core::Error(
                core::ErrorCode::FileReadFailure,
                "Unable to determine database file size"
            )
        );
    }

    if (file_size % PAGE_SIZE != 0) {
        return core::Result<std::uint64_t>::failure(
            core::Error(
                core::ErrorCode::Corruption,
                "Database file size is not aligned to page size"
            )
        );
    }

    return core::Result<std::uint64_t>::success(
        static_cast<std::uint64_t>(file_size / PAGE_SIZE)
    );
}

core::Result<PageId> StorageManager::allocate_page() {
    auto count_result = page_count();

    if (!count_result.is_ok()) {
        return core::Result<PageId>::failure(count_result.error());
    }

    const PageId new_page_id = count_result.value();

    Page new_page(new_page_id);

    core::Error write_result = write_page(new_page);

    if (!write_result.is_ok()) {
        return core::Result<PageId>::failure(write_result);
    }

    return core::Result<PageId>::success(new_page_id);
}

bool StorageManager::is_open() const noexcept {
    return database_file_.is_open();
}

const std::string& StorageManager::database_path() const noexcept {
    return database_file_.path();
}

}
