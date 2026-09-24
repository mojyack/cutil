#include <cstring>
#include <print>
#include <string>

#include "assert.hpp"
#include "span.hpp"

auto main() -> int {
    auto str = std::string("hello");

    // object to span
    dynamic_assert(obj_as_span(str).size() == sizeof(str));

    // str to span
    dynamic_assert(std::memcmp(str.data(), str_as_span(str).data(), str.size()) == 0);
    dynamic_assert(std::memcmp(str.data(), str_as_span<char>(str).data(), str.size()) == 0);
    dynamic_assert(std::memcmp(str.data(), str_as_span<std::byte>(str).data(), str.size()) == 0);

    // span to str
    auto span_char = std::span{str.data(), str.size()};
    auto span_byte = std::span{(std::byte*)str.data(), str.size()};
    dynamic_assert(std::memcmp(str.data(), span_as_str(span_char).data(), str.size()) == 0);
    dynamic_assert(std::memcmp(str.data(), span_as_str(span_byte).data(), str.size()) == 0);

    std::println("ok");
    return 0;
}
