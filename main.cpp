// Zawiadowca: proces glowny symulacji
#include "common.hpp"
#include "ipc.hpp"
#include <cerrno>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <set>
#include <sys/shm.h>
#include <sys/wait.h>
#include <unistd.h>

static volatile sig_atomic_t stop = 0;
static void onStop(int) { stop = 1; }

static pid_t spawn(const char *path) {
    pid_t pid = fork();
    if (pid == -1) { perror("fork"); stop = 1; }
    if (pid == 0) {
        execl(path, path, static_cast<char *>(nullptr));
        perror("execl");
        _exit(EXIT_FAILURE);             // bez atexit: nie usuwamy IPC rodzica
    }
    return pid;
}

int main() {
    int N = readInt("Liczba pociagow N", 1, 10);
    int P = readInt("Pojemnosc pociagu P", 1, 200);
    int R = readInt("Miejsca na rowery R", 0, P);
    int T = readInt("Odjazd co T sekund", 1, 60);
    int count = readInt("Liczba pasazerow", 1, 500);

    struct sigaction sa {};
    sa.sa_handler = onStop;              // bez SA_RESTART: przerywa wait()
    check(sigaction(SIGINT, &sa, nullptr), "sigaction");
    check(sigaction(SIGTERM, &sa, nullptr), "sigaction");

    atexit(ipcRemove);
    ipcCreate();
    Station *st = attach();
    *st = {N, P, R, T, 0, 0};

    pid_t kasa = spawn("./kasa");
    pid_t driver = spawn("./maszynista");
    std::set<pid_t> passengers;
    for (int i = 0; i < count && !stop; i++) {
        pid_t pid = spawn("./pasazer");
        if (pid > 0) passengers.insert(pid);
    }

    while (!passengers.empty()) {
        if (stop)
            for (pid_t p : passengers) kill(p, SIGTERM);
        pid_t done = wait(nullptr);
        if (done == -1) {
            if (errno == EINTR) continue;
            perror("wait");
            break;
        }
        if (done == kasa) { kasa = -1; stop = 1; }
        if (done == driver) { driver = -1; stop = 1; }
        passengers.erase(done);
    }

    if (driver > 0) {
        if (stop) kill(driver, SIGTERM);
        else {                            // maszynista odprawi ostatni pociag
            semChange(SEM_MUTEX, -1);
            st->finished = 1;
            semChange(SEM_MUTEX, 1);
        }
        while (waitpid(driver, nullptr, 0) == -1 && errno == EINTR) {}
    }

    if (kasa > 0) {
        if (stop) kill(kasa, SIGTERM);
        else msgSend({1, 0, 0});
        while (waitpid(kasa, nullptr, 0) == -1 && errno == EINTR) {}
    }
    logMsg(CYAN, "[Zawiadowca] koniec, bilety A=" + std::to_string(st->ticketsA) +
                 " B=" + std::to_string(st->ticketsB));
    check(shmdt(st), "shmdt");
}
