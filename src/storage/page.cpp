#include "orba/storage/page.hpp"

namespace orba::storage {

Page::Page(PageId id)
    : id_(id) {}

PageId Page::id() const noexcept {
    return id_;
}

std::byte* Page::data() noexcept {
    return data_.data();
}

const std::byte* Page::data() const noexcept {
    return data_.data();
}

void Page::clear() noexcept {
    data_.fill(std::byte{0});
}

}
