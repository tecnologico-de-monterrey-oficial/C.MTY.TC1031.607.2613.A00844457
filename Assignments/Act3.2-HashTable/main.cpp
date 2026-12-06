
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

//Cargar

void cargar(vector<string> &matriculas, TablaEncadenamiento &tablaEnc, TablaSondeoLineal &tablaSon, TablaSondeoLineal &tablaSinLapidas, ofstream &enc, ofstream &son) {
    int costo;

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
}

// Bajas 

void bajas(TablaEncadenamiento &tablaEnc, TablaSondeoLineal &tablaSon, TablaSondeoLineal &tablaSinLapidas, ofstream &enc, ofstream &son) {
    vector<string> listaBajas = {"A01287161", "A01287044", "A00844802"};
    int costo;

    for (int i = 0; i < listaBajas.size(); i++) {
        tablaEnc.deleteHash(listaBajas[i], costo);
        tablaSon.eliminar(listaBajas[i], costo);
        tablaSinLapidas.eliminar(listaBajas[i], costo);
    }

    titulo("Bajas (Encadenamiento)", enc);
    tablaEnc.imprimir(enc);

    titulo("Bajas (Sondeo Lineal)", son);
    tablaSon.imprimir(son);

    titulo("Bajas (Sondeo Lineal sin lapidas)", son);
    tablaSinLapidas.imprimir(son);
}

// Busquedas 

void busquedas(TablaEncadenamiento &tablaEnc, TablaSondeoLineal &tablaSon, TablaSondeoLineal &tablaSinLapidas, ofstream &enc, ofstream &son) {
    vector<string> listaBusquedas = {"A01724225", "A00846007", "A00844457", "A00845422", "A00843645", "A01287161"};
    int costo;
    int casilla;
    bool resultado;

    titulo("Busquedas (Encadenamiento)", enc);
    for (int i = 0; i < listaBusquedas.size(); i++) {
        resultado = tablaEnc.BuscarHash(listaBusquedas[i], costo);

        if (resultado == true) {
            cout << listaBusquedas[i] << ": encontrada, " << costo << " comparaciones" << endl;
            enc << listaBusquedas[i] << ": encontrada, " << costo << " comparaciones" << endl;

        } else {
            cout << listaBusquedas[i] << ": no encontrada, " << costo << " comparaciones" << endl;
            enc << listaBusquedas[i] << ": no encontrada, " << costo << " comparaciones" << endl;
        }
    }

    titulo("Busquedas (Sondeo Lineal)", son);
    for (int i = 0; i < listaBusquedas.size(); i++) {
        casilla = tablaSon.Search(listaBusquedas[i], costo);

        if (casilla != -1) {
            cout << listaBusquedas[i] << ": encontrada en casilla " << casilla << ", " << costo << " sondeos" << endl;
            son << listaBusquedas[i] << ": encontrada en casilla " << casilla << ", " << costo << " sondeos" << endl;
        } else {
            cout << listaBusquedas[i] << ": no encontrada, " << costo << " sondeos" << endl;
            son << listaBusquedas[i] << ": no encontrada, " << costo << " sondeos" << endl;
        }
    }

    titulo("Busquedas (Sondeo Lineal sin lapidas)", son);
    for (int i = 0; i < listaBusquedas.size(); i++) {
        casilla = tablaSinLapidas.Search(listaBusquedas[i], costo);

        if (casilla != -1) {
            cout << listaBusquedas[i] << ": encontrada en casilla " << casilla << ", " << costo << " sondeos" << endl;
            son << listaBusquedas[i] << ": encontrada en casilla " << casilla << ", " << costo << " sondeos" << endl;

        } else {
            cout << listaBusquedas[i] << ": no encontrada, " << costo << " sondeos" << endl;
            son << listaBusquedas[i] << ": no encontrada, " << costo << " sondeos" << endl;

        }

    }
}

// Altas

void altas(TablaEncadenamiento &tablaEnc, TablaSondeoLineal &tablaSon, ofstream &enc, ofstream &son) {
    vector<string> listaAltas = {"A00846007", "A01700026", "A01287161", "A01700009"};
    int costo;
    int casilla;
    bool resultado;

    titulo("Altas (Encadenamiento)", enc);
    for (int i = 0; i < listaAltas.size(); i++) {
        resultado = tablaEnc.InsertHash(listaAltas[i], costo);

        if (resultado == true) {
            cout << listaAltas[i] << ": insertada en casilla " << tablaEnc.h(listaAltas[i]) << ", " << costo << " comparaciones" << endl;
            enc << listaAltas[i] << ": insertada en casilla " << tablaEnc.h(listaAltas[i]) << ", " << costo << " comparaciones" << endl;\

        } else {
            cout << listaAltas[i] << ": rechazada, " << costo << " comparaciones" << endl;
            enc << listaAltas[i] << ": rechazada, " << costo << " comparaciones" << endl;
        }
    }

    titulo("Altas (Sondeo Lineal)", son);
    for (int i = 0; i < listaAltas.size(); i++) {
        casilla = tablaSon.Insert(listaAltas[i], costo);

        if (casilla != -1) {
            cout << listaAltas[i] << ": insertada en casilla " << casilla << ", " << costo << " sondeos" << endl;
            son << listaAltas[i] << ": insertada en casilla " << casilla << ", " << costo << " sondeos" << endl;

        } else {
            cout << listaAltas[i] << ": rechazada, " << costo << " sondeos" << endl;
            son << listaAltas[i] << ": rechazada, " << costo << " sondeos" << endl;
        }
    }
}

