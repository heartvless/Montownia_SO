#pragma once
#include <cstddef>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>

struct Magazyn {

    int liczba_czesci;
    bool czy_gotowe;

};

//tworzy pamiec, przyjmuje: key_t (jako klucz z ftok()), size_t (jako rozmiar z sizeof()) | zwraca: shmid int
int utworz_pamiec(key_t klucz, std::size_t rozmiar = sizeof(Magazyn));

//dolacza pamiec, przyjmuje: key_t (jako klucz z ftok()), size_t (jako rozmiar z sizeof()) | zwraca: shmid int
int dolacz_pamiec(key_t klucz, std::size_t rozmiar = sizeof(Magazyn));

//podpina pamiec pod wskaznik, przyjmuje: int (jako shmid - shared memory id z funkcji shmget()) | zwraca: wskaźnik Magazyn*
Magazyn* podepnij_pamiec(int shmid);

//odlacza wskaznik oraz usuwa zarezerwowana wczesiej pamiec, przyjmuje: Magazyn* (jako wskaznik do miejsca w pamieci), int (jako shmid), bool (czy usunac)
void odlacz_i_usun_pamiec(Magazyn* wsk_mag, int shmid, bool czy_usunac);
