#include <cstdlib>
#include <cstdio>
#include <cerrno>
#include "klucz.hpp"

key_t stworz_klucz(const char *sciezka, const char znak) {

    if(sciezka == nullptr) {
        errno = EINVAL;
        std::perror("Blad stworz_klucz(): wskaznik sciezka == nullptr");
        std::exit(EXIT_FAILURE);
    }

    key_t klucz = ftok(sciezka, znak);

    if(klucz == -1) {
        std::perror("Blad ftok (TWORZENIE KLUCZA IPC)");
        std::exit(EXIT_FAILURE);
    }   

    return klucz;
}