#include "orba/storage/database_header.hpp"

#include <array>
#include <cstddef>
#include <string_view>

namespace orba::storage {

namespace {

constexpr std::array<char, 8> MAGIC = {
    'O', 'R', 'B', 'A', 'D', 'B', '0', '1'
};

constexpr std::size_t MAGIC_OFFSET = 0;
constexpr std::size_t VERSION_OFFSET = 8;
constexpr std::size_t PAGE_SIZE_OFFSET = 12;
constexpr std::size_t NEXT_PAGE_ID_OFFSET = 16;

void write_uint32(std::byte* data, std::size_t offset, std::uint32_t value) {
    for (std::size_t i = 0; i < 4; ++i) {
        data[offset + i] = static_cast<std::byte>(
            (value >> (i * 8)) & 0xFF
        );
    }
}

void write_uint64(std::byte* data, std::size_t offset, std::uint64_t value) {
    for (std::size_t i = 0; i < 8; ++i) {
        data[offset + i] = static_cast<std::byte>(
            (value >> (i * 8)) & 0xFF
        );
    }
}

std::uint32_t read_uint32(const std::byte* data, std::size_t offset) {
    std::uint32_t value = 0;

    for (std::size_t i = 0; i < 4; ++i) {
        value |= static_cast<std::uint32_t>(
            std::to_integer<unsigned char>(data[offset + i])
        ) << (i * 8);
    }

    return value;
}

std::uint64_t read_uint64(const std::byte* data, std::size_t offset) {
    std::uint64_t value = 0;

    for (std::size_t i = 0; i < 8; ++i) {
        value |= static_cast<std::uint64_t>(
            std::to_integer<unsigned char>(data[offset + i])
        ) << (i * 8);
    }

    return value;
}

}

std::uint32_t DatabaseHeader::format_version() const noexcept {
    return format_version_;
}

std::uint32_t DatabaseHeader::page_size() const noexcept {
    return page_size_;
}

std::uint64_t DatabaseHeader::next_page_id() const noexcept {
    return next_page_id_;
}

void DatabaseHeader::set_next_page_id(std::uint64_t page_id) noexcept {
    next_page_id_ = page_id;
}

core::Error DatabaseHeader::write_to(Page& page) const {
    if (page.id() != 0) {
        return core::Error(
            core::ErrorCode::InvalidArgument,
            "Database header must be stored in page 0"
        );
    }

    if (format_version_ != FORMAT_VERSION || page_size_ != PAGE_SIZE) {
        return core::Error(
            core::ErrorCode::InvalidArgument,
            "Invalid database header configuration"
        );
    }

    page.clear();

    for (std::size_t i = 0; i < MAGIC.size(); ++i) {
        page.data()[MAGIC_OFFSET + i] = static_cast<std::byte>(MAGIC[i]);
    }

    write_uint32(page.data(), VERSION_OFFSET, format_version_);
    write_uint32(page.data(), PAGE_SIZE_OFFSET, page_size_);
    write_uint64(page.data(), NEXT_PAGE_ID_OFFSET, next_page_id_);

    return core::Error(core::ErrorCode::Success, "");
}

core::Result<DatabaseHeader> DatabaseHeader::read_from(const Page& page) {
    if (page.id() != 0) {
        return core::Result<DatabaseHeader>::failure(
            core::Error(
                core::ErrorCode::InvalidArgument,
                "Database header must be read from page 0"
            )
        );
    }

    for (std::size_t i = 0; i < MAGIC.size(); ++i) {
        if (std::to_integer<unsigned char>(
            page.data()[MAGIC_OFFSET + i]
        ) != static_cast<unsigned char>(MAGIC[i])) {
            return core::Result<DatabaseHeader>::failure(
                core::Error(
                    core::ErrorCode::Corruption,
                    "Invalid database file identifier"
                )
            );
        }
    }

    const std::uint32_t version = read_uint32(
        page.data(),
        VERSION_OFFSET
    );

    const std::uint32_t stored_page_size = read_uint32(
        page.data(),
        PAGE_SIZE_OFFSET
    );

    const std::uint64_t next_page_id = read_uint64(
        page.data(),
        NEXT_PAGE_ID_OFFSET
    );

    if (version != FORMAT_VERSION) {
        return core::Result<DatabaseHeader>::failure(
            core::Error(
                core::ErrorCode::NotImplemented,
                "Unsupported database format version"
            )
        );
    }

    if (stored_page_size != PAGE_SIZE) {
        return core::Result<DatabaseHeader>::failure(
            core::Error(
                core::ErrorCode::Corruption,
                "Database page size does not match this engine"
            )
        );
    }

    if (next_page_id < FIRST_DATA_PAGE_ID) {
        return core::Result<DatabaseHeader>::failure(
            core::Error(
                core::ErrorCode::Corruption,
                "Invalid next page identifier"
            )
        );
    }

    DatabaseHeader header;
    header.format_version_ = version;
    header.page_size_ = stored_page_size;
    header.next_page_id_ = next_page_id;

    return core::Result<DatabaseHeader>::success(header);
}

}