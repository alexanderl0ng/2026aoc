#include "arena.hpp"
#include "input.hpp"
#include "types.hpp"

#include <iostream>
#include <unordered_map>

int main(int argc, char *argv[]) {
    if (argc < 2) { std::cerr << "Usage: day2 <input>\n"; return 1; }

    arena::Arena a(1024 * 1024);
    input::FileReader file = input::FileReader(a, argv[1]);

    std::unordered_map<char, u8> m{{'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};
    u16 distance{};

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
        }
    }

    std::cout << "Result: " << distance << '\n';

    return 0;
}
