#include "ipc.hpp"
#include "common.hpp"
#include <cerrno>
#include <cstdio>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/sem.h>
#include <sys/shm.h>

int shmId = -1, semId = -1, msgId = -1;

static key_t key(char id) { return check(ftok(".", id), "ftok"); }

void ipcCreate() {
    // 0600: tylko wlasciciel; IPC_EXCL wykrywa pozostalosci po poprzednim uruchomieniu
    shmId = check(shmget(key('M'), sizeof(Station), IPC_CREAT | IPC_EXCL | 0600), "shmget");
    semId = check(semget(key('S'), SEM_COUNT, IPC_CREAT | IPC_EXCL | 0600), "semget");
    check(semctl(semId, SEM_MUTEX, SETVAL, 1), "semctl");
    check(semctl(semId, SEM_KASA, SETVAL, KASA_LIMIT), "semctl");
    check(semctl(semId, SEM_DOOR, SETVAL, 2), "semctl");
    check(semctl(semId, SEM_BIKE_DOOR, SETVAL, 1), "semctl");
    check(semctl(semId, SEM_CLOSED, SETVAL, 1), "semctl");
    check(semctl(semId, SEM_INSIDE, SETVAL, 0), "semctl");
    msgId = check(msgget(key('Q'), IPC_CREAT | IPC_EXCL | 0600), "msgget");
}

void ipcOpen() {
    shmId = check(shmget(key('M'), 0, 0), "shmget");
    semId = check(semget(key('S'), 0, 0), "semget");
    msgId = check(msgget(key('Q'), 0), "msgget");
}

void ipcRemove() {
    if (shmId != -1 && shmctl(shmId, IPC_RMID, nullptr) == -1) perror("shmctl");
    if (semId != -1 && semctl(semId, 0, IPC_RMID) == -1) perror("semctl");
    if (msgId != -1 && msgctl(msgId, IPC_RMID, nullptr) == -1) perror("msgctl");
    shmId = semId = msgId = -1;
}

Station *attach() {
    void *p = shmat(shmId, nullptr, 0);
    if (p == reinterpret_cast<void *>(-1)) check(-1, "shmat");
    return static_cast<Station *>(p);
}

void semChange(int num, int delta) {
    sembuf op{static_cast<unsigned short>(num), static_cast<short>(delta), SEM_UNDO};
    while (semop(semId, &op, 1) == -1)
        if (errno != EINTR) check(-1, "semop");
}

void msgSend(const Msg &m) {
    while (msgsnd(msgId, &m, sizeof(Msg) - sizeof(long), 0) == -1)
        if (errno != EINTR) check(-1, "msgsnd");
}

Msg msgReceive(long type) {
    Msg m{};
    while (msgrcv(msgId, &m, sizeof(Msg) - sizeof(long), type, 0) == -1)
        if (errno != EINTR) check(-1, "msgrcv");
    return m;
}

static void run(sembuf *ops, size_t n) {
    while (semop(semId, ops, n) == -1)
        if (errno != EINTR) check(-1, "semop");
}

void enterDoor(bool bike) {
    unsigned short door = bike ? SEM_BIKE_DOOR : SEM_DOOR;
    // Wszystko naraz: nikt nie trzyma wejscia, czekajac na miejsce
    sembuf ops[] = {{SEM_CLOSED, 0, 0}, {SEM_SEATS, -1, 0}, {door, -1, SEM_UNDO},
                    {SEM_INSIDE, 1, SEM_UNDO}, {SEM_BIKES, -1, 0}};
    run(ops, bike ? 5 : 4);
}

void leaveDoor(bool bike) {
    unsigned short door = bike ? SEM_BIKE_DOOR : SEM_DOOR;
    sembuf ops[] = {{door, 1, SEM_UNDO}, {SEM_INSIDE, -1, SEM_UNDO}};
    run(ops, 2);
}

void closeDoors() {
    sembuf close{SEM_CLOSED, 1, 0}, empty{SEM_INSIDE, 0, 0};
    run(&close, 1);
    run(&empty, 1);   // czekamy, az wejscia beda puste
}

void openTrain(int P, int R) {
    check(semctl(semId, SEM_SEATS, SETVAL, P), "semctl");
    check(semctl(semId, SEM_BIKES, SETVAL, R), "semctl");
    check(semctl(semId, SEM_CLOSED, SETVAL, 0), "semctl");
}
