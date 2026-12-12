#include "arena.hpp"
#include "input.hpp"
#include "types.hpp"

#include <iostream>
#include <vector>
#include <bitset>

int main(int argc, char *argv[]) {
    std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();

    if (argc < 2) { std::cerr << "Usage: day3 <input>\n"; return 1; }

    arena::Arena a(1024 * 1024 * 1024);
    input::FileReader file = input::FileReader(a, argv[1]);

    std::bitset<(std::numeric_limits<u8>::max() + 1) * (std::numeric_limits<u8>::max() + 1)> coords;
    std::vector<u16> vec{};

    u8 max_col{};
    u8 row{};
    u64 squares{};

    while (auto line = file.next_line()) {
        u8 col{};
        for (char c : *line) {
            if (c == '#') {
                u16 coord = static_cast<u16>((col << 8) | row);
                vec.push_back(coord);
                coords.set(coord);
            }
            ++col;
        }
        if (col > max_col) max_col = col;
        ++row;
    }

    auto is_tree = [&](const i16 x, const i16 y) {
        return x >= 0 && x < max_col && y >= 0 && y < row && coords.test((x << 8) | y);
    };

    for (std::size_t i = 0; i < vec.size(); ++i) {
        const i16 ax = vec[i] >> 8;
        const i16 ay = vec[i] & 255;
        for (std::size_t j = i + 1; j < vec.size(); ++j) {
            const i16 bx = vec[j] >> 8;
            const i16 by = vec[j] & 255;

            const i16 diff_x = -(by - ay);
            const i16 diff_y = bx - ax;

            if (is_tree(ax - diff_x, ay - diff_y) && is_tree(bx - diff_x, by - diff_y)) ++squares;
            if (is_tree(ax + diff_x, ay + diff_y) && is_tree(bx + diff_x, by + diff_y)) ++squares;
        }
    }

    std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
    std::cout << "Time difference: " << std::chrono::duration_cast<std::chrono::nanoseconds>(end - begin).count() << "[ns]\n";

    std::cout << "Result: " << squares / 4 << '\n';

    return 0;
}
