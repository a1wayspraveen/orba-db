#pragma once

#include "orba/core/error.hpp"
#include "orba/core/result.hpp"
#include "orba/storage/page.hpp"

#include <cstdint>

namespace orba::storage {

class DatabaseHeader {
public:
    static constexpr std::uint32_t FORMAT_VERSION = 1;

    static constexpr std::uint64_t FIRST_DATA_PAGE_ID = 1;

    DatabaseHeader() = default;

    std::uint32_t format_version() const noexcept;
    std::uint32_t page_size() const noexcept;
    std::uint64_t next_page_id() const noexcept;

    void set_next_page_id(std::uint64_t page_id) noexcept;

    core::Error write_to(Page& page) const;

    static core::Result<DatabaseHeader> read_from(
        const Page& page
    );

private:
    std::uint32_t format_version_ = FORMAT_VERSION;
    std::uint32_t page_size_ = PAGE_SIZE;
    std::uint64_t next_page_id_ = FIRST_DATA_PAGE_ID;
};

}