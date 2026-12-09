#include <foonathan/memory/container.hpp>

#include <cstddef>
#include <cstdio>
#include <functional>
#include <memory>
#include <set>

namespace {

std::size_t allocated_bytes = 0;

template <typename T>
struct RecordingAllocator {
    using value_type = T;

    RecordingAllocator() = default;

    template <typename U>
    RecordingAllocator(const RecordingAllocator<U>&) noexcept {}

    T* allocate(std::size_t count) {
        allocated_bytes = count * sizeof(T);
        return std::allocator<T>{}.allocate(count);
    }

    void deallocate(T* ptr, std::size_t count) noexcept {
        std::allocator<T>{}.deallocate(ptr, count);
    }
};

template <typename T, typename U>
bool operator==(const RecordingAllocator<T>&, const RecordingAllocator<U>&) noexcept {
    return true;
}

template <typename T, typename U>
bool operator!=(const RecordingAllocator<T>&, const RecordingAllocator<U>&) noexcept {
    return false;
}

} // namespace

int main() {
    std::set<int, std::less<int>, RecordingAllocator<int>> values;
    values.insert(42);

    constexpr auto generated_size = foonathan::memory::set_node_size<int>::value;
    if (generated_size != allocated_bytes) {
        std::fprintf(stderr, "set_node_size<int> reports %zu bytes, std::set allocated %zu bytes\n",
                     generated_size, allocated_bytes);
        return 1;
    }
    return 0;
}
