// Zawiadowca: proces glowny symulacji
#include "common.hpp"
#include "ipc.hpp"
#include <cstdlib>
#include <sys/shm.h>

int main() {
    int N = readInt("Liczba pociagow N", 1, 10);
    int P = readInt("Pojemnosc pociagu P", 1, 200);
    int R = readInt("Miejsca na rowery R", 0, P);
    int T = readInt("Odjazd co T sekund", 1, 60);

    atexit(ipcRemove);   // sprzatanie takze po bledzie
    ipcCreate();
    Station *st = attach();
    *st = {N, P, R, T, 0, 0};
    logMsg(CYAN, "[Zawiadowca] N=" + std::to_string(N) + " P=" + std::to_string(P) +
                 " R=" + std::to_string(R) + " T=" + std::to_string(T));
    check(shmdt(st), "shmdt");
}
