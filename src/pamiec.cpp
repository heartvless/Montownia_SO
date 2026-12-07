#include <cstdlib>
#include <cstdio>
#include "pamiec.hpp"

int utworz_pamiec(key_t klucz, std::size_t rozmiar) {

    int shmid = shmget(klucz, rozmiar, IPC_CREAT | IPC_EXCL | 0600);

    if (shmid == -1) {
        std::perror("Blad shmget (TWORZENIE)");
        std::exit(EXIT_FAILURE);
    }

    return shmid;
}

int dolacz_pamiec(key_t klucz, std::size_t rozmiar) {

    int shmid = shmget(klucz, rozmiar, 0600);

    if(shmid == -1) {
        std::perror("Blad shmget (DOLACZANIE)");
        std::exit(EXIT_FAILURE);
    }

    return shmid;
}

Magazyn* podepnij_pamiec(int shmid) {

    void* adres = shmat(shmid, NULL, 0);

    if(adres == (void*)-1) {
        std::perror("Blad shmat");
        std::exit(EXIT_FAILURE);
    }

    return static_cast<Magazyn*>(adres);
}

void odlacz_i_usun_pamiec(Magazyn* wsk_mag, int shmid, bool czy_usunac) {

    if(shmdt(wsk_mag) == -1) {
        std::perror("Blad shmdt");
    }

    if(czy_usunac) {
        if(shmctl(shmid, IPC_RMID, NULL) == -1) {
            std::perror("Blad shmctl (IPC_RMID)");
        }
    }
}
