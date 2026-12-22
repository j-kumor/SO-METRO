// Zawiadowca: proces glowny symulacji
#include "common.hpp"

int main() {
    int N = readInt("Liczba pociagow N", 1, 10);
    int P = readInt("Pojemnosc pociagu P", 1, 200);
    int R = readInt("Miejsca na rowery R", 0, P);
    int T = readInt("Odjazd co T sekund", 1, 60);
    logMsg(CYAN, "[Zawiadowca] N=" + std::to_string(N) + " P=" + std::to_string(P) +
                 " R=" + std::to_string(R) + " T=" + std::to_string(T));
}
