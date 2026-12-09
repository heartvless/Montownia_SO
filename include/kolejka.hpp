#pragma once
#include <cstddef>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>


struct KomunikatT {
    long komunikat_typ;
    int stanowisko_numer;
    int masa;
};

//Do dodania wiecej msgtyp funkcji do pobierz z kolejki lub switch w srodku 
int stworz_kolejke(key_t klucz);
int dolacz_kolejke(key_t klucz);
int dodaj_do_kolejki(int msqid, const KomunikatT* komunikat, std::size_t rozmiar = (sizeof(KomunikatT)) - sizeof(long));
int pobierz_z_kolejki(int msqid, KomunikatT* komunikat, long komunikat_typ, std::size_t rozmiar = (sizeof(KomunikatT)) - sizeof(long));
int usun_kolejke(int msqid);