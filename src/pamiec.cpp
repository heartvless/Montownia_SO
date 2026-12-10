#include <cstdlib>
#include <cstdio>
#include <cerrno>
#include "pamiec.hpp"

int utworz_pamiec(key_t klucz, std::size_t rozmiar) {

    int shmid = shmget(klucz, rozmiar, IPC_CREAT | IPC_EXCL | 0600);

    if (shmid == -1) {
        std::perror("Blad shmget (TWORZENIE PAMIECI WSPOLDZIELONEJ)");
        std::exit(EXIT_FAILURE);
    }

    return shmid;
}

int dolacz_pamiec(key_t klucz, std::size_t rozmiar) {

    int shmid = shmget(klucz, rozmiar, 0600);

    if(shmid == -1) {
        std::perror("Blad shmget (DOLACZANIE PAMIECI WSPOLDZIELONEJ)");
        std::exit(EXIT_FAILURE);
    }

    return shmid;
}

Magazyn* podepnij_pamiec(int shmid) {

    void* adres = shmat(shmid, nullptr, 0);

    if(adres == (void*)-1) {
        std::perror("Blad shmat (PODPINANIE PAMIECI WSPOLDZIELONEJ)");
        std::exit(EXIT_FAILURE);
    }

    return static_cast<Magazyn*>(adres);
}

void odlacz_i_usun_pamiec(Magazyn* wsk_mag, int shmid, bool czy_usunac) {

    if(wsk_mag == nullptr) {
        errno = EINVAL;
        std::perror("Blad odlacz_i_usun_pamiec(): wskaznik wsk_mag == nullptr");

    } else {

        if(shmdt(wsk_mag) == -1) {
        std::perror("Blad shmdt (ODPINANIE WSKAZNIKA PAMIECI WSPOLDZIELONEJ)");
        }

    }

    if(czy_usunac) {
        if(shmctl(shmid, IPC_RMID, nullptr) == -1) {
            std::perror("Blad shmctl (USUWANIE PAMIECI WSPOLDZIELONEJ - IPC_RMID)");
        }
    }
}
