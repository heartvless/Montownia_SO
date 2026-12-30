#pragma once
#include <cstddef>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include "pamiec.hpp"

const std::size_t MAX_POJEMNOSC_TASMY = 256; /**< Górny limit tablicy produktóww pamięci dzielonej */

/**
 * @brief Struktura pojedynczego gotowego produktu znajdującego się na taśmie
 */
struct ProduktTasmy {

        int stanowisko; /**< Numer stanowiska montażowego (1 - S1, 2 - S2) */
        int masa; /**< Masa produktu */
        int id_produktu; /**< Identyfikator produktu */

};



/**
 * @brief Struktura segmentu pamięci dzielonej reprezentująca taśmę FIFO
 */
struct Tasma {

    ProduktTasmy produkty[MAX_POJEMNOSC_TASMY]; /**< Tablica produktów znajdujących się na taśmie (bufor kołowy) */
    std::size_t indeks_wyjscia; /**< Indeks najstarszego produktu do zdjęcia przez ciężarówkę */
    std::size_t indeks_wejscia; /**< Indeks kolejnego wolnego miejsca do odłożenia produktu */
    int sztuki; /**< Aktualna liczba sztuk znajdujących się na taśmie */
    int masa_aktualna; /**< Aktualna suma mas produktów na taśmie */
    int limit_sztuk_K; /**< Maksymalna liczba sztuk na taśmie (Limit K) */
    int limit_masy_M; /**< Maksymalna masa na taśmie (Limit M, warunek 8K > M) */
    bool czy_koniec_montowni; /**< Flaga zatrzymania pracy montowni */

};



/**
 * @brief Tworzy nowy segment pamięci dzielonej dla taśmy na podstawie podanego klucza
 * @param klucz typ: key_t | Klucz IPC wygenerowany przez ftok
 * @param rozmiar typ: size_t | Rozmiar segmentu pamięci dzielonej - domyślnie rozmiar struktury Tasma (w bajtach)
 * @return shmid typ: int | Identyfikator utworzonego segmentu pamięci dzielonej, a gdy shmid == -1, funkcja zwraca -1
 */
int utworz_pamiec_tasmy(key_t klucz, std::size_t rozmiar = sizeof(Tasma));



/**
 * @brief Dołącza do istniejącego segmentu pamięci dzielonej taśmy o podanym kluczu
 * @param klucz typ: key_t | Klucz IPC wygenerowany przez ftok
 * @param rozmiar typ: size_t | Rozmiar segmentu pamięci dzielonej - domyślnie rozmiar struktury Tasma (w bajtach)
 * @return shmid typ: int | Identyfikator segmentu pamięci dzielonej, a gdy shmid == -1, funkcja zwraca -1
 */
int dolacz_pamiec_tasmy(key_t klucz, std::size_t rozmiar = sizeof(Tasma));



/**
 * @brief Podpina segment pamięci dzielonej pod wskaźnik typu Tasma*
 * @param shmid typ: int | Identyfikator segmentu pamięci dzielonej z shmget
 * @return adres typ: Tasma* | Wskaźnik na podpięty segment pamięci dzielonej, a gdy adres == (void*)-1, funkcja zwraca nullptr
 */
Tasma* podepnij_pamiec_tasmy(int shmid);



/**
 * @brief Odłącza wskaźnik od pamięci dzielonej taśmy
 * @param wsk_tasma typ: Tasma* | Wskaźnik na podpięty segment pamięci dzielonej
 * @return int | Kod wyniku odpinania segmentu (0 - sukces, -1 - gdy shmdt() == -1 lub gdy wsk_tasma == nullptr z dodatkowo ustawionym errno = EINVAL)
 */
int odlacz_pamiec_tasmy(Tasma* wsk_tasma);



/**
 * @brief Usuwa segment pamięci dzielonej taśmy z jądra
 * @param shmid typ: int | Identyfikator segmentu pamięci dzielonej
 * @return int | Kod wyniku usuwania segmentu (0 - sukces, -1 - gdy shmctl() == -1)
 */
int usun_pamiec_tasmy(int shmid);



/**
 * @brief Inicjalizuje strukturę taśmy FIFO oraz weryfikuje limity K i M
 * @param tasma typ: Tasma* | Wskaźnik na strukturę taśmy w pamięci dzielonej
 * @param limit_K typ: int | Maksymalna liczba sztuk na taśmie (Limit K)
 * @param limit_M typ: int | Maksymalna masa na taśmie (Limit M, musi spełniać warunek 8K > M)
 * @return int | Kod wyniku inicjalizacji (0 - sukces, -1 - gdy inicjalizacja się nie powiedzie z dodatkowo ustawionym errno = EINVAL)
 */
int inicjalizuj_tasme(Tasma* tasma, int limit_K, int limit_M);



/**
 * @brief Odkłada gotowy produkt na taśmę w kolejności FIFO z kontrolą limitów K i M
 * @param tasma typ: Tasma* | Wskaźnik na strukturę taśmy w pamięci dzielonej
 * @param produkt typ: ProduktTasmy | Struktura produktu odkładanego na taśmę
 * @return int | Kod wyniku dodania produktu (0 - sukces, -1 - błąd lub brak miejsca/udźwigu z dodatkowo ustawionym errno = EINVAL)
 */
int odloz_na_tasme(Tasma* tasma, ProduktTasmy produkt);



/**
 * @brief Pobiera najstarszy produkt z taśmy FIFO dla ciężarówki
 * @param tasma typ: Tasma* | Wskaźnik na stukturę taśmy w pamięci dzielonej
 * @param produkt_wychodzacy typ: ProduktTasmy* | Wskaźnik na strukturę, do której trafi pobrany produkt
 * @return int | Kod wyniku pobrania produktu (0 - sukces, -1 - błąd lub pusta taśma z dodatkowo ustawionym errno = EINVAL)
 */
int pobierz_z_tasmy(Tasma* tasma, ProduktTasmy* produkt_wychodzacy);
