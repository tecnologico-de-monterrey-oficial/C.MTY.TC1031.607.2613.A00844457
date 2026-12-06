// Allison CHarlize Arriaza Chachagua 
// A00844457

#ifndef HASHTABLE_H
#define HASHTABLE_H
#include <iostream>
#include <list>
#include <string>
#include <vector>
using namespace std;


struct Nodo {
    string clave;
    int valor;
};

class HashTable {
private:
    vector<list<Nodo>> tabla;
    int cantidad;   // elementos guardados
    int rehashes;
    bool porLetra;  // experimento B.3

    bool esPrimo(int x) {
        if (x < 2) {
            return false;
        }
        for (int i = 2; i * i <= x; i++) {
            if (x % i == 0) {
                return false;
            }
        }
        return true;
    }

    int valorLetra(char letra) {
        int valor = letra;
        if (valor < 0) {
            valor = valor + 256;

        }
        return valor;
    }

    // Hash polinomial base 31 --> metodo de Horner
    int hash(string clave, int m) {

        if (porLetra) {
            if (clave.empty()) {
                return 0;
            }

            return valorLetra(clave[0]) % m;
        }

        long long h = 0;
        for (int i = 0; i < (int)clave.size(); i++) {
            h = (h * 31 + valorLetra(clave[i])) % m;

        }
        return (int)h;
    }

    // Cambia al primer primo >= 2m y vuelve a meter todo
    void rehash() {
        int nuevoTam = 2 * tabla.size();
        while (!esPrimo(nuevoTam)) {
            nuevoTam++;
        }

        vector<list<Nodo>> nueva(nuevoTam);
        for (int i = 0; i < (int)tabla.size(); i++) {
            for (Nodo nodo : tabla[i]) {
                int casilla = hash(nodo.clave, nuevoTam);
                nueva[casilla].push_back(nodo);
            }
        }

        tabla = nueva;
        rehashes++;
    }

public:
    HashTable(bool letra = false) {
        tabla.resize(11);
        cantidad = 0;
        rehashes = 0;
        porLetra = letra;
    }

    // Regresa el valor, o -1 si no existe.
    int search(string clave, int &comparaciones) {
        comparaciones = 0;
        int casilla = hash(clave, tabla.size());

        for (Nodo nodo : tabla[casilla]) {
            comparaciones++;
            if (nodo.clave == clave) {
                return nodo.valor;
            }
        }
        return -1;
    }

    // Igual que la anterior, pero sin contar comparaciones
    int search(string clave) {
        int comparaciones;
        return search(clave, comparaciones);
    }

    void insert(string clave, int valor) {
        // Si la clave ya existe no se vuelve a meter
        if (search(clave) != -1) {
            return;
        }

        int casilla = hash(clave, tabla.size());
        tabla[casilla].push_back({clave, valor});
        cantidad++;

        // Si alfa pasa de 0.75, se hace rehash
        if (getAlfa() > 0.75) {
            rehash();
        }
    }

    int getM() {
        return tabla.size();
    }

    int getCantidad() {
        return cantidad;
    }

    int getRehashes() {
        return rehashes;
    }

    double getAlfa() {
        return (double)cantidad / tabla.size();
    }

    int casillasVacias() {
        int vacias = 0;
        for (int i = 0; i < (int)tabla.size(); i++) {
            if (tabla[i].empty()) {
                vacias++;
            }
        }
        return vacias;
    }

    int listaMayor() {
        int mayor = 0;
        for (int i = 0; i < (int)tabla.size(); i++) {
            if ((int)tabla[i].size() > mayor) {
                mayor = tabla[i].size();
            }
        }
        return mayor;
    }

    // Promedio de comparaciones buscando cada clave que si existe
    double promedioComparaciones() {
        if (cantidad == 0) {
            return 0;
        }

        int total = 0;
        for (int i = 0; i < (int)tabla.size(); i++) {
            for (Nodo nodo : tabla[i]) {
                int comparaciones;
                search(nodo.clave, comparaciones);
                total += comparaciones;
            }
        }
        return (double)total / cantidad;
    }

    void imprimirEstadisticas() {
        cout << "Estadisticas de la tabla hash" << endl;
        cout << "  m               : " << getM() << endl;
        cout << "  n               : " << getCantidad() << endl;
        cout << "  alfa            : " << getAlfa() << endl;
        cout << "  Casillas vacias : " << casillasVacias() << endl;
        cout << "  Lista mas larga : " << listaMayor() << endl;
        cout << "  Rehashes        : " << getRehashes() << endl;
    }
};

#endif