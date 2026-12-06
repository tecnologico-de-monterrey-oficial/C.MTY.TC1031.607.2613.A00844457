#include <iostream>
#include <string>
#include <vector>

#include "Grafo.h"
using namespace std;

int aprobadas = 0;
int fallidas = 0;

void probar(bool condicion, string descripcion) {
    if (condicion) {
        cout << "[Ok]    " << descripcion << endl;
        aprobadas++;
    } else {
        cout << "[Falla] " << descripcion << endl;
        fallidas++;
    }
}

// lista de inidces --> nombre
vector<string> nombres(Grafo &grafo, vector<int> indices) {
    vector<string> lista;
    for (int i = 0; i < (int)indices.size(); i++) {
        lista.push_back(grafo.nombre(indices[i]));
    }
    return lista;
}

int main() {
    // ---------------- Normalizacion ------------
    cout << "== Normalizacion ==" << endl;
    probar(normalizar("Málaga") == "malaga", "Málaga -> malaga");
    probar(normalizar("Östersund") == "ostersund", "Östersund -> ostersund");
    probar(normalizar("MALAGA") == "malaga", "MALAGA -> malaga");

    // ------------ Tabla hash ----------------
    cout << endl << "Tabla hash ===========" << endl;
    HashTable tabla;
    vector<string> ciudades = {"lisboa", "madrid", "paris", "roma", "berlin", "viena", "praga", "oslo", "dublin"};

    for (int i = 0; i < 8; i++) {
        tabla.insert(ciudades[i], i);
    }
    probar(tabla.getM() == 11, "Tamano de la tabla con 8 claves");
    probar(tabla.getRehashes() == 0, "Sin rehash");

    tabla.insert(ciudades[8], 8);
    probar(tabla.getM() == 23, "Tamano de la tabla con 9 claves");
    probar(tabla.getRehashes() == 1, "Se hizo un rehash");
    probar(tabla.search("paris") == 2, "encuentra paris despues del rehash");
    probar(tabla.search("nada") == -1, "una clave que no existe regresa -1");

    // ---------------- Min-heap ----------------
    cout << endl << "Min-heap ===========" << endl;
    MinHeap heap;
    vector<int> valores = {50, 20, 70, 10, 40};
    for (int i = 0; i < (int)valores.size(); i++) {
        heap.push({valores[i], 0});
    }
    vector<int> salida;
    while (!heap.empty()) {
        salida.push_back(heap.pop().dist);
    }
    vector<int> esperado = {10, 20, 40, 50, 70};
    probar(salida == esperado, "el heap saca de menor a mayor");

    //Grafo dirigido
    Grafo grafo;
    int avila = grafo.agregarCiudad("Ávila");
    int burgos = grafo.agregarCiudad("Burgos");
    int cadiz = grafo.agregarCiudad("Cádiz");
    int denia = grafo.agregarCiudad("Dénia");
    int elche = grafo.agregarCiudad("Elche");
    int ferrol = grafo.agregarCiudad("Ferrol");
    int girona = grafo.agregarCiudad("Girona");

    // destino
    grafo.agregarArista(avila, {burgos, 60, 100, 90, 110});
    grafo.agregarArista(avila, {cadiz, 200, 150, 60, 160});
    grafo.agregarArista(avila, {girona, -1, -1, 30, 30});
    grafo.agregarArista(burgos, {cadiz, 30, 40, -1, -1});
    grafo.agregarArista(burgos, {denia, -1, -1, 50, 70});
    grafo.agregarArista(cadiz, {denia, 20, 30, 40, 50});
    grafo.agregarArista(denia, {elche, 10, 20, 15, 25});
    grafo.agregarArista(elche, {avila, 100, 300, -1, -1});
    grafo.agregarArista(ferrol, {avila, -1, -1, 10, 10});
    grafo.ordenarVecinos();

    cout << endl << "Grafo: busqueda y orden =======" << endl;
    probar(grafo.buscar("AVILA") == avila, "Buscar AVILA");
    probar(grafo.buscar("avila") == avila, "Buscar avila");
    vector<string> orden = {"Ávila", "Burgos", "Cádiz", "Dénia", "Elche", "Ferrol", "Girona"};
    probar(nombres(grafo, grafo.ciudadesOrdenadas()) == orden, "orden alfabetico correcto");

    cout << endl << "BFS y DFS desde Ávila ======" << endl;
    vector<int> nivel;
    vector<int> ordenBFS = grafo.bfs(avila, nivel);
    vector<string> esperadoBFS = {"Ávila", "Burgos", "Cádiz", "Girona", "Dénia", "Elche"};
    probar(nombres(grafo, ordenBFS) == esperadoBFS, "Recorrido BFS");

    probar(nivel[girona] == 1, "Girona: nivel 1");
    probar(nivel[denia] == 2, "Denia: nivel 2");
    probar(nivel[elche] == 3, "Elche: nivel 3");
    probar(nivel[ferrol] == -1, "No se llega a Ferrol");

    vector<string> esperadoDFS = {"Ávila", "Burgos", "Cádiz", "Dénia", "Elche", "Girona"};
    probar(nombres(grafo, grafo.dfs(avila)) == esperadoDFS, "Recorrido DFS");

    cout << endl << "Dijkstra Ávila -> Elche =====" << endl;
    ResultadoDijkstra cortaTren = grafo.dijkstra(avila, elche, true, true);
    probar(cortaTren.hayRuta, "Hay ruta en tren");
    probar(cortaTren.km == 190, "Distancia en tren: 190 km");
    probar(cortaTren.minutos == 120, "Tiempo en tren: 120 min");
    probar(cortaTren.tramos == 4, "Tramos: 4");

    probar(cortaTren.push == 6, "Push: 6");
    probar(cortaTren.pop == 6, "Pop: 6");
    probar(cortaTren.descartados == 1, "Descartados: 1");
    probar(cortaTren.relajaciones == 5, "Relajaciones: 5");

    ResultadoDijkstra cortaCarro = grafo.dijkstra(avila, elche, false, true);
    vector<string> rutaCorta = {"Ávila", "Burgos", "Dénia", "Elche"};
    probar(cortaCarro.km == 205, "Carro por km: 205 km");
    probar(nombres(grafo, cortaCarro.ruta) == rutaCorta, "Ruta mas corta en carro");

    ResultadoDijkstra rapidaCarro = grafo.dijkstra(avila, elche, false, false);
    vector<string> rutaRapida = {"Ávila", "Cádiz", "Dénia", "Elche"};
    probar(rapidaCarro.minutos == 115, "Carro por minutos: 115 min");
    probar(nombres(grafo, rapidaCarro.ruta) == rutaRapida, "Ruta mas rapida en carro");

    cout << endl << "Grafo dirigido y casos sin ruta =======" << endl;
    probar(grafo.dijkstra(elche, avila, true, true).km == 300, "Elche -> Ávila en tren: 300 km");
    probar(!grafo.dijkstra(avila, ferrol, true, true).hayRuta, "No hay ruta a Ferrol en tren");
    probar(!grafo.dijkstra(avila, ferrol, false, true).hayRuta, "No hay ruta a Ferrol en carro");
    probar(!grafo.dijkstra(avila, girona, true, true).hayRuta, "No hay ruta a Girona en tren");
    probar(grafo.dijkstra(avila, girona, false, true).hayRuta, "Hay ruta a Girona en carro");

    cout << endl << aprobadas << " aprobadas, " << fallidas << " fallidas" << endl;
    return 0;
}