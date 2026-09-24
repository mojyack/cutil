#include <array>
#include <print>
#include <thread>

#include "multi-event.hpp"

auto main() -> int {
    constexpr auto num_iterates = 100;
    constexpr auto num_threads  = 100;

    auto running     = std::atomic_bool(true);
    auto count       = std::atomic_int(0);
    auto exitted     = std::atomic_int(0);
    auto multi_event = MultiEvent();
    auto threads     = std::array<std::thread, num_threads>();
    for(auto& thread : threads) {
        thread = std::thread([&]() {
            while(true) {
                const auto token = multi_event.prepare();
                if(!running) {
                    break;
                }
                count.fetch_add(1);
                multi_event.wait(token);
            }
            exitted.fetch_add(1);
        });
    }

    for(auto i = 0; i < num_iterates; i += 1) {
        multi_event.notify();
    }

    std::println("ideal={} result={}", num_iterates * num_threads, int(count));

    running = false;
    multi_event.notify();
    for(auto& thread : threads) {
        thread.join();
    }

    std::println("pass");

    return 0;
}
