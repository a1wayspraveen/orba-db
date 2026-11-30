#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace orba::storage {

using PageId = std::uint64_t;

inline constexpr std::size_t PAGE_SIZE = 4096;

class Page {
public:
    explicit Page(PageId id = 0);

    PageId id() const noexcept;

    std::byte* data() noexcept;
    const std::byte* data() const noexcept;

    void clear() noexcept;

private:
    PageId id_;
    std::array<std::byte, PAGE_SIZE> data_{};
};

}
