// prevedi s g++ -std=c++17 -O2 faza2.cpp -o faza2

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <chrono>

int main()
{
    std::string ime = "lopatica_mreza";   // vstavi sem

    // uvoz mreze

    std::ifstream mreza("../podatki/" + ime + ".txt");

    if (!mreza.is_open()) {
        std::cout << "Ne morem odpreti mreze\n";
        return 1;
    }

    std::vector<double> x;
    std::vector<double> y;
    std::vector<std::vector<int>> celice;

    std::string vrstica;
    int del = 0;   // 1 = tocke, 2 = celice

    while (std::getline(mreza, vrstica)) {

        if (vrstica.find("tocke") == 0)  { del = 1; continue; }
        if (vrstica.find("celice") == 0) { del = 2; continue; }
        if (vrstica.find("robni") == 0)  { break; }   // ze v A in b

        std::replace(vrstica.begin(), vrstica.end(), ';', ' ');
        std::replace(vrstica.begin(), vrstica.end(), ',', ' ');
        std::istringstream iss(vrstica);
        int id;

        if (del == 1) {
            double xi, yi;
            if (iss >> id >> xi >> yi) {   // preskoci prazno
                x.push_back(xi);
                y.push_back(yi);
            }
        }

        if (del == 2) {
            int n1, n2, n3, n4;
            if (iss >> id >> n1 >> n2 >> n3 >> n4) {
                celice.push_back({n1, n2, n3, n4});
            }
        }
    }

    int stevilo_celic = celice.size();

    //  Uvoz A in b

    std::ifstream f("../faza1/binarno/" + ime + "_sistem.bin", std::ios::binary);

    if (!f.is_open()) {
        std::cout << "Ne morem odpreti sistema\n";
        return 1;
    }

    char glava[4];
    int32_t verzija, N, n;

    f.read(glava, 4);
    f.read(reinterpret_cast<char*>(&verzija), sizeof(int32_t));
    f.read(reinterpret_cast<char*>(&N), sizeof(int32_t));
    f.read(reinterpret_cast<char*>(&n), sizeof(int32_t));

    std::vector<int32_t> vrstice_A(n);
    std::vector<int32_t> stolpci_A(n);
    std::vector<double> vrednosti_A(n);
    std::vector<double> b(N);

    f.read(reinterpret_cast<char*>(vrstice_A.data()), n * sizeof(int32_t));
    f.read(reinterpret_cast<char*>(stolpci_A.data()), n * sizeof(int32_t));
    f.read(reinterpret_cast<char*>(vrednosti_A.data()), n * sizeof(double));
    f.read(reinterpret_cast<char*>(b.data()), N * sizeof(double));

    std::cout << "N = " << N << ", n = " << n
              << ", tocke: " << x.size() << ", celice: " << stevilo_celic << std::endl;

    //  CSR 

    // vsaka vrstica matrike dobi svoj seznam stolpcev in vrednosti
    std::vector<std::vector<int>> st(N);
    std::vector<std::vector<double>> vr(N);
    std::vector<double> diagonala(N);

    for (int k = 0; k < n; k++) {

        int i = vrstice_A[k];
        int j = stolpci_A[k];

        if (i == j) {
            diagonala[i] = vrednosti_A[k];
        }
        else {
            st[i].push_back(j);
            vr[i].push_back(vrednosti_A[k]);
        }
    }


    std::vector<int> zacetek;
    std::vector<int> stolpci;
    std::vector<double> vrednosti;

    for (int i = 0; i < N; i++) {

        zacetek.push_back(stolpci.size()); 

        for (int p = 0; p < (int)st[i].size(); p++) {
            stolpci.push_back(st[i][p]);
            vrednosti.push_back(vr[i][p]);
        }
    }

    zacetek.push_back(stolpci.size());  

    //  Jacobi

    double toleranca = 1e-6;
    int max_iteracij = 1000000;

    std::vector<double> T_Jacobi(N, 0.0);
    std::vector<double> T_nov(N, 0.0);
    int iteracije_Jacobi = 0;
    double sprememba = 1.0;

    auto zacetek_casa = std::chrono::steady_clock::now();

    while (sprememba > toleranca && iteracije_Jacobi < max_iteracij) {

        sprememba = 0.0;

        for (int i = 0; i < N; i++) {

            double vsota = b[i];

            for (int p = zacetek[i]; p < zacetek[i + 1]; p++) {
                vsota = vsota - vrednosti[p] * T_Jacobi[stolpci[p]];   // stare vrednosti
            }

            T_nov[i] = vsota / diagonala[i];
            sprememba = std::max(sprememba, std::abs(T_nov[i] - T_Jacobi[i]));
        }

        T_Jacobi = T_nov;
        iteracije_Jacobi++;
    }

    auto konec_casa = std::chrono::steady_clock::now();
    double cas_Jacobi = std::chrono::duration<double>(konec_casa - zacetek_casa).count();

    std::cout << "Jacobi: " << iteracije_Jacobi << " iteracij, " << cas_Jacobi << " s" << std::endl;

    if (sprememba > toleranca) {
        std::cout << "OPOZORILO: Jacobi ni konvergiral\n";
    }

    //  Gauss Seidel 

    std::vector<double> T_GS(N, 0.0);
    int iteracije_GS = 0;
    sprememba = 1.0;

    zacetek_casa = std::chrono::steady_clock::now();

    while (sprememba > toleranca && iteracije_GS < max_iteracij) {

        sprememba = 0.0;

        for (int i = 0; i < N; i++) {

            double vsota = b[i];

            for (int p = zacetek[i]; p < zacetek[i + 1]; p++) {
                vsota = vsota - vrednosti[p] * T_GS[stolpci[p]];   // nove vrednosti, ce ze obstajajo
            }

            double T_stara = T_GS[i];
            T_GS[i] = vsota / diagonala[i]; 
            sprememba = std::max(sprememba, std::abs(T_GS[i] - T_stara));
        }

        iteracije_GS++;
    }

    konec_casa = std::chrono::steady_clock::now();
    double cas_GS = std::chrono::duration<double>(konec_casa - zacetek_casa).count();

    std::cout << "Gauss-Seidel: " << iteracije_GS << " iteracij, " << cas_GS << " s" << std::endl;

    if (sprememba > toleranca) {
        std::cout << "OPOZORILO: Gauss-Seidel ni konvergiral\n";
    }

    //  primerjaga metod

    double razlika = 0.0;
    double T_max = 0.0;

    for (int i = 0; i < N; i++) {
        razlika = std::max(razlika, std::abs(T_GS[i] - T_Jacobi[i]));
        T_max = std::max(T_max, T_GS[i]);
    }

    std::cout << "Največja razlika med metodama: " << razlika << "\n";
    std::cout << "Najvišja temperatura: " << T_max << "\n";


    if (ime == "primer_predloga_projekt") {

        std::vector<double> T_navodila = {50, 100, 100, 100,
                                          50, 118.7445, 156.2274, 199.9064,
                                          50, 168.7508, 206.2586, 200.0561,
                                          50, 300, 300, 300};
        double odstopanje_GS = 0.0;
        double odstopanje_Jacobi = 0.0;

        std::cout.precision(7);   // za izpis natancnosti
        std::cout << "i: navodila, Gauss-Seidel, Jacobi\n";

        for (int i = 0; i < N; i++) {
            std::cout << i << ": " << T_navodila[i] << ", " << T_GS[i] << ", " << T_Jacobi[i] << "\n";
            odstopanje_GS = std::max(odstopanje_GS, std::abs(T_GS[i] - T_navodila[i]));
            odstopanje_Jacobi = std::max(odstopanje_Jacobi, std::abs(T_Jacobi[i] - T_navodila[i]));
        }

        std::cout << "Najvecje odstopanje od navodil: " << odstopanje_GS << " (Gauss-Seidel), "
                  << odstopanje_Jacobi << " (Jacobi)\n";
    }

    // vtk

    std::ofstream vtk(ime + ".vtk");
    vtk.precision(12); // da se ne izgubi razlike med metodama za primerjavo 

    vtk << "# vtk DataFile Version 3.0\n";
    vtk << "Temperatura\n";
    vtk << "ASCII\n";
    vtk << "DATASET UNSTRUCTURED_GRID\n";

    vtk << "POINTS " << N << " double\n";
    for (int i = 0; i < N; i++) {
        vtk << x[i] << " " << y[i] << " 0\n";
    }

    vtk << "CELLS " << stevilo_celic << " " << 5 * stevilo_celic << "\n";
    for (int c = 0; c < stevilo_celic; c++) {
        vtk << 4 << " " << celice[c][0] << " " << celice[c][1] << " "
            << celice[c][2] << " " << celice[c][3] << "\n";
    }

    vtk << "CELL_TYPES " << stevilo_celic << "\n";
    for (int c = 0; c < stevilo_celic; c++) {
        vtk << 9 << "\n";   // stirikotnik
    }

    vtk << "POINT_DATA " << N << "\n";

    vtk << "SCALARS T_GS double 1\n";
    vtk << "LOOKUP_TABLE default\n";
    for (int i = 0; i < N; i++) {
        vtk << T_GS[i] << "\n";
    }

    vtk << "SCALARS T_Jacobi double 1\n";
    vtk << "LOOKUP_TABLE default\n";
    for (int i = 0; i < N; i++) {
        vtk << T_Jacobi[i] << "\n";
    }

    std::cout << "Zapisano: " << ime << ".vtk\n";

    return 0;
}
