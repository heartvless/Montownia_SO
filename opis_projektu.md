# Temat 18: Montownia - opis projektu
**Autor:** [ Bartłomiej Wantuch ]
<br>
**Nr albumu:** [ 158092 ]
<br>
**Repozytorium GitHub:** [ <a href="https://github.com/heartvless/Montownia_SO" style="color: Indigo; text-decoration: underline;" title="Kliknij aby otworzyć repozytorium: https://github.com/heartvless/Montownia_SO">Montownia_SO</a> ] - <span style="color: Purple;">github.com/heartvless/Montownia_SO</span><br>
**Język:** [ C/C++ ]
<br>
**Środowisko:** [ Pisane, budowane oraz wstępnie testowane na <span style="color: Purple;">**Fedorze [VirtualBox]**</span>, docelowo kompilowane i testowane na serwerze <span style="color: Purple;">**torus.uck.pk.edu.pl**</span> ]

---
<br>
<br>

## 1. Ogólny opis projektu
Projekt będzie symulował przebieg pracy w montowni za pomocą procesów <span style="color: Purple">**[*fork*/*exec*]**</span>, które reprezentują konkretne <a href="#11-roleprocesy-w-systemie" style="color: Indigo; text-decoration: underline;">**role**</a> opisane poniżej. Komunikacja oraz <a href="#12-zasoby-synchronizacja-i-polecenia-dyrektora" style="color: Indigo; text-decoration: underline;">**synchronizacja**</a> między stanowiskami odbędzie się poprzez mechanizmy Systemu V - <span style="color: Purple;">**IPC**</span> oraz <span style="color: Purple;">**sygnały**</span>.
<br>


>W hali działa magazyn o pojemności $\color{Purple}{P}$, do którego trafiają cztery typy podzespołów:
>* $\color{Purple}{P1}$ - jedna jednostka
>* $\color{Purple}{P2}$ - dwie jednostki
>* $\color{Purple}{P3}$ - trzy jednostki
>* $\color{Purple}{P4}$ - trzy jednostki
>
>Czterech niezależnych dostawców przywozi je w losowych momentach, a magazyn przyjmuje tyle, na ile pozwala wolne miejsce, aby nie hamować produkcji.

<br>

>Na hali pracują dwa stanowiska montażowe:
>* **Stanowisko $\color{Purple}{S1}$** - pobiera z magazynu komplet $\color{Purple}{P1 +P2 +P3}$ i składa z nich lżejszy wyrób
>* **Stanowisko $\color{Purple}{S2}$** - pobiera z magazynu komplet $\color{Purple}{P2 +P3 +P4}$ i składa z nich cięższy wyrób
>
>Gotowe produkty z obu stanowisk lądują na wspólnej taśmie transportowej. Taśma ta ma limit maksymalnie $\color{Purple}{K}$ sztuk naraz oraz udźwig $\color{Purple}{M}$ jednostek masy, przy czym zachowany jest warunek $\color{Purple}{8K > M}$, więc nie da się na niej położyć samych najcięższych produktów ze stanowiska $\color{Purple}{S2}$. Wyroby zjeżdżają z taśmy dokładnie w kolejności **FIFO** i trafiają od razu na podstawioną ciężarówkę.

<br>

>W systemie jest $\color{Purple}{N}$ ciężarówek o ładowalności $\color{Purple}{L}$. Pomijając polecenie do odjazdu od dyrektora oraz sytuacje w której ładowana jest ostatnia partia, pojazd zwykle ładuje się do pełna, czyli do momentu w którym **kolejny produkt przekroczyłby ładowalność** $\color{Purple}{L}$. Następnie ciężarówka jedzie w trasę i wraca po losowym czasie $\color{Purple}{T_i}$, a na jej miejsce podstawia się kolejny wolny pojazd.

<br>

### 1.1 Role/Procesy w systemie

>* <span style="color: Purple">**Dyrektor**</span> - uruchamia procesy, zarządza ich cyklem życia i <a href="#12-zasoby-synchronizacja-i-polecenia-dyrektora" style="color: Indigo; text-decoration: underline;">**poleceniami**</a>. Pilnuje on również zakończenia i sprzątania zasobów <span style="color: Purple">IPC</span>
>* <span style="color: Purple">**Dostawca**</span> **(P1 - P4)** - dowozi podzespoły do magazynu w losowych odstępach czasu
>* <span style="color: Purple">**Pracownik**</span> **(stanowiska S1 oraz S2)** - pobiera odpowiednie podzespoły z magazynu, składa wyroby i odkłada je na taśmę z pilnowaniem limitów
>* <span style="color: Purple">**Kierowca ciężarówki**</span> - odbiera zjeżdżające produkty, pilnuje ładowności $\color{Purple}{L}$ i realizuje kursy powrotne po czasie $\color{Purple}{T_i}$

<br>

### 1.2 Zasoby, synchronizacja i polecenia dyrektora

**Synchronizacja bez <span style="color: Purple">*busy waiting*</span>** - dostęp do magazynu, taśmy, ciężarówek opiera się na <span style="color: Purple">semaforach</span>, <span style="color: Purple">pamięci współdzielonej</span> i <span style="color: Purple">kolejce komunikatów</span>


> * **Polecenie <span style="color: Purple">1</span>** - magazyn kończy pracę
> * **Polecenie <span style="color: Purple">2</span>** - montownia kończy pracę
> * **Polecenie <span style="color: Purple">3</span>** - montownia i magazyn kończą jednocześnie: stan magazynu zapisuje się do pliku, a przy ponownym uruchomieniu programu jest z niego odtwarzany
> * **Polecenie <span style="color: Purple">4</span>** - ciężarówka aktualnie stojąca przy taśmie, może odjechać z niepełnym ładunkiem
> * **Polecenie <span style="color: Purple">5</span>** - pracownicy na wskazanym stanowisku kończą pracę

**Koniec ciężarówek** - kierowcy ciężarówek kończą pracę po rozwiezieniu wszystkich wyprodukowanych produktów

---
<br>
<br>
