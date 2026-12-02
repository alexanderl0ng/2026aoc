#include "arena.hpp"
#include "input.hpp"
#include "types.hpp"

#include <limits>
#include <iostream>
#include <utility>
#include <algorithm>

int main(int argc, char *argv[]) {
    if (argc < 2) { std::cerr << "Usage: day1 <input>\n"; return 1; }

    using Count = u16;
    using Key   = u16;

    constexpr Count MAX  = std::numeric_limits<Count>::max();
    constexpr u32   KEYS = static_cast<u32>(std::numeric_limits<Key>::max()) + 1;

    arena::Arena a(1024 * 1024);
    input::FileReader file = input::FileReader(a, argv[1]);

    Count* counts = a.allocate<Count>(KEYS);
    std::fill(counts, counts + KEYS, 0);

    std::pair<Key, Count> first{}, second{}, third{};
    std::pair<Key, Count> last{0, MAX}, second_last{0, MAX}, third_last{0, MAX};

    u32 max_key{};
    while (auto line = file.next_line()) {
        Key value{};
        for (char c : *line) value = value * 10 + (c - '0');
        ++counts[value];
        if (value > max_key) max_key = value;
    }

    for (u32 i = 0; i <= max_key; ++i) {
        Count value = counts[i];
        if (value == 0) continue;

        if (value > first.second) {
            third = second;
            second = first;
            first = {static_cast<Key>(i), value};
        } else if (value > second.second) {
            third = second;
            second = {static_cast<Key>(i), value};
        } else if (value > third.second) {
            third = {static_cast<Key>(i), value};
        }

        if (value < last.second) {
            third_last = second_last;
            second_last = last;
            last = {static_cast<Key>(i), value};
        } else if (value < second_last.second) {
            third_last = second_last;
            second_last = {static_cast<Key>(i), value};
        } else if (value < third_last.second) {
            third_last = {static_cast<Key>(i), value};
        }
    }

    std::cout << "Result: " << static_cast<u64>(first.first) * second.first * third.first << ", " << static_cast<u64>(last.first) * second_last.first * third_last.first << '\n';

    return 0;
}