// Estadisticas

void estadisticas(TablaEncadenamiento &tablaEnc, TablaSondeoLineal &tablaSon, ofstream &enc, ofstream &son) {
    titulo("Estadisticas (Encadenamiento)", enc);
    tablaEnc.printEstadistica(enc);

    titulo("Estadisticas (Sondeo Lineal)", son);
    tablaSon.imprimirEstadisticas(son);
}

//Rehash

void rehash67(TablaEncadenamiento &tablaEnc, TablaSondeoLineal &tablaSon, ofstream &enc, ofstream &son) {
    tablaEnc.rehash(67);
    tablaSon.rehash(67);

    titulo("Rehash a 67 (Encadenamiento)", enc);
    tablaEnc.imprimir(enc);
    tablaEnc.printEstadistica(enc);

    titulo("Rehash a 67 (Sondeo Lineal)", son);
    tablaSon.imprimir(son);
    tablaSon.imprimirEstadisticas(son);
}

// comparar funciones hash (sin bajas)

void compararFunciones(vector<string> &matriculas) {
    int costo;
    int tamanos[2] = {31, 67};

    cout << endl << "----Funcion Hash-----" << endl;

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
}

// ----- Menu -----

int main() {
    // leer el csv
    vector<string> matriculas;
    ifstream csv("Students.csv");
    string matricula;

    if (csv.is_open() == false) {
        cout << "No se pudo abrir Students.csv" << endl;
        return 1;
    }

    while (csv >> matricula) {
        matriculas.push_back(matricula);
    }
    csv.close();

    ofstream enc("encadenamiento.out");
    ofstream son("sondeo.out");

    TablaEncadenamiento tablaEnc(31, 1);
    TablaSondeoLineal tablaSon(31, 1, false);
    TablaSondeoLineal tablaSinLapidas(31, 1, true);

    int hecho = 0; 
    int opcion = 0;

    while (opcion != 9) {
        cout<<endl;
        cout << "=========MENU==============" << endl;
        cout << "  1. Cargar Students.csv" << endl;
        cout << "  2. Bajas" << endl;
        cout << "  3. Busquedas" << endl;
        cout << "  4. Altas" << endl;
        cout << "  5. Estadisticas" << endl;
        cout << "  6. Rehash a 67" << endl;
        cout << "  7. Comparar funciones hash" << endl;
        cout << "  8. Hacer todo" << endl;
        cout << "  9. Salir" << endl;
        cout << "Opcion: ";

        if (!(cin >> opcion)) {
            cout << endl << "Se cerro la entrada. Fin del programa." << endl;
            break;
        }

        if (opcion < 1 || opcion > 9) {
            cout << "Opcion no valida: escribe un numero del 1 al 9." << endl;
            continue;
        }


        if (opcion >= 1 && opcion <= 6 && opcion != hecho + 1) {
            if (opcion <= hecho) {
                cout << "Esa opcion ya se hizo." << endl;
            } else {
                cout << "Primero haz la opcion " << hecho + 1 << "." << endl;
            }
            continue;
        }

        if (opcion == 8) {
            if (hecho == 6) {
                cout << "Ya se hizo todo." << endl;
                continue;
            }
            opcion = hecho + 1;   // empieza desde el que falta
            while (opcion <= 6) {
                if (opcion == 1) cargar(matriculas, tablaEnc, tablaSon, tablaSinLapidas, enc, son);
                if (opcion == 2) bajas(tablaEnc, tablaSon, tablaSinLapidas, enc, son);
                if (opcion == 3) busquedas(tablaEnc, tablaSon, tablaSinLapidas, enc, son);
                if (opcion == 4) altas(tablaEnc, tablaSon, enc, son);
                if (opcion == 5) estadisticas(tablaEnc, tablaSon, enc, son);
                if (opcion == 6) rehash67(tablaEnc, tablaSon, enc, son);
                hecho = opcion;
                opcion++;
            }
            opcion = 8;
            continue;
        }

        switch (opcion) {
            case 1: cargar(matriculas, tablaEnc, tablaSon, tablaSinLapidas, enc, son); break;
            case 2: bajas(tablaEnc, tablaSon, tablaSinLapidas, enc, son); break;
            case 3: busquedas(tablaEnc, tablaSon, tablaSinLapidas, enc, son); break;
            case 4: altas(tablaEnc, tablaSon, enc, son); break;
            case 5: estadisticas(tablaEnc, tablaSon, enc, son); break;
            case 6: rehash67(tablaEnc, tablaSon, enc, son); break;
            case 7: compararFunciones(matriculas); break;
            case 9: cout << "Hasta luego." << endl; break;
        }

        if (opcion >= 1 && opcion <= 6) {
            hecho = opcion;
        }
    }

    enc.close();
    son.close();
    return 0;
}
