#include <print>

#include "random.hpp"

namespace {
auto print_bytes(const std::span<const std::byte> data) -> void {
    for(auto b : data) {
        printf("%02X", int(b));
    }
    printf("\n");
}
} // namespace

auto main(const int argc, const char* const* const argv) -> int {
    auto engine = RandomEngine();
    if(argc < 2 || argv[1][0] == '1') {
        std::println("random test");
        auto v = std::vector<std::byte>();
        for(auto i = 0; i <= 64; i += 1) {
            printf("%02d: ", i);
            v.resize(i);
            engine.random_fill(v);
            print_bytes(v);
        }
        print_bytes(engine.generate(32));
        print_bytes(engine.generate<32>());
    } else if(argv[1][0] == '2') {
        std::println("benchmark");
        auto v = std::array<std::byte, 32>();
        for(auto i = 0; i <= 500000000; i += 1) {
            engine.random_fill_fixed_len<32>(v.data());
        }
    } else {
        return 1;
    }

    return 0;
}
