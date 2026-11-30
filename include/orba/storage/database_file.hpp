#pragma once

#include "orba/core/error.hpp"
#include "orba/core/result.hpp"
#include "orba/storage/page.hpp"

#include <fstream>
#include <string>

namespace orba::storage {

class DatabaseFile {
public:
    DatabaseFile() = default;
    ~DatabaseFile();

    DatabaseFile(const DatabaseFile&) = delete;
    DatabaseFile& operator=(const DatabaseFile&) = delete;

    core::Error create(const std::string& path);
    core::Error open(const std::string& path);
    core::Error close();
    core::Error flush();

    core::Result<Page> read_page(PageId id);
    core::Error write_page(const Page& page);

    bool is_open() const noexcept;
    const std::string& path() const noexcept;

private:
    std::fstream file_;
    std::string path_;
};

}
