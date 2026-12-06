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
    cout << endl << "== Tabla hash ==" << endl;
    HashTable tabla;
    vector<string> ciudades = {"lisboa", "madrid", "paris", "roma", "berlin", "viena", "praga", "oslo", "dublin"};

    for (int i = 0; i < 8; i++) {
        tabla.insert(ciudades[i], i);
    }
    probar(tabla.getM() == 11 && tabla.getRehashes() == 0, "8 claves: alfa = 0.727, sin rehash");

    tabla.insert(ciudades[8], 8);
    probar(tabla.getM() == 23 && tabla.getRehashes() == 1, "9 claves: alfa = 0.818 > 0.75, rehash a 23");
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
    probar(salida == vector<int>({10, 20, 40, 50, 70}), "el heap saca de menor a mayor");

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
    probar(grafo.buscar("AVILA") == avila && grafo.buscar("avila") == avila, "AVILA y avila encuentran Ávila");
    probar(nombres(grafo, grafo.ciudadesOrdenadas()) == vector<string>({"Ávila", "Burgos", "Cádiz", "Dénia", "Elche", "Ferrol", "Girona"}), "orden alfabetico correcto");

    cout << endl << "BFS y DFS desde Ávila ======" << endl;
    vector<int> nivel;
    vector<int> ordenBFS = grafo.bfs(avila, nivel);
    probar(nombres(grafo, ordenBFS) == vector<string>({"Ávila", "Burgos", "Cádiz", "Girona", "Dénia", "Elche"}),"BFS: Ávila, Burgos, Cádiz, Girona, Dénia, Elche");
    probar(nivel[girona] == 1 && nivel[denia] == 2 && nivel[elche] == 3 && nivel[ferrol] == -1, "niveles: Girona 1, Dénia 2, Elche 3, Ferrol no se alcanza");
    probar(nombres(grafo, grafo.dfs(avila)) ==vector<string>({"Ávila", "Burgos", "Cádiz", "Dénia", "Elche", "Girona"}),"DFS: Ávila, Burgos, Cádiz, Dénia, Elche, Girona");

    cout << endl << "Dijkstra Ávila -> Elche =====" << endl;
    ResultadoDijkstra cortaTren = grafo.dijkstra(avila, elche, true, true);
    probar(cortaTren.hayRuta && cortaTren.km == 190 && cortaTren.minutos == 120 && cortaTren.tramos == 4,"tren por km: 190 km, 2:00 h, 4 tramos");
    probar(cortaTren.push == 6 && cortaTren.pop == 6 && cortaTren.descartados == 1 && cortaTren.relajaciones == 5, "contadores: push 6, pop 6, descartados 1, relajaciones 5");

    ResultadoDijkstra cortaCarro = grafo.dijkstra(avila, elche, false, true);
    probar(cortaCarro.km == 205 && nombres(grafo, cortaCarro.ruta) == vector<string>({"Ávila", "Burgos", "Dénia", "Elche"}), "carro por km: Ávila -> Burgos -> Dénia -> Elche, 205 km");

    ResultadoDijkstra rapidaCarro = grafo.dijkstra(avila, elche, false, false);
    probar(rapidaCarro.minutos == 115 && nombres(grafo, rapidaCarro.ruta) == vector<string>({"Ávila", "Cádiz", "Dénia", "Elche"}), "carro por minutos: Ávila -> Cádiz -> Dénia -> Elche, 1:55 h");

    cout << endl << "Grafo dirigido y casos sin ruta =======" << endl;
    probar(grafo.dijkstra(elche, avila, true, true).km == 300, "Elche -> Ávila en tren: 300 km (la ida mide 190)");
    probar(!grafo.dijkstra(avila, ferrol, true, true).hayRuta && !grafo.dijkstra(avila, ferrol, false, true).hayRuta,  "Ávila -> Ferrol: no hay ruta por ningun medio");
    probar(!grafo.dijkstra(avila, girona, true, true).hayRuta &&  grafo.dijkstra(avila, girona, false, true).hayRuta,"Ávila -> Girona: no hay ruta en tren, en carro si");

    cout << endl << aprobadas << " aprobadas, " << fallidas << " fallidas" << endl;
    return 0;
}