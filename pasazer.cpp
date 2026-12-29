// Pasazer: kupuje bilet w kasie
#include "common.hpp"
#include "ipc.hpp"
#include <unistd.h>

int main() {
    ipcOpen();
    int pid = getpid();
    semChange(SEM_KASA, -1);             // ochrona przed zapchaniem kolejki
    msgSend({1, pid, pid % 2});
    Msg ticket = msgReceive(pid);
    semChange(SEM_KASA, 1);
    logMsg(GREEN, "[Pasazer " + std::to_string(pid) + "] mam bilet na " +
                  (ticket.dir ? "B" : "A"));
}
