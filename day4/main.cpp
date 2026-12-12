#include "arena.hpp"
#include "input.hpp"
#include "types.hpp"

#include <iostream>
#include <ranges>
#include <string_view>
#include <vector>
#include <string>

static std::size_t cost_calculator(std::string_view sv);

int main(int argc, char *argv[]) {
    std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();
    if (argc < 2) { std::cerr << "Usage: day4 <input>\n"; return 1; }

    arena::Arena a(1024 * 1024);
    input::FileReader file = input::FileReader(a, argv[1]);

    u32 cost{};
    std::vector<std::string_view> vec;

    while (auto line = file.next_line()) {
        vec.push_back(*line);
        cost += cost_calculator(*line);
    }

    auto concatenated = vec | std::views::join | std::ranges::to<std::string>();
    u32 cost_2 = cost_calculator(concatenated);

    std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
    std::cout << "Time difference: " << std::chrono::duration_cast<std::chrono::nanoseconds>(end - begin).count() << "[ns]\n";

    std::cout << "Result: " << cost << ", " << cost_2 << '\n';

    return 0;
}

static std::size_t cost_calculator(std::string_view sv) {
    std::size_t i{};
    for (i = 1; i < sv.size(); ++i) {
        bool success = true;
        for (std::size_t k = 0; k < i; ++k){
            char c = sv[k];
            for (std::size_t j = k; j < sv.size(); j += i) {
                if (sv[j] == '?') continue;
                if (c == '?') { c = sv[j]; continue; }
                if (sv[j] != c) { success = false; break; }
            }
            if (!success) break;
        }
        if (success) break;
    }
    return i;
}
