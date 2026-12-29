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
