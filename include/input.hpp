#pragma once
#include "arena.hpp"

#include <optional>
#include <string_view>
#include <cstdio>
#include <cstdlib>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <chrono>
#include <iostream>

namespace input {

struct File {
    int fd;
    explicit File(int fd) noexcept : fd(fd) {}
    ~File() { if (fd >= 0) ::close(fd); }

    File(const File&) = delete;
    File& operator=(const File&) = delete;
};

class FileReader {
    public:
        FileReader(arena::Arena &a, const char* path) {
            File file{::open(path, O_RDONLY)};
            if (file.fd < 0) { std::perror("Failed to open file"); std::exit(1); }

            struct stat st;
            int rc = fstat(file.fd, &st);
            if (rc < 0) { std::perror("Failed to get file statistics"); std::exit(1); }

            buffer = a.allocate<char>(st.st_size);
            std::size_t total{};
            std::size_t n = st.st_size;
            while (total < n) {
                ssize_t got = read(file.fd, buffer + total, n - total);
                if (got == -1) { std::perror("Failed to read the file"); std::exit(1); }
                if (got == 0) break;
                total += static_cast<std::size_t>(got);
            }
            end = buffer + total;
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
