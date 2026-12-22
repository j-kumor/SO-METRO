#pragma once
#include <string>
// Wypisuje perror() i konczy proces, gdy ret == -1
int check(int ret, const char *what);
// Pyta do skutku o liczbe calkowita z zakresu <lo, hi>
int readInt(const char *prompt, int lo, int hi);
// Kolorowy komunikat na terminal i wpis do metro.log
void logMsg(const char *color, const std::string &text);
constexpr const char *GREEN = "\033[32m", *YELLOW = "\033[33m", *CYAN = "\033[36m";
