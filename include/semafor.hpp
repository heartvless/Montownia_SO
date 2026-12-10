#pragma once
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>

/**
 * @brief Tworzy nowy zestaw semaforów na podstawie podanego klucza
 * @param klucz typ: key_t | Klucz IPC wygenerowany przez ftok
 * @param sem_ilosc typ: int | Liczba semaforów w zestawie
 * @return semid typ: int | Identyfikator utworzonego zestawu semaforów, a gdy semid == -1, funkcja wywołuje exit(EXIT_FAILURE)
 */
int utworz_semafory(key_t klucz, int sem_ilosc);



/**
 * @brief Dołącza do istniejącego zestawu semaforów o podanym kluczu
 * @param klucz typ: key_t | Klucz IPC wygenerowany przez ftok
 * @param sem_ilosc typ: int | Liczba semaforów w zestawie
 * @return semid typ: int | Identyfikator zestawu semaforów, a gdy semid == -1, funkcja wywołuje exit(EXIT_FAILURE)
 */
int dolacz_semafory(key_t klucz, int sem_ilosc);



/**
 * @brief Ustawia wskazaną wartość pojedynczego semafora w zestawie
 * @param semid typ: int | Identyfikator zestawu semaforów
 * @param sem_numer typ: int | Indeks semafora w zestawie
 * @param sem_wartosc typ: int | Nowa wartość semafora
 * @return void | Gdy semctl() == -1, funkcja wywołuje exit(EXIT_FAILURE)
 */
void ustaw_semafor(int semid, int sem_numer, int sem_wartosc);



/**
 * @brief Wykonuje operację opuszczenia semafora (P), usypiając proces w razie potrzeby
 * @param semid typ: int | Identyfikator zestawu semaforów
 * @param sem_numer typ: int | Indeks semafora w zestawie (indeksowany od 0)
 * @return void | Gdy semop() == -1, funkcja wywołuje exit(EXIT_FAILURE)
 */
void opusc_semafor(int semid, int sem_numer);



/**
 * @brief Wykonuje operację podniesienia semafora (V), zwalniając zasób
 * @param semid typ: int | Identyfikator zestawu semaforów
 * @param sem_numer typ: int | Indeks semafora w zestawie (indeksowany od 0)
 * @return void | Gdy semop() == -1, funkcja wywołuje exit(EXIT_FAILURE)
 */
void podnies_semafor(int semid, int sem_numer);



/**
 * @brief Usuwa zestaw semaforów z jądra
 * @param semid typ: int | Identyfikator zestawu semaforów
 * @return void | Gdy semctl() == -1, funkcja wypisuje błąd przez perror()
 */
void usun_semafory(int semid);