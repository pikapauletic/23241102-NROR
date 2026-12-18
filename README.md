# Izračun porazdelitve temperature v 2D prerezih

Projektna naloga pri predmetu Napredna računalniška orodja, Fakulteta za strojništvo, Univerza v Ljubljani.

## Opis projekta
Projekt obravnava stacionarno porazdelitev temperature v prerezu hlajene lopatice plinske turbine. Program iz podane mreže in robnih pogojev sestavi sistem linearnih enačb A·T = b in ga reši. Rezultat je temperatura v vsakem vozlišču mreže.

Projekt je razdeljen na faze:
1. **faza (MATLAB):** branje mreže, izris vhodnih podatkov, sestava matrike A in vektorja b ter zapis sistema v binarno datoteko.
2. **faza (C++):** branje mreže in binarnega sistema, reševanje z Jacobijevo metodo in z metodo Gauss-Seidel ter zapis rezultata za ParaView.

## Struktura repozitorija
```
├── README.md
├── porocilo/        skupno poročilo za vse faze
├── podatki/         vhodne mreže
├── faza1/
│   ├── README.md    navodila za 1. fazo in opis binarnega formata
│   ├── matlab/      program v MATLAB-u
│   ├── binarno/     zapisani sistemi A in b
│   └── slike/       izris vhodnih podatkov
└── faza2/
    ├── README.md    navodila za 2. fazo
    ├── faza2.cpp    program v C++
    ├── primerjava_resitev.m
    └── *.vtk        rezultati za vse štiri mreže
```

### `porocilo/`
Eno poročilo za celoten projekt (`porocilo.pdf`), ki se po vsaki fazi dopolni. Trenutno vsebuje 1. in 2. fazo.

### `podatki/`
Vhodne mreže, ki jih uporabljajo vse faze. Lopatica je podana v štirih gostotah.

| datoteka | število vozlišč |
|---|---|
| `lopatica_mreza.txt` | 5152 |
| `lopatica_mreza_r1.txt` | 19 837 |
| `lopatica_mreza_r2.txt` | 77 785 |
| `lopatica_mreza_r3.txt` | 307 993 |
| `primer_predloga_projekt.txt` (zgled iz navodil) | 16 |

### `faza1/`
- `matlab/Faza1NROR.m` – program
- `binarno/` – sistemi A in b za vse mreže, ki so vhod za 2. fazo (`_r3` je stisnjen)
- `slike/` – mreže lopatice z označenimi robnimi pogoji

### `faza2/`
- `faza2.cpp` – program, ki izpiše število iteracij in čas reševanja za obe metodi
- `primerjava_resitev.m` – primerjava obeh rešitev z direktno rešitvijo `T = A\b` v MATLAB-u
- `lopatica_mreza.vtk`, `_r1`, `_r2`, `_r3` – rezultati za vse štiri mreže s poljema `T_GS` in `T_Jacobi`

## Potrebna programska oprema
- MATLAB (1. faza in preverjanje napake)
- prevajalnik za C++17, na primer `g++` (2. faza)
- ParaView (prikaz datotek `.vtk`)

## Zagon
**1. faza:** mrežo iz mape `podatki/` kopiraj v mapo s skripto in zaženi `Faza1NROR.m`. Podrobnosti so v `faza1/README.md`.

**2. faza:** program zaženi iz mape `faza2`. Mrežo in binarni sistem prebere neposredno iz map `podatki/` in `faza1/binarno/`.
```
cd faza2
g++ -std=c++17 -O2 faza2.cpp -o faza2
./faza2
```
Podrobnosti so v `faza2/README.md`.
