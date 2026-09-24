#pragma once
#include <bit>
#include <span>
#include <string_view>

template <class O, class T = std::byte>
    requires(sizeof(T) == sizeof(char))
auto obj_as_span(const O& obj) -> std::span<const T> {
    return std::span(std::bit_cast<const T*>(&obj), sizeof(O));
}

template <class T = std::byte>
    requires(sizeof(T) == sizeof(char))
auto str_as_span(const std::string_view str) -> std::span<const T> {
    return std::span(std::bit_cast<const T*>(str.data()), str.size());
}

template <class T>
auto span_as_str(const T& data) -> std::string_view {
    return std::string_view(std::bit_cast<const char*>(data.data()), data.size());
}
