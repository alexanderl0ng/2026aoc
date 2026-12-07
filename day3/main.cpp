#include "arena.hpp"
#include "input.hpp"
#include "types.hpp"

#include <iostream>
#include <unordered_set>
#include <vector>
#include <limits>

int main(int argc, char *argv[]) {
    if (argc < 2) { std::cerr << "Usage: day3 <input>\n"; return 1; }

    arena::Arena a(1024 * 1024 * 1024);
    input::FileReader file = input::FileReader(a, argv[1]);
    arena::ArenaAllocator<u64> alloc(&a);

    std::unordered_set<u64,
        std::hash<u64>,
        std::equal_to<u64>,
        arena::ArenaAllocator<u64>
    > needed_coords(0, alloc);
    std::vector<u16> vec{};
    vec.reserve(std::numeric_limits<u8>::max() + 1);

    u8 row{};
    u64 squares{};
    std::size_t vec_size{};

    while (auto line = file.next_line()) {
        u8 col{};
        for (char c : *line) {
            if (c == '#') vec.push_back((col << 8) | row);
            ++col;
        }

        for (std::size_t i = 0; i < vec.size(); ++i) {
            u8 ax = vec[i] >> 8;
            u8 ay = vec[i] & 255;
            for (std::size_t j = (vec_size - 1) + i + 1; j < vec.size(); j++) {
                u8 bx = vec[j] >> 8;
                u8 by = vec[j] & 255;
                if (ax >= bx) continue;

                u64 coords = (vec[i] << 16) | vec[j];
                if (needed_coords.erase(coords)) { ++squares; }

                u8 diff_h = bx - ax;
                u8 diff_v = by - ay;

                u64 potential_coords = (((ax - diff_v) << 8) | ay + diff_h) << 16 | (((bx - diff_v) << 8) | by + diff_h);
                needed_coords.insert(potential_coords);
            }
            if (vec_size > 1) --vec_size;

        }
        ++row;
        vec_size = vec.size();
    }

    std::cout << "Result: " << squares << '\n';

    return 0;
}
