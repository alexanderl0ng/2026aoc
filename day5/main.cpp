#include "arena.hpp"
#include "input.hpp"
#include "types.hpp"

#include <iostream>
#include <string_view>
#include <cctype>
#include <charconv>
#include <bitset>
#include <vector>
#include <chrono>

constexpr u32 MAX_VALUE = 9999;

u32 dec_to_oct(u32 n);
u32 num_to_num(u32 n, u32 from, u32 to);

enum class Operation : u8 {
    number,
    convert,
    octal,
    multiply,
    division,
    backspace,
};

struct Button {
    Operation op;
    u32 x;
    u32 y;

    u32 apply(u32 n) const {
        switch(op) {
            case Operation::number:     return n * 10 + x;
            case Operation::convert:    return num_to_num(n, x, y);
            case Operation::octal:      return dec_to_oct(n);
            case Operation::multiply:   return n * x;
            case Operation::division:   return n / x;
            case Operation::backspace:  return n / 10;
        }
        return 0;
    }
};

void recursion(const auto& vec, auto& seen, u32 num);
void functionFactory(std::vector<Button>& vec, std::string_view sv);

int main(int argc, char *argv[]) {
    std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();
    if (argc < 2) { std::cerr << "Usage: day4 <input>\n"; return 1; }

    arena::Arena a(1024 * 1024);
    input::FileReader file = input::FileReader(a, argv[1]);

    std::bitset<MAX_VALUE + 1> seen;
    std::vector<Button> vec;
    vec.reserve(10);

    while (auto line = file.next_line()) {
        
        std::size_t start;
        std::size_t end;
        for (std::size_t i = 0; i < line->size(); ++i) {
            if ((*line)[i] == '[') { start = i + 1; continue; }
            if ((*line)[i] != ']') continue; 

            end = i;
            std::string_view sv = (*line).substr(start, end - start);
            functionFactory(vec, sv);
        }
    }

    for (auto& b : vec) {
        u32 num{};
        num = b.apply(num);
        if (num == 0) continue;
        seen.set(num);
        recursion(vec, seen, num);
    }

    std::size_t total{};

    for (std::size_t i = 0; i < seen.size(); ++i) {
        if (seen.test(i)) total += i;
    }

    std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
    std::cout << "Time difference: " << std::chrono::duration_cast<std::chrono::nanoseconds>(end - begin).count() << "[ns]\n";

    std::cout << "Result: " << total << '\n';

    return 0;
}

void recursion(const auto& vec, auto& seen, u32 num) {
    for (auto& b : vec) {
        u32 num_2 = b.apply(num);
        if (num_2 == 0 || num_2 > MAX_VALUE) continue;
        if (seen.test(num_2)) continue;
        seen.set(num_2);
        recursion(vec, seen, num_2);
    }
}

void functionFactory(std::vector<Button>& vec, std::string_view sv) {
    if (std::isdigit(static_cast<u32>(sv.front()))) {
        std::string_view arrow{"->"};
        if (sv.contains(arrow)) {
            u32 x{};
            u32 y{};
            std::from_chars(sv.data(), sv.data() + sv.find(arrow), x);
            std::from_chars(sv.data() + sv.find(arrow) + 2, sv.data() + sv.size(), y);
            vec.push_back(Button{Operation::convert, x, y});
        } else { 
            u32 x{};
            std::from_chars(sv.data(), sv.data() + sv.size(), x);
            vec.push_back(Button{Operation::number, x, 0});
        }
    } else {
        if (sv.front() == 'o') vec.push_back(Button{Operation::octal, 0, 0});
        else if (sv.front() == 'b') vec.push_back(Button{Operation::backspace, 0, 0});
        else if (sv.front() == '*') {
            u32 x{};
            std::from_chars(sv.data() + 1, sv.data() + sv.size(), x);
            vec.push_back(Button{Operation::multiply, x, 0});
        }
        else if (sv.front() == '/') {
            u32 x{};
            std::from_chars(sv.data() + 1, sv.data() + sv.size(), x);
            vec.push_back(Button{Operation::division, x, 0});
        }
    }
}

u32 dec_to_oct(u32 n) {
    u32 remainder{};
    u32 loop{1};
    while (n != 0) {
        remainder += (n % 8) * loop;
        loop *= 10;
        n = n / 8;
    }
    return remainder;
}

u32 num_to_num(u32 n, u32 from, u32 to) {
    u32 remainder{};
    u32 loop{1};
    do {
        remainder += ((n % 10 == from) ? to : n % 10) * loop;
        loop *= 10;
        n = n / 10;
    } while (n != 0);

    return remainder;
}
