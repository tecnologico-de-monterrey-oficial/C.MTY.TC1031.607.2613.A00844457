// Allison Charlize Arriaza Chcahagua 
// A00844457

#ifndef TABLASONDEOLINEAL_H
#define TABLASONDEOLINEAL_H

#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
#include "FuncionesHash.h"
using namespace std;

struct Casilla {
    string matricula;
    string status;  // Estado de la casilla
};

class TablaSondeoLineal {
    private:
        vector<Casilla> tabla;
        int tamano;       // casillas
        int cantidad;     // cantidad
        int tipoHash;
        bool sinLapidas;  

        // Todas las casillas vacias
        void vaciar() {
            tabla.clear();
            tabla.resize(tamano);

            for (int i = 0; i < tamano; i++) {
                
                tabla[i].matricula = "";
                tabla[i].status = "Vacia";
            }
        }

    public:

        TablaSondeoLineal(int tamano, int tipoHash, bool sinLapidas) {
            this->tamano = tamano;
            this->cantidad = 0;
            this->tipoHash = tipoHash;
            this->sinLapidas = sinLapidas;

            vaciar();
        }

        int h(string matricula) {
            return calcularHash(matricula, tamano, tipoHash);
        }

        // Insertar
        int Insert(string matricula, int &sondeos) {
            sondeos = 0;
            int inicio = h(matricula);
            int primeraBorrada = -1;
            int lugar = -1;

            for (int i = 0; i < tamano; i++) {
                int casilla = (inicio + i) % tamano;
                sondeos++;

                if (tabla[casilla].status == "Vacia") {
                    lugar = casilla;
                    break;
                }

                if (tabla[casilla].status == "Borrado") {
                    if (primeraBorrada == -1) {
                        primeraBorrada = casilla;
                    }
                } else if (tabla[casilla].matricula == matricula) {
                    return -1;   // ya estaba
                }
            }

            if (primeraBorrada != -1) {
                lugar = primeraBorrada;
            }

            if (lugar == -1) {
                return -1;   // llena
            }

            tabla[lugar].matricula = matricula;
            tabla[lugar].status = "Ocupado";
            cantidad++;
            return lugar;
        }

        
        int Search(string matricula, int &sondeos) {
            sondeos = 0;
            int inicio = h(matricula);

            for (int i = 0; i < tamano; i++) {
                int casilla = (inicio + i) % tamano;
                sondeos++;

                if (tabla[casilla].status == "Vacia") {
                    return -1;
                }

                if (tabla[casilla].status == "Ocupado" && tabla[casilla].matricula == matricula) {
                    return casilla;
                }
            }
            return -1;
        }

        // eliminar
        int eliminar(string matricula, int &sondeos) {
            int casilla = Search(matricula, sondeos);

            if (casilla == -1) {
                return -1;
            }

            if (sinLapidas == true) {
                tabla[casilla].status = "Vacia";
                tabla[casilla].matricula = "";
            } else {
                tabla[casilla].status = "Borrado";
            }
            cantidad--;
            return casilla;
        }

        // rehash, sin las lapidas
        void rehash(int nuevoTamano) {
            vector<string> todas;
            for (int i = 0; i < tamano; i++) {
                if (tabla[i].status == "Ocupado") {
                    todas.push_back(tabla[i].matricula);
                }
            }

            tamano = nuevoTamano;
            cantidad = 0;
            vaciar();

            int sondeos;
            for (int i = 0; i < todas.size(); i++) {
                Insert(todas[i], sondeos);
            }
        }

        // imprimir
        void imprimir(ofstream &archivo) {
            for (int i = 0; i < tamano; i++) {
                cout << "[" << i << "] ";
                archivo << "[" << i << "] ";

                if (tabla[i].status == "Ocupado") {
                    cout << tabla[i].matricula << " (h=" << h(tabla[i].matricula) << ")";
                    archivo << tabla[i].matricula << " (h=" << h(tabla[i].matricula) << ")";
                } else if (tabla[i].status == "Borrado") {
                    cout << "BORRADA";
                    archivo << "BORRADA";
                } else {
                    cout << "VACIA";
                    archivo << "VACIA";
                }
                cout << endl;
                archivo << endl;
            }
        }

        // estadisticas
        int casillasVacias() {
            int total = 0;
            for (int i = 0; i < tamano; i++) {
                if (tabla[i].status == "Vacia") {
                    total++;
                }
            }
            return total;
        }

        int casillasBorradas() {
            int total = 0;
            for (int i = 0; i < tamano; i++) {
                if (tabla[i].status == "Borrado") {
                    total++;

                }
            }

            return total;
        }

        int colisiones() {
            int total = 0;
            for (int i = 0; i < tamano; i++) {

                if (tabla[i].status == "Ocupado" && h(tabla[i].matricula) != i) {
                    total++;

                }
            }

            return total;
        }

        int bloqueMasLargo() {

            if (casillasVacias() == 0) {
                return tamano;
            }

            int inicio = 0;
            while (tabla[inicio].status != "Vacia") {
                inicio++;

            }

            int mayor = 0;
            int actual = 0;
            for (int i = 1; i <= tamano; i++) {
                int casilla = (inicio + i) % tamano;
                if (tabla[casilla].status == "Vacia") {
                    actual = 0;
                } else {
                    actual++;
                    if (actual > mayor) {
                        mayor = actual;
                    }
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
                if (tabla[i].status == "Ocupado") {
                    int sondeos;
                    Search(tabla[i].matricula, sondeos);
                    total = total + sondeos;
                }
            }
            return (double)total / cantidad;
        }

        void imprimirEstadisticas(ofstream &archivo) {
            double factorCarga = (double)cantidad / tamano;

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

            cout << "  Casillas Borradas: " << casillasBorradas() << endl;
            archivo << "  Casillas Borradas: " << casillasBorradas() << endl;

            cout << "  Colisiones: " << colisiones() << endl;
            archivo << "  Colisiones: " << colisiones() << endl;

            cout << "  Bloque de casillas ocupadas o borradas mas largo: " << bloqueMasLargo() << endl;
            archivo << "  Bloque de casillas ocupadas o borradas mas largo: " << bloqueMasLargo() << endl;

            cout << "  Promedio de sondeos: " << promedioBusqueda() << endl;
            archivo << "  Promedio de sondeos: " << promedioBusqueda() << endl;
        }
    };

#endif