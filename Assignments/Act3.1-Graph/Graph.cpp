#include <iostream>
using namespace std;

#include "Graph.h"
#include "Edge.h"

// lee un texto completo (permite espacios, como "San Pedro")
string leerTexto(string mensaje) {
    string texto;
    cout << mensaje;
    getline(cin >> ws, texto);
    return texto;
}


int main() {
    Graph<string> graph;

    graph.addVertex("Ana");
    graph.addVertex("Beto");
    graph.addVertex("Caro");
    graph.addVertex("Dani");
    graph.addVertex("Eli");
    graph.addVertex("Fer");
    graph.addVertex("Gabo");
    graph.addVertex("Hugo");
    graph.addVertex("Iris");

    auto addEdge = [&graph](string source, string target, int weight) {
        Edge<string> edge;
        edge.source = source;
        edge.target = target;
        edge.weight = weight;
        graph.addEdge(edge);
    };

    addEdge("Ana", "Beto", 1);
    addEdge("Ana", "Dani", 1);
    addEdge("Beto", "Caro", 1);
    addEdge("Beto", "Dani", 1);
    addEdge("Caro", "Eli", 1);
    addEdge("Caro", "Fer", 1);
    addEdge("Dani", "Eli", 1);
    addEdge("Dani", "Gabo", 1);
    addEdge("Eli", "Hugo", 1);
    addEdge("Fer", "Iris", 1);
    addEdge("Gabo", "Hugo", 1);
    addEdge("Hugo", "Iris", 1);

    graph.print();

    // ===== Menu =====
    int opcion = -1;

    while (opcion != 0) {
        cout << "\n===== MENU GRAPH (lista) =====" << endl;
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
            // si algo falla  mostrar error
            cout << "Error: " << e.what() << endl;
        }
    }

    return 0;
}
