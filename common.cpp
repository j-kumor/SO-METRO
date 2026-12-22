#include "common.hpp"
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <fcntl.h>
#include <unistd.h>

int check(int ret, const char *what) {
    if (ret == -1) { perror(what); exit(EXIT_FAILURE); }
    return ret;
}

int readInt(const char *prompt, int lo, int hi) {
    std::string line;
    while (true) {
        std::cout << prompt << " [" << lo << "-" << hi << "]: " << std::flush;
        if (!std::getline(std::cin, line)) {
            std::cerr << "\nBrak danych wejsciowych.\n";
            exit(EXIT_FAILURE);
        }
        char *end = nullptr;
        errno = 0;
        long v = strtol(line.c_str(), &end, 10);
        if (!line.empty() && *end == '\0' && errno == 0 && v >= lo && v <= hi)
            return static_cast<int>(v);
        std::cout << "Niepoprawna wartosc, sprobuj ponownie.\n";
    }
}

void logMsg(const char *color, const std::string &text) {
    std::string screen = color + text + "\033[0m\n", file = text + "\n";
    if (write(STDOUT_FILENO, screen.data(), screen.size()) == -1) perror("write");
    // O_APPEND: wpisy roznych procesow nie nadpisuja sie
    int fd = check(open("metro.log", O_WRONLY | O_CREAT | O_APPEND, 0600), "open");
    check(write(fd, file.data(), file.size()), "write");
    check(close(fd), "close");
}
