// main.cpp - Evidencia 4: rutas entre ciudades de Europa
// Compilar: g++ -std=c++17 -o app main.cpp
// Ejecutar: ./app
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include "Grafo.h"
using namespace std;

// Un renglon valido del archivo
struct Ruta {
    string origen;
    string destino;
    int trenMin;
    int trenKm;
    int carroMin;
    int carroKm;
};

Grafo grafo;
vector<Ruta> rutas;

// ---------------- Funciones de apoyo ----------------

string quitarEspacios(string texto) {
    while (!texto.empty() && (texto[0] == ' ' || texto[0] == '\r' || texto[0] == '\t')) {
        texto.erase(0, 1);
    }
    while (!texto.empty() && (texto.back() == ' ' || texto.back() == '\r' || texto.back() == '\t')) {
        texto.pop_back();
    }
    return texto;
}

vector<string> separar(string linea) {
    vector<string> campos;
    string actual = "";
    for (int i = 0; i < (int)linea.size(); i++) {
        if (linea[i] == ',') {
            campos.push_back(quitarEspacios(actual));
            actual = "";
        } else {
            actual += linea[i];
        }
    }
    campos.push_back(quitarEspacios(actual));
    return campos;
}

bool sonDigitos(string texto) {
    if (texto.empty()) {
        return false;
    }
    for (int i = 0; i < (int)texto.size(); i++) {
        if (texto[i] < '0' || texto[i] > '9') {
            return false;
        }
    }
    return true;
}

// minutos totales
int leerTiempo(string texto) {
    size_t pos = texto.find(':');
    if (pos == string::npos) {
        return -1;
    }
    string horas = texto.substr(0, pos);
    string minutos = texto.substr(pos + 1);
    if (!sonDigitos(horas) || !sonDigitos(minutos) || minutos.size() != 2 || stoi(minutos) > 59) {
        return -1;
    }

    if (horas.size() > 7) {
        return -1;
    }
    int h = stoi(horas);
    int min = stoi(minutos);
    return h * 60 + min;
}


int leerDistancia(string texto) {
    if (!sonDigitos(texto) || texto.size() > 7) {
        return -1;
    }
    int km = stoi(texto);
    if (km <= 0) {
        return -1;
    }
    return km;
}


string rellenar(string texto, int ancho) {
    int letras = 0;
    for (int i = 0; i < (int)texto.size(); i++) {
        unsigned char letra = texto[i];
        // Los bytes de continuacion UTF-8 van de 128 a 191
        if (letra < 128 || letra > 191) {
            letras++;
        }
    }
    while (letras < ancho) {
        texto += " ";
        letras++;
    }
    return texto;
}

string leerLinea(string mensaje) {
    cout << mensaje;
    string texto;
    if (!getline(cin, texto)) {
        cout << endl << "Fin de la entrada." << endl;
        exit(0);
    }
    return quitarEspacios(texto);
}

// Pide una ciudad hasta que exista
int pedirCiudad(string mensaje, string tipo) {
    while (true) {
        string nombre = leerLinea(mensaje);
        int indice = grafo.buscar(nombre);
        if (nombre == "") {
            cout << "  No escribiste nada, intenta otra vez." << endl;
        } else if (indice == -1) {
            cout << "  La ciudad de " << tipo << " \"" << nombre << "\" no existe." << endl;
        } else {
            return indice;
        }
    }
}

// ---------------- B.1 Lectura del archivo ----------------

