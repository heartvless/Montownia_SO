#include <cstdlib>
#include <cstdio>
#include <cerrno>
#include "kolejka.hpp"

int stworz_kolejke(key_t klucz) {

    int msqid = msgget(klucz, IPC_CREAT | IPC_EXCL | 0600);

    if(msqid == -1) {
        std::perror("Blad msgget (TWORZENIE KOLEJKI)");
        std::exit(EXIT_FAILURE);
    }

    return msqid;
}

int dolacz_kolejke(key_t klucz) {

    int msqid = msgget(klucz, 0600);

    if(msqid == -1) {
        std::perror("Blad msgget (DOLACZANIE KOLEJKI)");
        std::exit(EXIT_FAILURE);
    }

    return msqid;

}

int dodaj_do_kolejki(int msqid, const KomunikatT* komunikat, std::size_t rozmiar) {

    if(komunikat == nullptr) {
        errno = EINVAL;
        std::perror("Blad dodaj_do_kolejki(): struktura komunikat == nullptr");
        std::exit(EXIT_FAILURE);
    }

    if(msgsnd(msqid, komunikat, rozmiar, 0) == -1) {
        std::perror("Blad msgsnd (DODANIE DO KOLEJKI)");
        std::exit(EXIT_FAILURE);
    }

    return 0;
}

int pobierz_z_kolejki(int msqid, KomunikatT* komunikat, long komunikat_typ, std::size_t rozmiar) {

    if(komunikat == nullptr) {
        errno = EINVAL;
        std::perror("Blad pobierz_z_kolejki(): struktura komunikat == nullptr");
        std::exit(EXIT_FAILURE);
    }

    if(msgrcv(msqid, komunikat, rozmiar, komunikat_typ, 0) == -1) {
        std::perror("Blad msgrcv (POBRANIE Z KOLEJKI)");
        std::exit(EXIT_FAILURE);
    }

    return 0;
}

int usun_kolejke(int msqid) {

    if(msgctl(msqid, IPC_RMID, nullptr) == -1) {
        std::perror("Blad msgctl (USUWANIE KOLEJKI)");
        std::exit(EXIT_FAILURE);
    }

    return 0;
}
