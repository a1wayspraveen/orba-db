#include "orba/storage/storage_manager.hpp"

#include <filesystem>

namespace orba::storage {

core::Error StorageManager::create_database(const std::string& path) {
    core::Error create_result = database_file_.create(path);

    if (!create_result.is_ok()) {
        return create_result;
    }

    header_ = DatabaseHeader{};

    Page metadata_page(0);

    core::Error header_result = header_.write_to(metadata_page);

    if (!header_result.is_ok()) {
        database_file_.close();
        std::filesystem::remove(path);
        return header_result;
    }

    core::Error write_result = database_file_.write_page(metadata_page);

    if (!write_result.is_ok()) {
        database_file_.close();
        std::filesystem::remove(path);
        return write_result;
    }

    core::Error flush_result = database_file_.flush();

    if (!flush_result.is_ok()) {
        database_file_.close();
        std::filesystem::remove(path);
        return flush_result;
    }

    return core::Error(core::ErrorCode::Success, "");
}

core::Error StorageManager::open_database(const std::string& path) {
    core::Error open_result = database_file_.open(path);

    if (!open_result.is_ok()) {
        return open_result;
    }

    auto page_result = database_file_.read_page(0);

    if (!page_result.is_ok()) {
        database_file_.close();

        return core::Error(
            core::ErrorCode::Corruption,
            "Unable to read database metadata page"
        );
    }

    auto header_result = DatabaseHeader::read_from(page_result.value());

    if (!header_result.is_ok()) {
        database_file_.close();
        return header_result.error();
    }

    header_ = header_result.value();

    auto count_result = page_count();

    if (!count_result.is_ok()) {
        database_file_.close();
        return count_result.error();
    }

    if (header_.next_page_id() != count_result.value()) {
        database_file_.close();

        return core::Error(
            core::ErrorCode::Corruption,
            "Database metadata does not match the file size"
        );
    }

    return core::Error(core::ErrorCode::Success, "");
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

    if (id == 0 || id >= header_.next_page_id()) {
        return core::Result<Page>::failure(
            core::Error(
                core::ErrorCode::InvalidArgument,
                "Invalid data page ID"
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

    if (page.id() == 0 || page.id() >= header_.next_page_id()) {
        return core::Error(
            core::ErrorCode::InvalidArgument,
            "Invalid data page ID"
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
    if (!is_open()) {
        return core::Result<PageId>::failure(
            core::Error(
                core::ErrorCode::InvalidArgument,
                "No database is open"
            )
        );
    }

    const PageId new_page_id = header_.next_page_id();

    Page new_page(new_page_id);

    core::Error write_result = database_file_.write_page(new_page);

    if (!write_result.is_ok()) {
        return core::Result<PageId>::failure(write_result);
    }

    header_.set_next_page_id(new_page_id + 1);

    Page metadata_page(0);

    core::Error header_result = header_.write_to(metadata_page);

    if (!header_result.is_ok()) {
        return core::Result<PageId>::failure(header_result);
    }

    core::Error metadata_write_result =
        database_file_.write_page(metadata_page);

    if (!metadata_write_result.is_ok()) {
        return core::Result<PageId>::failure(metadata_write_result);
    }

    core::Error flush_result = flush();

    if (!flush_result.is_ok()) {
        return core::Result<PageId>::failure(flush_result);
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