void cargarArchivo(string nombreArchivo) {
    ifstream archivo(nombreArchivo);
    if (!archivo) {
        cout << "No se pudo abrir " << nombreArchivo << endl;
        return;
    }

    string linea;
    getline(archivo, linea);
    int numLinea = 1;
    int descartados = 0;

    while (getline(archivo, linea)) {
        numLinea++;
        vector<string> c = separar(linea);
        string motivo = "";
        int trenMin = -1;
        int trenKm = -1;
        int carroMin = -1;
        int carroKm = -1;

        if (c.size() != 6) {
            motivo = "no tiene  6 campos";
        } else if (c[0] == "" || c[1] == "") {
            motivo = "la ciudad de origen o de destino viene vacia";
        } else if (normalizar(c[0]) == normalizar(c[1])) {
            motivo = "origen y destino son la misma ciudad";
        } else {
            bool hayTren = c[2] != "" || c[3] != "";
            bool hayCarro = c[4] != "" || c[5] != "";
            if (hayTren) {
                trenMin = leerTiempo(c[2]);
                trenKm = leerDistancia(c[3]);
            }
            if (hayCarro) {
                carroMin = leerTiempo(c[4]);
                carroKm = leerDistancia(c[5]);
            }

            if (!hayTren && !hayCarro) {
                motivo = "vienen vacios los datos de tren y de carro";
            } else if ((hayTren && trenMin == -1) || (hayCarro && carroMin == -1)) {
                motivo = "un tiempo no tiene formato h:mm";
            } else if ((hayTren && trenKm == -1) || (hayCarro && carroKm == -1)) {
                motivo = "una distancia no es un entero positivo";
            } else {
                int origen = grafo.buscar(c[0]);
                int destino = grafo.buscar(c[1]);
                if (origen != -1 && destino != -1 && grafo.existeArista(origen, destino)) {
                    motivo = "conexion repetida " + c[0] + " -- " + c[1];
                }
            }
        }

        if (motivo != "") {
            cout << "  Linea " << numLinea << ": " << motivo << endl;
            descartados++;
            continue;
        }

        rutas.push_back({c[0], c[1], trenMin, trenKm, carroMin, carroKm});
        int origen = grafo.agregarCiudad(c[0]);
        int destino = grafo.agregarCiudad(c[1]);
        grafo.agregarArista(origen, {destino, trenMin, trenKm, carroMin, carroKm});
    }
    grafo.ordenarVecinos();

    cout << endl << "Renglones leidos     : " << numLinea - 1 << endl;
    cout << "Renglones validos    : " << rutas.size() << endl;
    cout << "Renglones descartados: " << descartados << endl;
    cout << "Ciudades             : " << grafo.numCiudades() << endl;
    grafo.getTabla().imprimirEstadisticas();
}

// ---------------- Opcion 1 ----------------

void ordenAlfabetico() {
    string prediccion = leerLinea("En que posicion quedaran Malaga y Ostersund? ");
    string prediccionString = leerLinea("Que pasaria si compararas los string sin normalizar? ");

    int malaga = grafo.buscar("malaga");
    int ostersund = grafo.buscar("ostersund");
    long long comparaciones;
    vector<int> orden = grafo.ciudadesOrdenadas(comparaciones);
    ofstream salida("output602-1.out");

    for (int i = 0; i < (int)orden.size(); i++) {
        cout << (4) << i + 1 << ". " << grafo.nombre(orden[i]) << endl;
        salida << grafo.nombre(orden[i]) << endl;
        if (orden[i] == malaga || orden[i] == ostersund) {
            cout << "   " << grafo.nombre(orden[i]) << " quedo en la posicion " << i + 1 << endl;
        }
    }
    cout << "Algoritmo: Merge Sort" << endl;
    cout << "Ciudades: " << orden.size() << endl;
    cout << "Comparaciones: " << comparaciones << endl;
    cout << "Tu prediccion: " << prediccion << endl;
    cout << "Comparacion sin normalizar: " << prediccionString << endl;
}

// ---------------- Opcion 2 ----------------

// "tren 3:19 650 km" o "tren -" si no hay conexion
string textoMedio(string medio, int minutos, int km) {
    if (km == -1) {
        return medio + " --";
    }
    return medio + " " + formatoTiempo(minutos) + " " + to_string(km) + " km";
}

void listaAdyacencias() {
    ofstream salida("output602-2.out");
    vector<int> orden = grafo.ciudadesOrdenadas();

    for (int i = 0; i < (int)orden.size(); i++) {
        string linea = grafo.nombre(orden[i]) + " -> ";
        vector<Arista> vecinos = grafo.vecinos(orden[i]);
        if (vecinos.empty()) {
            linea += "-";
        }
        for (int j = 0; j < (int)vecinos.size(); j++) {
            Arista a = vecinos[j];
            if (j > 0) {
                linea += ", ";
            }
            linea += grafo.nombre(a.destino) + " (" + textoMedio("tren", a.trenMin, a.trenKm) +
                     " | " + textoMedio("carro", a.carroMin, a.carroKm) + ")";
        }
        cout << linea << endl;
        salida << linea << endl;
    }
    grafo.getTabla().imprimirEstadisticas();
}

