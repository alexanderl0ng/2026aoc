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

| Day | Part 1 | Part 2 | Time     |
|-----|:------:|:------:|:--------:|
|  1  | Done   | Done   |   35.8μs |
|  2  | Done   | Done   |   49.8μs |
|  3  | Done   | Done   | 2952.0μs |
|  4  | Done   | Done   |  343.9μs |
|  5  |        |        |          |
|  6  |        |        |          |
|  7  |        |        |          |
|  8  |        |        |          |
|  9  |        |        |          |
| 10  |        |        |          |
| 11  |        |        |          |
| 12  |        |        |          |

Times are measured using `chrono` in each individual file. Then using a bash script each file running each file 500 times, with 20 warmup runs.

