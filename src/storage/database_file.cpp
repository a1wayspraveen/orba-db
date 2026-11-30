#include "orba/storage/database_file.hpp"

#include <filesystem>
#include <limits>

namespace orba::storage {

DatabaseFile::~DatabaseFile() {
    close();
}

core::Error DatabaseFile::create(const std::string& path) {
    if (is_open()) {
        return core::Error(
            core::ErrorCode::InvalidArgument,
            "A database file is already open"
        );
    }

    if (path.empty()) {
        return core::Error(
            core::ErrorCode::InvalidArgument,
            "Database path cannot be empty"
        );
    }

    std::error_code filesystem_error;

    if (std::filesystem::exists(path, filesystem_error)) {
        return core::Error(
            core::ErrorCode::FileOpenFailure,
            "Database file already exists"
        );
    }

    if (filesystem_error) {
        return core::Error(
            core::ErrorCode::FileOpenFailure,
            "Unable to check database file path"
        );
    }

    file_.open(
        path,
        std::ios::binary | std::ios::in | std::ios::out | std::ios::trunc
    );

    if (!file_.is_open()) {
        return core::Error(
            core::ErrorCode::FileOpenFailure,
            "Unable to create database file"
        );
    }

    path_ = path;

    return core::Error(core::ErrorCode::Success, "");
}

core::Error DatabaseFile::open(const std::string& path) {
    if (is_open()) {
        return core::Error(
            core::ErrorCode::InvalidArgument,
            "A database file is already open"
        );
    }

    if (path.empty()) {
        return core::Error(
            core::ErrorCode::InvalidArgument,
            "Database path cannot be empty"
        );
    }

    file_.open(
        path,
        std::ios::binary | std::ios::in | std::ios::out
    );

    if (!file_.is_open()) {
        return core::Error(
            core::ErrorCode::FileOpenFailure,
            "Unable to open database file"
        );
    }

    path_ = path;

    return core::Error(core::ErrorCode::Success, "");
}

core::Error DatabaseFile::close() {
    if (!is_open()) {
        return core::Error(core::ErrorCode::Success, "");
    }

    core::Error flush_result = flush();

    file_.close();
    path_.clear();

    if (file_.fail()) {
        file_.clear();

        return core::Error(
            core::ErrorCode::FileOpenFailure,
            "Unable to close database file"
        );
    }

    if (!flush_result.is_ok()) {
        return flush_result;
    }

    return core::Error(core::ErrorCode::Success, "");
}

core::Error DatabaseFile::flush() {
    if (!is_open()) {
        return core::Error(
            core::ErrorCode::InvalidArgument,
            "No database file is open"
        );
    }

    file_.flush();

    if (!file_) {
        return core::Error(
            core::ErrorCode::FileWriteFailure,
            "Unable to flush database file"
        );
    }

    return core::Error(core::ErrorCode::Success, "");
}

core::Result<Page> DatabaseFile::read_page(PageId id) {
    if (!is_open()) {
        return core::Result<Page>::failure(
            core::Error(
                core::ErrorCode::InvalidArgument,
                "No database file is open"
            )
        );
    }

    if (id > static_cast<PageId>(
        std::numeric_limits<std::streamoff>::max() / PAGE_SIZE
    )) {
        return core::Result<Page>::failure(
            core::Error(
                core::ErrorCode::InvalidArgument,
                "Page ID is too large"
            )
        );
    }

    const auto offset = static_cast<std::streamoff>(id * PAGE_SIZE);

    Page page(id);

    file_.clear();
    file_.seekg(offset);

    if (!file_) {
        return core::Result<Page>::failure(
            core::Error(
                core::ErrorCode::FileReadFailure,
                "Unable to seek to database page"
            )
        );
    }

    file_.read(
        reinterpret_cast<char*>(page.data()),
        static_cast<std::streamsize>(PAGE_SIZE)
    );

    if (file_.gcount() != static_cast<std::streamsize>(PAGE_SIZE)) {
        return core::Result<Page>::failure(
            core::Error(
                core::ErrorCode::FileReadFailure,
                "Unable to read complete database page"
            )
        );
    }

    return core::Result<Page>::success(std::move(page));
}

core::Error DatabaseFile::write_page(const Page& page) {
    if (!is_open()) {
        return core::Error(
            core::ErrorCode::InvalidArgument,
            "No database file is open"
        );
    }

    if (page.id() > static_cast<PageId>(
        std::numeric_limits<std::streamoff>::max() / PAGE_SIZE
    )) {
        return core::Error(
            core::ErrorCode::InvalidArgument,
            "Page ID is too large"
        );
    }

    const auto offset = static_cast<std::streamoff>(
        page.id() * PAGE_SIZE
    );

    file_.clear();
    file_.seekp(offset);

    if (!file_) {
        return core::Error(
            core::ErrorCode::FileWriteFailure,
            "Unable to seek to database page"
        );
    }

    file_.write(
        reinterpret_cast<const char*>(page.data()),
        static_cast<std::streamsize>(PAGE_SIZE)
    );

    if (!file_) {
        return core::Error(
            core::ErrorCode::FileWriteFailure,
            "Unable to write database page"
        );
    }

    return core::Error(core::ErrorCode::Success, "");
}

bool DatabaseFile::is_open() const noexcept {
    return file_.is_open();
}

const std::string& DatabaseFile::path() const noexcept {
    return path_;
}

}
