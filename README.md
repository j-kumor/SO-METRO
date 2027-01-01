# Julia Kumor 160412 - Metro: symulacja (Systemy operacyjne, temat 11)

Symulacja stacji metra w C++ dla systemu Linux (serwer torus).

## Założenia tematu
- Pociągi jadą w kierunku A lub B; jest ich N, każdy ma P miejsc, w tym limit R rowerów.
- Trzy wejścia do pociągu: dwa dla bagażu podręcznego i jedno dla rowerów.
- Odjazd co T sekund.
- Pasażerowie kupują bilety w kasie; są też VIP-y oraz dzieci pod opieką dorosłych.
- Zawiadowca steruje stacją za pomocą dwóch sygnałów.

## Kompilacja i uruchomienie
```bash
make
./metro
make clean
```

## Aktualny stan
- [x] Wczytywanie i walidacja parametrów, obsługa błędów, log w `metro.log`
- [x] Pamięć dzielona i semafory, usuwanie zasobów
- [x] Kasa i pasażerowie (`fork`/`exec`, kolejka komunikatów)
- [x] Maszynista: trzy wejścia, limity P i R, odjazd co T
- [ ] VIP i dzieci z opiekunem
- [ ] Sygnały zawiadowcy
- [ ] Testy i raport

## Pliki
| Plik | Zawartość |
|---|---|
| `main.cpp` | zawiadowca (proces główny) |
| `common.hpp`, `common.cpp` | błędy, walidacja, logowanie |
| `ipc.hpp`, `ipc.cpp` | mechanizmy IPC |
| `kasa.cpp` | sprzedaż biletów |
| `pasazer.cpp` | proces pasażera |
| `maszynista.cpp` | odjazdy pociągów |
