#pragma once
#include "arena.hpp"

#include <iostream>
#include <fstream>
#include <filesystem>
#include <optional>
#include <string_view>

namespace input {

class FileReader {
    public:
        FileReader(arena::Arena &a, const char* path) {
            std::error_code ec;
            std::size_t n = std::filesystem::file_size(path, ec);
            if (ec) {
                std::cerr << ec.message() << '\n';
                std::exit(1);
            }
            buffer = a.allocate<char>(n);
            end = buffer + n;
            std::ifstream file(path);
            file.read(buffer, n);
            position = buffer;
        }

    std::optional<std::string_view> next_line() {
        if (position >= end) return std::nullopt;

        const char* p = position;
        while (p < end && *p != '\n') ++p;
        std::string_view line(position, p - position);
        position = (p != end) ? p + 1 : end;
        return line;
    }

    private:
    char* buffer = nullptr;
    const char* position = nullptr;
    const char* end = nullptr;
};

} // namespace input