// ---------------- Opcion 3 ----------------

// Escribe el recorrido en pantalla y en el archivo, y al final las no alcanzables
void mostrarRecorrido(string nombre, string archivo, vector<int> orden, vector<int> nivel) {
    ofstream salida(archivo);
    vector<bool> visitado(grafo.numCiudades(), false);

    cout << endl << nombre << endl;
    for (int i = 0; i < (int)orden.size(); i++) {
        int ciudad = orden[i];
        visitado[ciudad] = true;
        salida << grafo.nombre(ciudad) << endl;
        if (nivel.empty()) {
            cout << (4) << i + 1 << "  " << grafo.nombre(ciudad) << endl;
        } else {
            cout << "  " << rellenar(grafo.nombre(ciudad), 25) << "nivel " << nivel[ciudad] << endl;
        }
    }

    vector<int> faltan = grafo.noAlcanzables(visitado);
    string texto = "No alcanzables: ";
    if (faltan.empty()) {
        texto += "-";
    }
    for (int i = 0; i < (int)faltan.size(); i++) {
        if (i > 0) {
            texto += ", ";
        }
        texto += grafo.nombre(faltan[i]);
    }
    cout << texto << endl;
    salida << texto << endl;
}

void recorridos() {
    int inicio = pedirCiudad("Ciudad de inicio: ", "inicio");
    vector<int> nivel;
    vector<int> ordenBFS = grafo.bfs(inicio, nivel);
    mostrarRecorrido("BFS", "output602-3.out", ordenBFS, nivel);

    vector<int> ordenDFS = grafo.dfs(inicio);
    vector<int> sinNivel;
    mostrarRecorrido("DFS", "output602-4.out", ordenDFS, sinNivel);
}

// ---------------- Opcion 4 ----------------

void mostrarResultado(string titulo, ResultadoDijkstra r, string medio, int origen, int destino) {
    cout << endl << titulo << endl;
    if (!r.hayRuta) {
        cout << "  No hay ruta en " << medio << " de " << grafo.nombre(origen) << " a "<< grafo.nombre(destino) << endl;

    } else {
        cout << "  Ruta      : ";
        for (int i = 0; i < (int)r.ruta.size(); i++) {
            if (i > 0) {
                cout << " -> ";
            }
            cout << grafo.nombre(r.ruta[i]);
        }
        cout << endl << "  Distancia : " << r.km << " km" << endl;
        cout << "  Tiempo    : " << formatoTiempo(r.minutos) << " h" << endl;
        cout << "  Tramos    : " << r.tramos << endl;
    }
    cout << "  Contadores: push " << r.push << ", pop " << r.pop << ", pop descartados "
         << r.descartados << ", relajaciones " << r.relajaciones << endl;
}

