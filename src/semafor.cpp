#include <cstdlib>
#include <cstdio>
#include "semafor.hpp"

int utworz_semafory(key_t klucz, int sem_ilosc) {

    int semid = semget(klucz, sem_ilosc, IPC_CREAT | IPC_EXCL | 0600);

    if(semid == -1) {
        std::perror("Blad semget (TWORZENIE SEMAFOROW)");
        std::exit(EXIT_FAILURE);
    }

    return semid;
}

int dolacz_semafory(key_t klucz, int sem_ilosc) {

    int semid = semget(klucz, sem_ilosc, 0600);

    if(semid == -1) {
        std::perror("Blad semget (DOLACZANIE SEMAFOROW)");
        std::exit(EXIT_FAILURE);
    }

    return semid;
}

void ustaw_semafor(int semid, int sem_numer, int sem_wartosc) {

    if(semctl(semid, sem_numer, SETVAL, sem_wartosc) == -1) {
        std::perror("Blad semctl (USTAWIANIE SEMAFOROW - SETVAL)");
        std::exit(EXIT_FAILURE);
    }

}

void opusc_semafor(int semid, int sem_numer) {

    struct sembuf op;

    op.sem_num = sem_numer;
    op.sem_op = -1;
    op.sem_flg = 0;

    if(semop(semid, &op, 1) == -1) {
        std::perror("Blad semop (OPUSZCZANIE SEMAFOROW)");
        std::exit(EXIT_FAILURE);
    }

}

void podnies_semafor(int semid, int sem_numer) {

    struct sembuf op;

    op.sem_num = sem_numer;
    op.sem_op = 1;
    op.sem_flg = 0;

    if(semop(semid, &op, 1) == -1) {
        std::perror("Blad semop (PODNOSZENIE SEMAFOROW)");
        std::exit(EXIT_FAILURE);
    }
}

void usun_semafory(int semid) {

    if(semctl(semid, 0, IPC_RMID) == -1) {
        std::perror("Blad semctl (USUWANIE SEMAFOROW - IPC_RMID)");
    }

}