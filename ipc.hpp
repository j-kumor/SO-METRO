#pragma once
// Stan stacji w pamieci dzielonej
struct Station {
    int N, P, R, T;
    int ticketsA, ticketsB;
};
enum { SEM_MUTEX, SEM_KASA, SEM_COUNT };
constexpr int KASA_LIMIT = 20;   // ile osob naraz czeka na bilet

extern int shmId, semId;

void ipcCreate();                // tylko zawiadowca
void ipcOpen();                  // procesy potomne
void ipcRemove();
Station *attach();
void semChange(int num, int delta);

// Kolejka komunikatow kasy
struct Msg {
    long mtype;   // 1 = prosba do kasy, PID pasazera = odpowiedz
    int pid;      // 0 = koniec pracy kasy
    int dir;      // 0 = kierunek A, 1 = kierunek B
};
extern int msgId;
void msgSend(const Msg &m);
Msg msgReceive(long type);
