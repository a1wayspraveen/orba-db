#include "orba/storage/page.hpp"

#include <cassert>
#include <cstddef>
#include <iostream>

using namespace orba::storage;

int main() {
    Page page(42);

    assert(page.id() == 42);
    assert(PAGE_SIZE == 4096);

    for (std::size_t i = 0; i < PAGE_SIZE; ++i) {
        assert(page.data()[i] == std::byte{0});
    }

    page.data()[0] = std::byte{65};
    page.data()[100] = std::byte{100};

    assert(page.data()[0] == std::byte{65});
    assert(page.data()[100] == std::byte{100});

    page.clear();

    assert(page.data()[0] == std::byte{0});
    assert(page.data()[100] == std::byte{0});

    std::cout << "Page tests passed successfully!" << '\n';

    return 0;
}
