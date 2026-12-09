#pragma once
#include <sys/types.h>
#include <sys/ipc.h>

/**
 * @brief Generuje klucz IPC dla zasobów Systemu V na podstawie ścieżki oraz znaku
 * @param sciezka typ: const char* | Ścieżka do istniejącego pliku lub katalogu używana przez ftok
 * @param znak typ: const char | Znak identyfikujący konkretny zasób IPC przy tej samej ścieżce
 * @return klucz typ: key_t | Wygenerowany klucz IPC dla funkcji *get
 */
key_t stworz_klucz(const char *sciezka, const char znak); 