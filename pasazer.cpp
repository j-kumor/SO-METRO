// Pasazer: kupuje bilet w kasie i wsiada do pociagu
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

    bool bike = pid % 5 == 0;            // ok. 20% z rowerem
    Station *st = attach();
    if (bike && st->R == 0) {            // inaczej czekalby w nieskonczonosc
        logMsg(GREEN, "[Pasazer " + std::to_string(pid) + "] brak miejsc na rowery, rezygnuje");
        return 0;
    }
    enterDoor(bike);
    usleep(100000);                      // czas wsiadania
    semChange(SEM_MUTEX, -1);
    st->onboard++;
    if (bike) st->bikes++;
    semChange(SEM_MUTEX, 1);
    leaveDoor(bike);
    logMsg(GREEN, "[Pasazer " + std::to_string(pid) + "] wsiadl" + (bike ? " z rowerem" : ""));
}
