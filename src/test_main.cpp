/*
#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <unistd.h>
#include <sys/wait.h>
#include "pamiec.hpp"
#include "semafor.hpp"
#include "klucz.hpp"

int main() {

    key_t klucz = stworz_klucz(".", 'M');
    int shmid = utworz_pamiec(klucz, sizeof(Magazyn));
    Magazyn* magazyn = podepnij_pamiec(shmid);

    magazyn->liczba_czesci = 0;
    magazyn->czy_gotowe = false;

    key_t sem_klucz = stworz_klucz(".", 'S');
    int semid = utworz_semafory(sem_klucz, 1);
    ustaw_semafor(semid, 0, 1);

    std::cout << "[RODZIC] Start - Liczba czesci: " << magazyn->liczba_czesci << std::endl;

    pid_t pid = fork();

    if(pid == -1) {
        perror("Blad fork");
        odlacz_pamiec(magazyn);
        usun_pamiec(shmid);
        usun_semafory(semid);
        exit(EXIT_FAILURE);
    }

    if(pid == 0) {

        execl("./potomek", "potomek", NULL);
        perror("Blad execl");
        exit(EXIT_FAILURE);
    }

    for(int i = 0; i < 100000; i++) {
        opusc_semafor(semid, 0);
        magazyn->liczba_czesci++;
        podnies_semafor(semid, 0);
    }

    wait(NULL);

    std::cout << "[RODZIC] Po pracy dziecka. Liczba czesci: " << magazyn->liczba_czesci << std::endl << "[RODZIC] Czy gotowe: " << magazyn->czy_gotowe << std::endl;
    
    odlacz_pamiec(magazyn);
    usun_pamiec(shmid);
    usun_semafory(semid);

    return 0;
}
*/

#include <cstdio>
#include <cstdlib>
#include <sys/wait.h>
#include <unistd.h>

#include "klucz.hpp"
#include "kolejka.hpp"
#include "pamiec.hpp"
#include "semafor.hpp"

namespace {
void posprzatac(Magazyn* mag, int shmid, int semid, int msqid) {
    if (mag != nullptr) odlacz_pamiec(mag);
    if (shmid != -1)   usun_pamiec(shmid);
    if (semid != -1)   usun_semafory(semid);
    if (msqid != -1)   usun_kolejke(msqid);
}
} // namespace

int main() {
    const char* sciezka = ".";
    const char znak = 'A';

    int msqid = -1;
    int shmid = -1;
    int semid = -1;
    Magazyn* mag = nullptr;

    key_t klucz = stworz_klucz(sciezka, znak);
    if (klucz == static_cast<key_t>(-1)) return 1;

    msqid = stworz_kolejke(klucz);
    if (msqid == -1) {
        posprzatac(mag, shmid, semid, msqid);
        return 1;
    }

    shmid = utworz_pamiec(klucz, sizeof(Magazyn));
    if (shmid == -1) {
        posprzatac(mag, shmid, semid, msqid);
        return 1;
    }

    mag = podepnij_pamiec(shmid);
    if (mag == nullptr) {
        posprzatac(mag, shmid, semid, msqid);
        return 1;
    }

    semid = utworz_semafory(klucz, 1);
    if (semid == -1) {
        posprzatac(mag, shmid, semid, msqid);
        return 1;
    }

    if (ustaw_semafor(semid, 0, 0) == -1) {
        posprzatac(mag, shmid, semid, msqid);
        return 1;
    }

    mag->liczba_czesci = 0;
    mag->czy_gotowe = false;

    pid_t pid = fork();
    if (pid == -1) {
        std::perror("fork");
        posprzatac(mag, shmid, semid, msqid);
        return 1;
    }

    if (pid == 0) {
        execl("./potomek", "potomek", sciezka, "A", nullptr);
        std::perror("execl");
        _exit(127);
    }

    mag->liczba_czesci = 42;
    mag->czy_gotowe = true;
    if (podnies_semafor(semid, 0) == -1) {
        posprzatac(mag, shmid, semid, msqid);
        return 1;
    }

    KomunikatT msg{};
    if (pobierz_z_kolejki(msqid, &msg, 1) == -1) {
        posprzatac(mag, shmid, semid, msqid);
        return 1;
    }

    std::printf("Rodzic odebral: typ=%ld, stan=%d, masa=%d, mag=%d\n",
                msg.komunikat_typ, msg.stanowisko_numer, msg.masa, mag->liczba_czesci);

    int status = 0;
    if (waitpid(pid, &status, 0) == -1) {
        std::perror("waitpid");
    } else {
        std::printf("Potomek zakonczyl z kodem: %d\n", WIFEXITED(status) ? WEXITSTATUS(status) : -1);
    }

    posprzatac(mag, shmid, semid, msqid);
    return 0;
}

