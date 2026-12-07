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

    odlacz_i_usun_pamiec(magazyn, shmid, false);

    return 0;
}