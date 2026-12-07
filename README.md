# Advent of Code 2026 — C++

Completing the 2026 edition of Advent of Code using C++, and for the first time I am timing each day to see how fast I can make it.

## Requirements

To run the code, all you need is a C++23 compiler and Make.

## Building and running

```sh
make day1                      # release build -> release/day1
make debug-day1                # debug build   -> debug/day1
make run-day1                  # build + run with day1/input.txt
make clean
```

Puzzle inputs are not included.
Put your own input at `dayN/input.txt`.

## Utilities

- `arena.hpp`: my own [arena allocator](https://github.com/alexanderl0ng/arena-allocator)
- `input.hpp`: reads a file into arena memory and yields lines as `std::string_view`
- `types.hpp`: aliases for integers

## Progress

| Day | Part 1 | Part 2 | Time   |
|-----|:------:|:------:|:------:|
|  1  | Done   | Done   |  0.9ms |
|  2  | Done   | Done   | ~0.2ms |
|  3  | Done   | Done   | 22.8ms |
|  4  |        |        |        |
|  5  |        |        |        |
|  6  |        |        |        |
|  7  |        |        |        |
|  8  |        |        |        |
|  9  |        |        |        |
| 10  |        |        |        |
| 11  |        |        |        |
| 12  |        |        |        |

Times measured with hyperfine, minus process startup.