void rutasCiudades() {
    int origen = pedirCiudad("Ciudad de origen: ", "origen");
    int destino = pedirCiudad("Ciudad de destino: ", "destino");
    while (origen == destino) {
        cout << "  Son la misma ciudad, elige otro destino." << endl;
        destino = pedirCiudad("Ciudad de destino: ", "destino");
    }

    string prediccion1 = leerLinea("Prediccion: la ruta mas corta y la mas rapida seran la misma? ");
    string prediccion2 = leerLinea("Prediccion: sera mas rapido el tren o el carro? ");

    ResultadoDijkstra cortaTren = grafo.dijkstra(origen, destino, true, true);
    ResultadoDijkstra rapidaTren = grafo.dijkstra(origen, destino, true, false);
    ResultadoDijkstra cortaCarro = grafo.dijkstra(origen, destino, false, true);
    ResultadoDijkstra rapidaCarro = grafo.dijkstra(origen, destino, false, false);

    mostrarResultado("TREN - mas corta (km)", cortaTren, "tren", origen, destino);
    mostrarResultado("TREN - mas rapida (minutos)", rapidaTren, "tren", origen, destino);
    mostrarResultado("CARRO - mas corta (km)", cortaCarro, "carro", origen, destino);
    mostrarResultado("CARRO - mas rapida (minutos)", rapidaCarro, "carro", origen, destino);

    cout << endl;
    if (!cortaTren.hayRuta && !cortaCarro.hayRuta) {
        cout << "No existe ninguna ruta, ni en tren ni en carro." << endl;
    }
    if (cortaTren.hayRuta && cortaTren.ruta != rapidaTren.ruta) {
        cout << "En tren, la ruta mas corta y la mas rapida son DIFERENTES." << endl;
    }
    if (cortaCarro.hayRuta && cortaCarro.ruta != rapidaCarro.ruta) {
        cout << "En carro, la ruta mas corta y la mas rapida son DIFERENTES." << endl;
    }
    if (rapidaTren.hayRuta && rapidaCarro.hayRuta) {
        if (rapidaTren.minutos < rapidaCarro.minutos) {
            cout << "Es mas rapido el tren." << endl;
        } else if (rapidaCarro.minutos < rapidaTren.minutos) {
            cout << "Es mas rapido el carro." << endl;
        } else {
            cout << "Tren y carro tardan lo mismo." << endl;
        }
    }
    cout << "Tus predicciones: \"" << prediccion1 << "\" y \"" << prediccion2 << "\"" << endl;
}

// ---------------- Opcion 6: experimento B.3 ----------------

void experimentoHash() {
    string prediccion1 = leerLinea("Que tan larga crees que sera la lista mayor con la funcion polinomial? ");
    string prediccion2 = leerLinea("con la funcion del primer caracter? ");

    HashTable polinomial(false);
    HashTable porLetra(true);
    for (int i = 0; i < grafo.numCiudades(); i++) {
        polinomial.insert(grafo.clave(i), i);
        porLetra.insert(grafo.clave(i), i);
    }

    cout << fixed << setprecision(3);
    cout << rellenar("", 24) << (10) << "Polinomial" << (18) << "Primer caracter" << endl;
    cout << rellenar("m final", 24) << (10) << polinomial.getM() << (18) << porLetra.getM() << endl;
    cout << rellenar("alfa", 24) << (10) << polinomial.getAlfa() << (18) << porLetra.getAlfa() << endl;
    cout << rellenar("Casillas vacias", 24) << (10) << polinomial.casillasVacias() << (18) << porLetra.casillasVacias() << endl;
    cout << rellenar("Lista mas larga", 24) << (10) << polinomial.listaMayor() << (18) << porLetra.listaMayor() << endl;
    cout << rellenar("Comparaciones promedio", 24) << (10) << polinomial.promedioComparaciones() << (18) << porLetra.promedioComparaciones() << endl;
    cout << "Tus predicciones: " << prediccion1 << " y " << prediccion2 << endl;
}

// ---------------- Menu ----------------

int main() {
    cargarArchivo("EuropeCities2026.csv");

    while (true) {
        cout << endl << "===== MENU =====" << endl;
        cout << "1. Ciudades en orden alfabetico" << endl;
        cout << "2. Lista de adyacencias" << endl;
        cout << "3. Recorridos del grafo" << endl;
        cout << "4. Rutas entre dos ciudades" << endl;
        cout << "5. Salir" << endl;
        cout << "6. Experimento B.3 (funciones hash)" << endl;
        string opcion = leerLinea("Opcion: ");

        if (opcion == "5") {
            break;
        } else if (opcion != "1" && opcion != "2" && opcion != "3" && opcion != "4" && opcion != "6") {
            cout << "Opcion invalida, escribe un numero del 1 al 6." << endl;

        } else if (grafo.numCiudades() == 0 || (opcion == "4" && grafo.numCiudades() < 2)) {
            cout << "No hay suficientes ciudades cargadas." << endl;

        } else if (opcion == "1") {
            ordenAlfabetico();

        } else if (opcion == "2") {
            listaAdyacencias();

        } else if (opcion == "3") {
            recorridos();

        } else if (opcion == "4") {
            rutasCiudades();

        } else if (opcion == "6") {
            experimentoHash();
        }
    }
    return 0;
}