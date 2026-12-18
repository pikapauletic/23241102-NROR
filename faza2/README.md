# Izračun porazdelitve temperature v 2D prerezih (NROR) – 2. faza

Program v C++ prebere mrežo (`.txt`) in sistem A·T = b iz 1. faze (`_sistem.bin`), sistem reši z Jacobijevo metodo in z metodo Gauss-Seidel, izpiše število iteracij in čas reševanja ter obe temperaturni polji zapiše v datoteko VTK.

## Datoteke
- `faza2.cpp` – program
- `primerjava_resitev.m` – primerjava obeh rešitev z `T = A\b` v MATLAB-u
- `lopatica_mreza.vtk`, `lopatica_mreza_r1.vtk`, `lopatica_mreza_r2.vtk`, `lopatica_mreza_r3.vtk` – rezultati za vse štiri mreže lopatice

Skupno poročilo za 1. in 2. fazo je v mapi `../porocilo/`.

## Priprava
Datotek ni treba kopirati. Program bere mrežo iz `../podatki/` in sistem iz `../faza1/binarno/`, zato ga je treba zagnati iz mape `faza2`. Samo stisnjeno datoteko za `_r3` je treba prej razširiti v mapi `faza1/binarno/`.

Na Macu prevajalnik namestiš z ukazom `xcode-select --install`.

## Prevajanje in zagon
```
g++ -std=c++17 -O2 faza2.cpp -o faza2
./faza2
```
Mrežo izberemo v kodi, v vrstici `std::string ime = "lopatica_mreza";`. Po vsaki spremembi je treba program znova prevesti. Možnosti so `primer_predloga_projekt`, `lopatica_mreza`, `lopatica_mreza_r1`, `lopatica_mreza_r2` in `lopatica_mreza_r3` (pri zadnji reševanje traja dolgo).

## Rezultat
Datoteka `<ime>.vtk` s poljema `T_GS` in `T_Jacobi` v vozliščih, ki jo odpremo v ParaView.

## Kriterij ustavitve
Iteracije se ustavijo, ko se temperatura v nobenem vozlišču med zaporednima iteracijama ne spremeni za več kot 10⁻⁶ °C. Začetni približek je T = 0.

## Preverjanje
Pri `primer_predloga_projekt` program izpiše še rešitev iz navodil (razdelek 2.5) in največje odstopanje od nje.
