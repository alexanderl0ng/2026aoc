#include "arena.hpp"
#include "input.hpp"
#include "types.hpp"

#include <iostream>
#include <unordered_map>

int main(int argc, char *argv[]) {
    std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();
    if (argc < 2) { std::cerr << "Usage: day2 <input>\n"; return 1; }

    arena::Arena a(1024 * 1024);
    input::FileReader file = input::FileReader(a, argv[1]);

    std::unordered_map<char, u8> m{{'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};
    std::array<std::pair<char, u16>, 6> sum{{{'r', 0}, {'v', 0}, {'b', 0}, {'g', 0}, {'y', 0}, {'o', 0}}};
    u16 distance{};
    u16 distance_2{};

    char start = 'r';

    while (auto line = file.next_line()) {
        for (const char& c : *line) {
            u8 v = m[c];
            if (v > m[start]) {
                distance += v - m[start];
                start = c;
            } else {
                distance += v + (6 - m[start]);
                start = c;
            }
            for (auto& [colour, count] : sum) {
                if (colour == c) { ++count; break; }
            }
        }
    }


    char prev = 'r';

    for (auto& [colour, count] : sum) {
        if (count == 0) continue;
        distance_2 += (count - 1) * 6;
        if (colour == prev) continue;
        distance_2 += m[colour] + (6 - m[prev]);
        prev = colour;
    }

    std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
    std::cout << "Time difference: " << std::chrono::duration_cast<std::chrono::nanoseconds>(end - begin).count() << "[ns]\n";

    std::cout << "Result: " << distance << ", " << distance_2 << '\n';

    return 0;
}
