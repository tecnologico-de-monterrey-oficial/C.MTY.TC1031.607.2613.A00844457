// Allison Charlize Arriaza Chachagua 
//A00844457

#include <iostream>
#include "GraphM.h"
using namespace std;

// Como GraphM es dirigido, para un grafo no dirigido
// agregamos la arista en ambos sentidos
void addUndirectedEdge(GraphM<string> &graph, string a, string b, int weight) {
    graph.addEdge(a, b, weight);
    graph.addEdge(b, a, weight);
}

// lee un texto completo (permite espacios, como "San Pedro")
string leerTexto(string mensaje) {
    string texto;
    cout << mensaje;
    getline(cin >> ws, texto);
    return texto;
}


int main() {
    GraphM<string> graph;

    // Vertices
    graph.addVertex("Aeropuerto");
    graph.addVertex("Valle");
    graph.addVertex("Centro");
    graph.addVertex("Tec");
    graph.addVertex("Cumbres");
    graph.addVertex("San Pedro");
    graph.addVertex("Escobedo");
    graph.addVertex("Fundidora");

    // Aristas
    addUndirectedEdge(graph, "Aeropuerto", "Centro", 32);
    addUndirectedEdge(graph, "Aeropuerto", "Fundidora", 25);
    addUndirectedEdge(graph, "Aeropuerto", "Escobedo", 30);
    addUndirectedEdge(graph, "Valle", "Centro", 17);
    addUndirectedEdge(graph, "Valle", "Tec", 14);
    addUndirectedEdge(graph, "Valle", "San Pedro", 6);
    addUndirectedEdge(graph, "Centro", "Tec", 38);
    addUndirectedEdge(graph, "Centro", "Fundidora", 10);
    addUndirectedEdge(graph, "Centro", "Escobedo", 25);
    addUndirectedEdge(graph, "Centro", "Cumbres", 22);
    addUndirectedEdge(graph, "Cumbres", "Escobedo", 20);
    addUndirectedEdge(graph, "Cumbres", "San Pedro", 25);
    addUndirectedEdge(graph, "Tec", "Fundidora", 15);

    graph.print();

    // ===== Menu =====
    int opcion = -1;

    while (opcion != 0) {
        cout << "\n===== MENU GRAPHM (matriz) =====" << endl;
        cout << "1. Agregar vertice" << endl;
        cout << "2. Agregar arco" << endl;
        cout << "3. Eliminar vertice" << endl;
        cout << "4. Eliminar arco" << endl;
        cout << "5. Imprimir grafo" << endl;
        cout << "6. BFS" << endl;
        cout << "7. DFS" << endl;
        cout << "8. Dijkstra" << endl;
        cout << "0. Salir" << endl;
        cout << "Opcion: ";
        cin >> opcion;

        try {
            if (opcion == 1) {
                string vertice = leerTexto("Vertice a agregar: ");
                graph.addVertex(vertice);
                cout << "Vertice agregado" << endl;
            }
            else if (opcion == 2) {
                Edge<string> edge;
                edge.source = leerTexto("Origen: ");
                edge.target = leerTexto("Destino: ");
                cout << "Peso: ";
                cin >> edge.weight;
                graph.addEdge(edge);
                cout << "Arco agregado" << endl;
            }
            else if (opcion == 3) {
                string vertice = leerTexto("Vertice a eliminar: ");
                graph.removeVertex(vertice);
                cout << "Vertice eliminado" << endl;
            }
            else if (opcion == 4) {
                Edge<string> edge;
                edge.source = leerTexto("Origen: ");
                edge.target = leerTexto("Destino: ");
                graph.removeEdge(edge);
                cout << "Arco eliminado" << endl;
            }
            else if (opcion == 5) {
                graph.print();
            }
            else if (opcion == 6) {
                string vertice = leerTexto("Vertice inicial: ");
                graph.BFS(vertice);
            }
            else if (opcion == 7) {
                string vertice = leerTexto("Vertice inicial: ");
                graph.DFS(vertice);
            }
            else if (opcion == 8) {
                string vertice = leerTexto("Vertice inicial: ");
                graph.dijkstra(vertice);
            }
            else if (opcion == 0) {
                cout << "Adios!" << endl;
            }
            else {
                cout << "Opcion no valida" << endl;
            }
        } catch (exception &e) {
            // si algo falla (vértice que no existe, etc.) mostramos el error
            cout << "Error: " << e.what() << endl;
        }
    }

    return 0;
}
