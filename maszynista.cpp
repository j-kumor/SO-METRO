// Maszynista: co T sekund odprawia pociag i podstawia nastepny
#include "common.hpp"
#include "ipc.hpp"
#include <unistd.h>

int main() {
    ipcOpen();
    Station *st = attach();
    int train = 1;
    openTrain(st->P, st->R);
    while (true) {
        sleep(st->T);                 // czekanie bierne
        closeDoors();
        int last = st->finished;
        if (st->onboard > 0) {
            logMsg(CYAN, "[Maszynista] pociag " + std::to_string(train) +
                         " odjezdza: pasazerow " + std::to_string(st->onboard) +
                         ", rowerow " + std::to_string(st->bikes));
            st->onboard = st->bikes = 0;
            train = train % st->N + 1;
        }
        if (last) break;
        openTrain(st->P, st->R);
    }
}
