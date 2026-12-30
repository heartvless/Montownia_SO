#pragma once
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>

/**
 * @brief Tworzy nowy zestaw semaforów na podstawie podanego klucza
 * @param klucz typ: key_t | Klucz IPC wygenerowany przez ftok
 * @param sem_ilosc typ: int | Liczba semaforów w zestawie
 * @return semid typ: int | Identyfikator utworzonego zestawu semaforów, a gdy semid == -1, funkcja zwraca -1
 */
int utworz_semafory(key_t klucz, int sem_ilosc);



/**
 * @brief Dołącza do istniejącego zestawu semaforów o podanym kluczu
 * @param klucz typ: key_t | Klucz IPC wygenerowany przez ftok
 * @param sem_ilosc typ: int | Liczba semaforów w zestawie
 * @return semid typ: int | Identyfikator zestawu semaforów, a gdy semid == -1, funkcja zwraca -1
 */
int dolacz_semafory(key_t klucz, int sem_ilosc);



/**
 * @brief Ustawia wskazaną wartość pojedynczego semafora w zestawie
 * @param semid typ: int | Identyfikator zestawu semaforów
 * @param sem_numer typ: int | Indeks semafora w zestawie
 * @param sem_wartosc typ: int | Nowa wartość semafora
 * @return int | Kod wyniku ustawiania semafora (0 - sukces, -1 - gdy semctl() == -1)
 */
int ustaw_semafor(int semid, int sem_numer, int sem_wartosc);



/**
 * @brief Wykonuje operację opuszczenia semafora (P), usypiając proces w razie potrzeby
 * @param semid typ: int | Identyfikator zestawu semaforów
 * @param sem_numer typ: int | Indeks semafora w zestawie (indeksowany od 0)
 * @note Wywołanie semop() jest automatycznie ponawiane w przypadku przerwania sygnałem (errno == EINTR)
 * @return int | Kod wyniku opuszczenia semafora (0 - sukces, -1 - gdy semop() == -1)
 */
int opusc_semafor(int semid, int sem_numer);



/**
 * @brief Wykonuje operację podniesienia semafora (V), zwalniając zasób
 * @param semid typ: int | Identyfikator zestawu semaforów
 * @param sem_numer typ: int | Indeks semafora w zestawie (indeksowany od 0)
 * @note Wywołanie semop() jest automatycznie ponawiane w przypadku przerwania sygnałem (errno == EINTR)
 * @return int | Kod wyniku podniesienia semafora (0 - sukces, -1 - gdy semop() == -1)
 */
int podnies_semafor(int semid, int sem_numer);



/**
 * @brief Usuwa zestaw semaforów z jądra
 * @param semid typ: int | Identyfikator zestawu semaforów
 * @return int | Kod wyniku usuwania zestawu semaforów (0 - sukces, -1 - gdy semctl() == -1)
 */
int usun_semafory(int semid);