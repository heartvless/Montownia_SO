#pragma once
#include <cstddef>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>

const std::size_t ILOSC_TYPOW_CZESCI = 4; /**< Ilość typów cześci w magazynie (P1, P2, P3, P4) */
const std::size_t MAX_POJEMNOSC_TASMY = 256; /**< Górny limit tablicy w pamięci dzielonej */

/**
 * @brief Struktura segmentu pamięci dzielonej reprezentująca stan magazynu
 */
struct Magazyn {

    int czesci[ILOSC_TYPOW_CZESCI]; /**< Ilość poszczególnych typów części P1-P4 */
    int pojemnosc_P; /**< Limit jednostek magazynowych */
    int zajete_P; /**< Aktualna ilość zajętych jednostek magazynowych */
    bool czy_koniec_magazynu; /**< Flaga zatrzymania pracy magazynu */
    bool czy_gotowe; /**< Flaga informująca o zakończeniu inicjalizacji struktury Magazyn */
    int liczba_czesci; // TESTOWA ZMIENNA

};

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
 * @brief Tworzy nowy segment pamięci dzielonej na podstawie podanego klucza
 * @param klucz typ: key_t | Klucz IPC wygenerowany przez ftok
 * @param rozmiar typ: size_t | Rozmiar segmentu pamięci dzielonej - domyślnie rozmiar struktury Magazyn (w bajtach)
 * @return shmid typ: int | Identyfikator utworzonego segmentu pamięci dzielonej, a gdy shmid == -1, funkcja zwraca -1
 */
int utworz_pamiec(key_t klucz, std::size_t rozmiar = sizeof(Magazyn));



/**
 * @brief Dołącza do istniejącego segmentu pamięci dzielonej o podanym kluczu
 * @param klucz typ: key_t | Klucz IPC wygenerowany przez ftok
 * @param rozmiar typ: size_t | Rozmiar segmentu pamięci dzielonej - domyślnie rozmiar struktury Magazyn (w bajtach)
 * @return shmid typ: int | Identyfikator segmentu pamięci dzielonej, a gdy shmid == -1, funkcja zwraca -1
 */
int dolacz_pamiec(key_t klucz, std::size_t rozmiar = sizeof(Magazyn));



/**
 * @brief Podpina segment pamięci dzielonej pod wskaźnik typu Magazyn*
 * @param shmid typ: int | Identyfikator segmentu pamięci dzielonej z shmget
 * @return adres typ: Magazyn* | Wskaźnik na podpięty segment pamięci dzielonej, a gdy adres == (void*)-1, funkcja zwraca nullptr
 */
Magazyn* podepnij_pamiec(int shmid);



/**
 * @brief Odłącza wskaźnik od pamięci dzielonej
 * @param wsk_mag typ: Magazyn* | Wskaźnik na podpięty segment pamięci dzielonej
 * @return int | Kod wyniku odpinania segmentu (0 - sukces, -1 - gdy shmdt() == -1 lub gdy wsk_mag == nullptr z dodatkowo ustawionym errno = EINVAL)
 */
int odlacz_pamiec(Magazyn* wsk_mag);



/**
 * @brief Usuwa segment pamięci dzielonej z jądra
 * @param shmid typ: int | Identyfikator segmentu pamięci dzielonej
 * @return int | Kod wyniku usuwania segmentu (0 - sukces, -1 - gdy shmctl() == -1)
 */
int usun_pamiec(int shmid);