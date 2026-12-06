// Allison Charlize Arriaza Chachagua 
// A00844457

#ifndef FUNCIONESHASH_H
#define FUNCIONESHASH_H

#include <string>
using namespace std;

// Quitar A
long long numeroMatricula(string matricula) {
    long long numero = 0;
    for (int i = 1; i < matricula.length(); i++) {   // Saltar A
        int digito = matricula[i] - '0';
        numero = numero * 10 + digito;
    }
    return numero;
}


int hashModulo(string matricula, int m) {
    long long numero = numeroMatricula(matricula);
    return numero % m;
}

// polinomial base 31
int hashPolinomial(string matricula, int m) {
    long long h = 0;
    for (int i = 0; i < matricula.length(); i++) {
        h = (h * 31 + matricula[i]) % m;
    }
    return h;
}

// Numeros y ultimos 4 digitos
int hashPropia(string matricula, int m) {
    long long numero = numeroMatricula(matricula);
    long long matriculaNum = numero / 10000;
    long long NumUltimos4 = numero % 10000;
    return (matriculaNum + NumUltimos4) % m;
}

// Escoger el HAsh
int calcularHash(string matricula, int m, int tipo) {
    if (tipo == 1) {
        return hashModulo(matricula, m);
    } else if (tipo == 2) {
        return hashPolinomial(matricula, m);
    } else {
        return hashPropia(matricula, m);
    }
}

string nombreHash(int tipo) {
    if (tipo == 1) {
        return "h(k) = numero mod m";
    } else if (tipo == 2) {
        return "Polinomial base 31 (con la A)";
    } else {
        return "Plegado (la mia)";
    }
}

#endif
