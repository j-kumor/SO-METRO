#pragma once
// Stan stacji w pamieci dzielonej
struct Station {
    int N, P, R, T;
    int ticketsA, ticketsB;
    int onboard = 0, bikes = 0;  // pasazerowie i rowery w biezacym pociagu
    int finished = 0;            // 1 = nie bedzie juz pasazerow
};
enum { SEM_MUTEX, SEM_KASA,
       SEM_SEATS, SEM_BIKES,     // wolne miejsca i miejsca na rowery
       SEM_DOOR, SEM_BIKE_DOOR,  // 2 wejscia zwykle i 1 rowerowe
       SEM_CLOSED,               // 0 = mozna wsiadac
       SEM_INSIDE,               // ile osob stoi w wejsciach
       SEM_COUNT };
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

// Wejscie do pociagu i opuszczenie wejscia
void enterDoor(bool bike);
void leaveDoor(bool bike);
// Maszynista: zamkniecie wejsc i podstawienie pustego skladu
void closeDoors();
void openTrain(int P, int R);
