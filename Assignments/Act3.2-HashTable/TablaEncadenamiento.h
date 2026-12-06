// ALlison CHarlize ARriaza Chachagua 
// A00844457


#ifndef TABLAENCADENAMIENTO_H
#define TABLAENCADENAMIENTO_H

#include <fstream>
#include <iomanip>
#include <iostream>
#include <list>
#include <string>
#include <vector>
#include "FuncionesHash.h"
using namespace std;

class TablaEncadenamiento {
private:
    vector<list<string>> tabla;
    int tamano;     // casillas
    int cantidad;   // cantidad
    int tipoHash;

public:
    TablaEncadenamiento(int tamano, int tipoHash) {
        this->tamano = tamano;
        this->cantidad = 0;
        this->tipoHash = tipoHash;
        tabla.resize(tamano);
    }

    int h(string matricula) {
        return calcularHash(matricula, tamano, tipoHash);
    }

    // Insertar
    bool InsertHash(string matricula, int &comparaciones) {
        comparaciones = 0;
        int casilla = h(matricula);

        for (string actual : tabla[casilla]) {
            comparaciones++;
            if (actual == matricula) {
                return false;
            }

        }

        tabla[casilla].push_back(matricula);
        cantidad++;
        return true;

    }

    // Buscar
    bool BuscarHash(string matricula, int &comparaciones) {
        comparaciones = 0;
        int casilla = h(matricula);

        for (string actual : tabla[casilla]) {
            comparaciones++;
            if (actual == matricula) {
                return true;

            }
        }

        return false;
    }

    // Borrar
    bool deleteHash(string matricula, int &comparaciones) {
        bool encontrada = BuscarHash(matricula, comparaciones);

        if (encontrada == true) {
            tabla[h(matricula)].remove(matricula);
            cantidad--;
        }

        return encontrada;
    }

    // rehash
    void rehash(int nuevoTamano) {
        vector<string> todas;
        for (int i = 0; i < tamano; i++) {
            for (string actual : tabla[i]) {
                todas.push_back(actual);
            }
        }

        tabla.clear();
        tamano = nuevoTamano;
        cantidad = 0;
        tabla.resize(tamano);

        int comparaciones;
        for (int i = 0; i < todas.size(); i++) {
            InsertHash(todas[i], comparaciones);
        }
    }

    // imprimir
    void imprimir(ofstream &archivo) {
        for (int i = 0; i < tamano; i++) {
            cout << "[" << i << "] ";
            archivo << "[" << i << "] ";

            if (tabla[i].empty() == true) {
                cout << "-";
                archivo << "-";

            } else {
                bool primero = true;

                for (string actual : tabla[i]) {
                    if (primero == false) {
                        cout << " -> ";
                        archivo << " -> ";
                    }

                    cout << actual;
                    archivo << actual;
                    primero = false;
                }

            }
            cout << endl;
            archivo << endl;

        }


    }

    // estadisticas
    int casillasVacias() {
        int vacias = 0;
        for (int i = 0; i < tamano; i++) {
            if (tabla[i].empty() == true) {
                vacias++;
            }
        }


        return vacias;
    }


    int colisiones() {
        int total = 0;
        for (int i = 0; i < tamano; i++) {
            if (tabla[i].size() > 1) {
                total = total + tabla[i].size() - 1;
            }
        }

        return total;
    }
    

    int listaMasLarga() {
        int mayor = 0;
        for (int i = 0; i < tamano; i++) {
            if (tabla[i].size() > mayor) {
                mayor = tabla[i].size();
            }
        }

        return mayor;

    }

    double promedioBusqueda() {
        if (cantidad == 0) {
            return 0;
        }

        int total = 0;
        for (int i = 0; i < tamano; i++) {
            for (int posicion = 1; posicion <= tabla[i].size(); posicion++) {
                total = total + posicion;

            }
        }

        return (double)total / cantidad;
    }

    void printEstadistica(ofstream &archivo) {
        double factorCarga = (double) cantidad / tamano;

        cout << fixed << setprecision(3);
        archivo << fixed << setprecision(3);
        cout << "  Matriculas guardadas: " << cantidad << endl;
        archivo << "  Matriculas guardadas: " << cantidad << endl;

        cout << "  Tamano de la tabla: " << tamano << endl;
        archivo << "  Tamano de la tabla: " << tamano << endl;
        cout << "  Factor de carga: " << factorCarga << endl;
        archivo << "  Factor de carga: " << factorCarga << endl;

        cout << "  Casillas vacias: " << casillasVacias() << endl;
        archivo << "  Casillas vacias: " << casillasVacias() << endl;

        cout << "  Colisiones: " << colisiones() << endl;
        archivo << "  Colisiones: " << colisiones() << endl;

        cout << "  Lista mas larga: " << listaMasLarga() << endl;
        archivo << "  Lista mas larga: " << listaMasLarga() << endl;

        cout << "  Promedio de comparaciones (busqueda exitosa): " << promedioBusqueda() << endl;
        archivo << "  Promedio de comparaciones (busqueda exitosa): " << promedioBusqueda() << endl;
    }
};
#endif