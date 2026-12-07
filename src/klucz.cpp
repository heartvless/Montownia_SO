#include <cstdlib>
#include <cstdio>
#include "klucz.hpp"

key_t stworz_klucz(const char *sciezka, const char znak) {

    key_t klucz = ftok(sciezka, znak);

    if(klucz == -1) {
        std::perror("Blad ftok");
        std::exit(EXIT_FAILURE);
    }   

    return klucz;
}