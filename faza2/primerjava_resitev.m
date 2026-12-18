% primerjava_resitev.m - koliko se iterativni resitvi iz C++ razlikujeta od T = A\b
% Sistem bere iz mape ../faza1/binarno, <ime>.vtk pa mora biti v isti mapi kot skripta.
clc; clear;
ime = 'lopatica_mreza';

% branje sistema (enako kot v 1. fazi)
f = fopen(['../faza1/binarno/' ime '_sistem.bin'], 'r', 'ieee-le');
id = fread(f, 4, '*char')';
ver = fread(f, 1, 'int32');
N = fread(f, 1, 'int32');
n = fread(f, 1, 'int32');
vrstice = fread(f, n, 'int32');
stolpci = fread(f, n, 'int32');
vrednosti = fread(f, n, 'double');
b = fread(f, N, 'double');
fclose(f);

A = sparse(vrstice + 1, stolpci + 1, vrednosti, N, N);
T = A \ b;                              % direktna resitev

% branje obeh polj iz VTK: N stevil za vsako vrstico "LOOKUP_TABLE default"
vsebina = fileread([ime '.vtk']);
oznaka = 'LOOKUP_TABLE default';
mesto = strfind(vsebina, oznaka);       % dve mesti: T_GS in T_Jacobi
zacetek = mesto + length(oznaka);
T_GS = sscanf(vsebina(zacetek(1):end), '%f', N);
T_Jacobi = sscanf(vsebina(zacetek(2):end), '%f', N);

napaka_GS = max(abs(T_GS - T));
napaka_Jacobi = max(abs(T_Jacobi - T));
fprintf('Napaka Gauss-Seidel: %g\n', napaka_GS);
fprintf('Napaka Jacobi: %g\n', napaka_Jacobi);
