/*
#include <iostream>
#include "pamiec.hpp"
#include "semafor.hpp"
#include "klucz.hpp"

int main() {

    key_t klucz = stworz_klucz(".", 'M');

    int shmid = dolacz_pamiec(klucz, sizeof(Magazyn));
    Magazyn* magazyn = podepnij_pamiec(shmid);

    key_t sem_klucz = stworz_klucz(".", 'S');
    int semid = dolacz_semafory(sem_klucz, 1);

    for(int i = 0; i < 100000; i++) {
        opusc_semafor(semid, 0);
        magazyn->liczba_czesci++;
        podnies_semafor(semid, 0);
    }

    odlacz_pamiec(magazyn);

    return 0;
}
*/

#include <cstdio>

#include "klucz.hpp"
#include "kolejka.hpp"
#include "pamiec.hpp"
#include "semafor.hpp"

int main(int argc, char* argv[]) {
    const char* sciezka = (argc > 1) ? argv[1] : ".";
    const char znak = (argc > 2 && argv[2][0] != '\0') ? argv[2][0] : 'A';

    key_t klucz = stworz_klucz(sciezka, znak);
    if (klucz == static_cast<key_t>(-1)) return 1;

    int msqid = dolacz_kolejke(klucz);
    if (msqid == -1) return 1;

    int shmid = dolacz_pamiec(klucz, sizeof(Magazyn));
    if (shmid == -1) return 1;

    Magazyn* mag = podepnij_pamiec(shmid);
    if (mag == nullptr) return 1;

    int semid = dolacz_semafory(klucz, 1);
    if (semid == -1) {
        odlacz_pamiec(mag);
        return 1;
    }

    if (opusc_semafor(semid, 0) == -1) {
        odlacz_pamiec(mag);
        return 1;
    }

    KomunikatT msg{};
    msg.komunikat_typ = 1;
    msg.stanowisko_numer = 1;
    msg.masa = mag->liczba_czesci;

    int rc = 0;
    if (dodaj_do_kolejki(msqid, &msg) == -1) {
        rc = 1;
    }

    odlacz_pamiec(mag);
    return rc;
}
