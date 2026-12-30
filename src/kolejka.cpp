#include <cstdio>
#include <cerrno>
#include "kolejka.hpp"

int stworz_kolejke(key_t klucz) {

    int msqid = msgget(klucz, IPC_CREAT | IPC_EXCL | 0600);

    if(msqid == -1) {
        std::perror("Blad msgget (TWORZENIE KOLEJKI)");
        
        return -1;
    }

    return msqid;
}

int dolacz_kolejke(key_t klucz) {

    int msqid = msgget(klucz, 0600);

    if(msqid == -1) {
        std::perror("Blad msgget (DOLACZANIE KOLEJKI)");
        
        return -1;
    }

    return msqid;

}

int dodaj_do_kolejki(int msqid, const KomunikatT* komunikat, std::size_t rozmiar) {

    if(komunikat == nullptr) {
        errno = EINVAL;
        std::perror("Blad dodaj_do_kolejki(): wskaznik komunikat == nullptr");
        
        return -1;
    }

    while(msgsnd(msqid, komunikat, rozmiar, 0) == -1) {
        
        if(errno == EINTR) {
            continue;
        }

        std::perror("Blad msgsnd (DODANIE DO KOLEJKI)");
        
        return -1;
    }

    return 0;
}

int pobierz_z_kolejki(int msqid, KomunikatT* komunikat, long komunikat_typ, std::size_t rozmiar) {

    if(komunikat == nullptr) {
        errno = EINVAL;
        std::perror("Blad pobierz_z_kolejki(): wskaznik komunikat == nullptr");
        
        return -1;
    }

    while(msgrcv(msqid, komunikat, rozmiar, komunikat_typ, 0) == -1) {

        if(errno == EINTR) {
            continue;
        }
        
        std::perror("Blad msgrcv (POBRANIE Z KOLEJKI)");
        
        return -1;
    }

    return 0;
}

int usun_kolejke(int msqid) {

    if(msgctl(msqid, IPC_RMID, nullptr) == -1) {
        std::perror("Blad msgctl (USUWANIE KOLEJKI)");
        
        return -1;
    }

    return 0;
}
