#pragma once
#include <atomic>

// Multiple Waiters / Multiple Notifiers
struct MultiEvent {
    std::atomic_uint generation;

    auto prepare() const -> unsigned {
        return generation.load();
    }

    auto wait(const unsigned token) const -> void {
        generation.wait(token);
    }

    auto notify() -> void {
        generation.fetch_add(1);
        generation.notify_all();
    }
};
