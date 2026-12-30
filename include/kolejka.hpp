#pragma once
#include <cstddef>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

/**
 * @brief Struktura komunikatu przesyłanego przez kolejkę
 */
struct KomunikatT {
    long komunikat_typ; /**< Rodzaj wiadomości - (liczba dodatnia), pozwala odebrać tylko wybrany typ w msgrcv */
    int stanowisko_numer; /**< Numer stanowiska montażowego, którego dotyczy komunikat */
    int masa; /**< Masa wyrobu lub ładunku przenoszona w komunikacie */
};



/**
 * @brief Tworzy nową kolejkę komunikatów dla podanego klucza
 * @param klucz typ: key_t | Klucz IPC wygenerowany przez ftok
 * @return msqid typ: int | Identyfikator utworzonej kolejki komunikatów, a gdy msqid == -1, funkcja zwraca -1
 */
int stworz_kolejke(key_t klucz);



/**
 * @brief Dołącza do istniejącej kolejki komunikatów o podanym kluczu
 * @param klucz typ: key_t | Klucz IPC wygenerowany przez ftok
 * @return msqid typ: int | Identyfikator kolejki komunikatów, a gdy msqid == -1, funkcja zwraca -1
 */
int dolacz_kolejke(key_t klucz);



/**
 * @brief Wysyła komunikat do kolejki
 * @param msqid typ: int | Identyfikator kolejki komunikatów
 * @param komunikat typ: const KomunikatT* | Wskaźnik na strukturę komunikatu do wysłania
 * @param rozmiar typ: size_t | Rozmiar danych komunikatu bez rozmiaru pola komunikat_typ (w bajtach)
 * @note Wywołanie msgsnd() jest automatycznie ponawiane w przypadku przerwania sygnałem (errno == EINTR)
 * @return status typ: int | Kod wyniku wysyłania (0 - sukces, -1 - błąd przy wywołaniu msgsnd() oraz gdy komunikat == nullptr z dodatkowo ustawionym errno = EINVAL)
 */
int dodaj_do_kolejki(int msqid, const KomunikatT* komunikat, std::size_t rozmiar = (sizeof(KomunikatT)) - sizeof(long));



/**
 * @brief Odbiera komunikat wskazanego typu z kolejki
 * @param msqid typ: int | Identyfikator kolejki komunikatów
 * @param komunikat typ: KomunikatT* | Wskaźnik na strukturę, do której trafi odebrany komunikat
 * @param komunikat_typ typ: long | Oczekiwany typ komunikatu
 * @param rozmiar typ: size_t | Maksymalny rozmiar odbieranych danych bez rozmiaru pola komunikat_typ (w bajtach)
 * @note Wywołanie msgrcv() jest automatycznie ponawiane w przypadku przerwania sygnałem (errno == EINTR)
 * @return status typ: int | Kod wyniku odbierania (0 - sukces, -1 - błąd przy wywołaniu msgrcv() oraz gdy komunikat == nullptr z dodatkowo ustawionym errno = EINVAL)
 */
int pobierz_z_kolejki(int msqid, KomunikatT* komunikat, long komunikat_typ, std::size_t rozmiar = (sizeof(KomunikatT)) - sizeof(long));



/**
 * @brief Usuwa kolejkę komunikatów z jądra
 * @param msqid typ: int | Identyfikator kolejki komunikatów
 * @return status typ: int | Kod wyniku usuwania kolejki (0 - sukces, -1 - błąd lub przerwanie sygnałem gdy msgctl() == -1)
 */
int usun_kolejke(int msqid);