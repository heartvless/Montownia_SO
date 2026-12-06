#include <cstdlib>
#include <cstdio>
#include <cerrno>
#include "kolejka.hpp"

int stworz_kolejke(key_t klucz) {

    int msgid = msgget(klucz, IPC_CREAT | IPC_EXCL | 0600);

    if(msgid == -1) {
        perror("Blad msgget (TWORZENIE KOLEJKI)");
        exit(EXIT_FAILURE);
    }

    return msgid;
}

int dolacz_kolejke(key_t klucz) {

    int msgid = msgget(klucz, 0600);

    if(msgid == -1) {
        perror("Blad msgget (DOLACZANIE KOLEJKI)");
        exit(EXIT_FAILURE);
    }

    return msgid;

}

int dodaj_do_kolejki(int msqid, const KomunikatT* komunikat, std::size_t rozmiar) {

    if(komunikat == nullptr) {
        errno = EINVAL;
        perror("Blad dodaj_do_kolejki(): strktura komunikat == nullptr");
        exit(EXIT_FAILURE);
    }

    if(msgsnd(msqid, komunikat, rozmiar, 0) == -1) {
        perror("Blad msgsnd (DODANIE DO KOLEJKI)");
        exit(EXIT_FAILURE);
    }

    return 0;
}

int pobierz_z_kolejki(int msqid, KomunikatT* komunikat, long msgtyp, std::size_t rozmiar) {

    if(komunikat == nullptr) {
        errno = EINVAL;
        perror("Blad pobierz_z_kolejki(): struktura komunikat == nullptr");
        exit(EXIT_FAILURE);
    }

    if(msgrcv(msqid, komunikat, rozmiar, msgtyp, 0) == -1) {
        perror("Blad msgrcv (POBRANIE Z KOLEJKI)");
        exit(EXIT_FAILURE);
    }

    return 0;
}

int usun_kolejke(int msqid) {

    if(msgctl(msqid, IPC_RMID, nullptr) == -1) {
        perror("Blad msgctl (USUWANIE KOLEJKI)");
        exit(EXIT_FAILURE);
    }

    return 0;
}
