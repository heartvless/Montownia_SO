#pragma once
#include <cstddef>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>

/**
 * @brief Struktura segmentu pamięci dzielonej reprezentująca stan magazynu
 */
struct Magazyn {

    int liczba_czesci; /**< Liczba części przechowywana w segmencie pamięci dzielonej */
    bool czy_gotowe; /**< Flaga informująca o gotowości lub stanie magazynu */

};



/**
 * @brief Tworzy nowy segment pamięci dzielonej na podstawie podanego klucza
 * @param klucz typ: key_t | Klucz IPC wygenerowany przez ftok
 * @param rozmiar typ: size_t | Rozmiar segmentu pamięci dzielonej - domyślnie rozmiar struktury Magazyn (w bajtach)
 * @return shmid typ: int | Identyfikator utworzonego segmentu pamięci dzielonej, a gdy shmid == -1, funkcja wywołuje exit(EXIT_FAILURE)
 */
int utworz_pamiec(key_t klucz, std::size_t rozmiar = sizeof(Magazyn));



/**
 * @brief Dołącza do istniejącego segmentu pamięci dzielonej o podanym kluczu
 * @param klucz typ: key_t | Klucz IPC wygenerowany przez ftok
 * @param rozmiar typ: size_t | Rozmiar segmentu pamięci dzielonej - domyślnie rozmiar struktury Magazyn (w bajtach)
 * @return shmid typ: int | Identyfikator segmentu pamięci dzielonej, a gdy shmid == -1, funkcja wywołuje exit(EXIT_FAILURE)
 */
int dolacz_pamiec(key_t klucz, std::size_t rozmiar = sizeof(Magazyn));



/**
 * @brief Podpina segment pamięci dzielonej pod wskaźnik typu Magazyn*
 * @param shmid typ: int | Identyfikator segmentu pamięci dzielonej z shmget
 * @return adres typ: Magazyn* | Wskaźnik na podpięty segment pamięci dzielonej, a gdy adres == (void*)-1, funkcja wywołuje exit(EXIT_FAILURE)
 */
Magazyn* podepnij_pamiec(int shmid);



/**
 * @brief Odłącza wskaźnik od pamięci dzielonej i opcjonalnie usuwa segment z jądra
 * @param wsk_mag typ: Magazyn* | Wskaźnik na podpięty segment pamięci dzielonej
 * @param shmid typ: int | Identyfikator segmentu pamięci dzielonej
 * @param czy_usunac typ: bool | Określa, czy usunąć segment pamięci dzielonej przez IPC_RMID
 * @return void | Gdy wywołanie shmdt() lub shmctl() == -1, funkcja wypisuje błąd przez perror(), a gdy wsk_mag == nullptr, funkcja ustawia EINVAL i wypisuje błąd przez perror()
 */
void odlacz_i_usun_pamiec(Magazyn* wsk_mag, int shmid, bool czy_usunac);
