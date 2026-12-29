// Kasa: sprzedaje bilety i rejestruje pasazerow
#include "common.hpp"
#include "ipc.hpp"

int main() {
    ipcOpen();
    Station *st = attach();
    while (true) {
        Msg m = msgReceive(1);           // czekanie bierne
        if (m.pid == 0) break;
        semChange(SEM_MUTEX, -1);
        (m.dir == 0 ? st->ticketsA : st->ticketsB)++;
        semChange(SEM_MUTEX, 1);
        logMsg(YELLOW, "[Kasa] bilet dla " + std::to_string(m.pid) +
                       ", kierunek " + (m.dir ? "B" : "A"));
        msgSend({m.pid, m.pid, m.dir});
    }
}
