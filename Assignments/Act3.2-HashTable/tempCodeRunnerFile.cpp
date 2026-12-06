
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
#include "FuncionesHash.h"
#include "TablaEncadenamiento.h"
#include "TablaSondeoLineal.h"

using namespace std;

void titulo(string texto, ofstream &archivo) {
    cout << endl << "===== " << texto << " =====" << endl;
    archivo << endl << "===== " << texto << " =====" << endl;
}

int main() {
    // leer el csv
    vector<string> matriculas;
    ifstream csv("Students.csv");
    string matricula;

    while (csv >> matricula) {

        matriculas.push_back(matricula);
    }
    csv.close();

    ofstream enc("encadenamiento.out");
    ofstream son("sondeo.out");

    TablaEncadenamiento tablaEnc(31, 1);
    TablaSondeoLineal tablaSon(31, 1, false);
    TablaSondeoLineal tablaSinLapidas(31, 1, true);

    int costo;
    int casilla;
    bool resultado;


    for (int i = 0; i < matriculas.size(); i++) {

        tablaEnc.InsertHash(matriculas[i], costo);
        tablaSon.Insert(matriculas[i], costo);
        tablaSinLapidas.Insert(matriculas[i], costo);
    }

    titulo("Cargar Students.csv (Encadenamiento)", enc);
    tablaEnc.imprimir(enc);
    tablaEnc.printEstadistica(enc);

    titulo("Cargar Students.csv (Sondeo Lineal)", son);
    tablaSon.imprimir(son);
    tablaSon.imprimirEstadisticas(son);


    vector<string> bajas = {"A01287161", "A01287044", "A00844802"};

    for (int i = 0; i < bajas.size(); i++) {

        tablaEnc.deleteHash(bajas[i], costo);
        tablaSon.eliminar(bajas[i], costo);
        tablaSinLapidas.eliminar(bajas[i], costo);
    }

    titulo("Bajas (Encadenamiento )", enc);
    tablaEnc.imprimir(enc);

    titulo("Bajas (Sondeo Lineal)", son);
    tablaSon.imprimir(son);

    titulo("Bajas (Sondeo Lineal sin lapidas)", son);
    tablaSinLapidas.imprimir(son);

    // paso 3
    vector<string> busquedas = {"A01724225", "A00846007", "A00844457","A00845422", "A00843645", "A01287161"};

    titulo("Busquedas (Encadenamiento)", enc);

    for (int i = 0; i < busquedas.size(); i++) {
        resultado = tablaEnc.BuscarHash(busquedas[i], costo);

        if (resultado == true) {
            cout << busquedas[i] << ": encontrada, " << costo << " comparaciones" << endl;
            enc << busquedas[i] << ": encontrada, " << costo << " comparaciones" << endl;
        } else {
            cout << busquedas[i] << ": no encontrada, " << costo << " comparaciones" << endl;
            enc << busquedas[i] << ": no encontrada, " << costo << " comparaciones" << endl;
        }
    }

    titulo("Busquedas (Sondeo Lineal)", son);
    for (int i = 0; i < busquedas.size(); i++) {
        casilla = tablaSon.Search(busquedas[i], costo);

        if (casilla != -1) {
            cout << busquedas[i] << ": encontrada en casilla " << casilla << ", " << costo << " sondeos" << endl;
            son << busquedas[i] << ": encontrada en casilla " << casilla << ", " << costo << " sondeos" << endl;

        } else {
            cout << busquedas[i] << ": no encontrada, " << costo << " sondeos" << endl;
            son << busquedas[i] << ": no encontrada, " << costo << " sondeos" << endl;
        }
    }

    titulo("Busquedas (Sondeo Lineal sin lapidas)", son);
    for (int i = 0; i < busquedas.size(); i++) {
        casilla = tablaSinLapidas.Search(busquedas[i], costo);

        if (casilla != -1) {
            cout << busquedas[i] << ": encontrada en casilla " << casilla << ", " << costo << " sondeos" << endl;
            son << busquedas[i] << ": encontrada en casilla " << casilla << ", " << costo << " sondeos" << endl;
        } else {
            cout << busquedas[i] << ": no encontrada, " << costo << " sondeos" << endl;
            son << busquedas[i] << ": no encontrada, " << costo << " sondeos" << endl;
        }
    }


    vector<string> altas = {"A00846007", "A01700026", "A01287161", "A01700009"};
    titulo("Altas (Encadenamiento)", enc);
    for (int i = 0; i < altas.size(); i++) {
        resultado = tablaEnc.InsertHash(altas[i], costo);

        if (resultado == true) {
            cout << altas[i] << ": insertada en casilla " << tablaEnc.h(altas[i]) << ", " << costo << " comparaciones" << endl;
            enc << altas[i] << ": insertada en casilla " << tablaEnc.h(altas[i]) << ", " << costo << " comparaciones" << endl;

        } else {

            cout << altas[i] << ": rechazada, " << costo << " comparaciones" << endl;
            enc << altas[i] << ": rechazada, " << costo << " comparaciones" << endl;
        }
    }

    titulo("Altas (Sondeo Lineal)", son);
    for (int i = 0; i < altas.size(); i++) {
        casilla = tablaSon.Insert(altas[i], costo);
        if (casilla != -1) {

            cout << altas[i] << ": insertada en casilla " << casilla << ", " << costo << " sondeos" << endl;
            son << altas[i] << ": insertada en casilla " << casilla << ", " << costo << " sondeos" << endl;

        } else {
            cout << altas[i] << ": rechazada, " << costo << " sondeos" << endl;
            son << altas[i] << ": rechazada, " << costo << " sondeos" << endl;
        }
    }


    titulo("Estadisticas (Encadenamiento)", enc);
    tablaEnc.printEstadistica(enc);

    titulo("PASO 5: Estadisticas (Sondeo Lineal)", son);
    tablaSon.imprimirEstadisticas(son);


    tablaEnc.rehash(67);
    tablaSon.rehash(67);

    titulo("PASO 6: Rehash a 67 (Encadenamiento)", enc);
    tablaEnc.imprimir(enc);
    tablaEnc.printEstadistica(enc);

    titulo("PASO 6: Rehash a 67 (Sondeo Lineal)", son);
    tablaSon.imprimir(son);
    tablaSon.imprimirEstadisticas(son);

    enc.close();
    son.close();


    cout << endl << "===== FUNCIONES HASH =====" << endl;
    cout << fixed << setprecision(2);

    int tamanos[2] = {31, 67};
    for (int tipo = 1; tipo <= 3; tipo++) {

        for (int j = 0; j < 2; j++) {

            TablaEncadenamiento e(tamanos[j], tipo);
            TablaSondeoLineal s(tamanos[j], tipo, false);

            for (int i = 0; i < matriculas.size(); i++) {
                e.InsertHash(matriculas[i], costo);
                s.Insert(matriculas[i], costo);

            }
            cout << nombreHash(tipo) << " | " << tamanos[j] << " | vacias: " << e.casillasVacias() << " | lista mas larga: " << e.listaMasLarga() << " | bloque mas largo: " << s.bloqueMasLargo() << endl;
        }
    }

    return 0;
}