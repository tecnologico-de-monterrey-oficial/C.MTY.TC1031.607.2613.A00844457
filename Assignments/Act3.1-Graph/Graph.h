
#ifndef Graph_h
#define Graph_h
 
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <queue>
#include <stack>
#include <climits>
#include <stdexcept>
#include "Edge.h"
using namespace std;
 
template <typename T>
class Graph {
private:
    vector<T> vertices;
    vector< vector< Edge<T> > > adjList;
    int findVertex(T vertex);
    int size;
public:
    Graph() {};
    Graph(vector<T> listaVertices, vector< Edge<T> > listaArcos);
    void addVertex(T vertex);
    void addEdge(Edge<T> edge);
    void removeVertex(T vertex);
    void removeEdge(Edge<T> edge);
    void print();
    void BFS(T vertex);
    void DFS(T vertex);
    void dijkstra(T vertex);
};
 
// constructor con una lista de vértices y una lista de arcos
template <typename T>
Graph<T>::Graph(vector<T> listaVertices, vector< Edge<T> > listaArcos) {
    // agregamos cada vértice de la lista
    for (int i = 0; i < (int)listaVertices.size(); i++) {
        addVertex(listaVertices[i]);
    }
    // agregamos cada arco de la lista
    for (int i = 0; i < (int)listaArcos.size(); i++) {
        addEdge(listaArcos[i]);
    }
}
 
template <typename T>
int Graph<T>::findVertex(T vertex) {
    // Busca el vértice y devuelve su posición dentro del vector.
    auto it = find(vertices.begin(), vertices.end(), vertex);
    if (it != vertices.end()) {
        return it - vertices.begin();
    }
    return -1;
}
 
template <typename T>
void Graph<T>::addVertex(T vertex) {
    if (findVertex(vertex) == -1) {
        vertices.push_back(vertex);
        adjList.push_back(vector< Edge<T> >());
    } else {
        throw invalid_argument("el vértice ya existe");
    }
}
 
template <typename T>
void Graph<T>::addEdge(Edge<T> edge) {
    int sourceIndex = findVertex(edge.source);
    int targetIndex = findVertex(edge.target);
 
    if (sourceIndex == -1 || targetIndex == -1) {
        throw invalid_argument("La fuente o el destino no existen");
    }
 
    adjList[sourceIndex].push_back(edge);
}
 
// elimina un vértice y todos los arcos donde aparece
template <typename T>
void Graph<T>::removeVertex(T vertex) {
    int index = findVertex(vertex);
    if (index == -1) {
        throw invalid_argument("El vértice no existe");
    }
    // borrar el vértice y su lista de arcos (los arcos que salen de él)
    vertices.erase(vertices.begin() + index);
    adjList.erase(adjList.begin() + index);

    // borrar  los arcos de los demás vértices que llegan al vértice borrado
    for (int i = 0; i < (int)adjList.size(); i++) {
        int j = 0;

        while (j < (int)adjList[i].size()) {
            if (adjList[i][j].target == vertex) {
                adjList[i].erase(adjList[i].begin() + j);

            } else {
                j++;

            }
        }
  
    }
}
 
// elimina arco
template <typename T>
void Graph<T>::removeEdge(Edge<T> edge) {
    int sourceIndex = findVertex(edge.source);
    if (sourceIndex == -1) {
        throw invalid_argument("La fuente no existe");
    }

    // buscar el arco en la lista de la fuente
    for (int j = 0; j < (int)adjList[sourceIndex].size(); j++) {
        if (adjList[sourceIndex][j].target == edge.target) {
            adjList[sourceIndex].erase(adjList[sourceIndex].begin() + j);
            return;
        }
    }

    throw invalid_argument("El arco no existe");
}
 
template <typename T>
void Graph<T> :: BFS (T vertex){
    vector<bool> status(vertices.size(), false);
    queue<int> q;

    int index = findVertex(vertex);

    if(index != -1){
        q.push(index);
        status[index] = true;

        while(!q.empty()){
            index = q.front();
            cout << vertices[index] << " ";
            q.pop();

            for (auto neighbor : adjList[index]){
                int neighborIndex = findVertex(neighbor.target);

                // asumir que existe
                if(!status[neighborIndex]){
                    q.push(neighborIndex);
                    status[neighborIndex] = true;
                }
 
            }
        }
 
        cout << endl;
    } else {
        throw invalid_argument("El vértice no existe");
    }
 
}
 
// igual que BFS, pero con una pila en lugar de una fila
template <typename T>
void Graph<T>::DFS(T vertex) {
    vector<bool> status(vertices.size(), false);
    stack<int> s;
    int index = findVertex(vertex);
    if (index != -1) {
        s.push(index);
        while (!s.empty()) {
            index = s.top();
            s.pop();
            // solo lo visitamos si no lo habíamos visitado
            if (!status[index]) {
                status[index] = true;
                cout << vertices[index] << " ";
                for (auto neighbor : adjList[index]) {
                    int neighborIndex = findVertex(neighbor.target);
                    if (!status[neighborIndex]) {
                        s.push(neighborIndex);
                    }
                }
            }
        }
        cout << endl;

    } else {
        throw invalid_argument("El vértice no existe");
    }
}
 
// camino más corto del vértice inicial a todos los demás
template <typename T>
void Graph<T>::dijkstra(T vertex) {
    int start = findVertex(vertex);
    if (start == -1) {
        throw invalid_argument("El vértice no existe");

    }


    int n = vertices.size();
    vector<int> dist(n, INT_MAX);   // distancia más corta encontrada
    vector<int> prev(n, -1);        // de qué vértice venimos
    vector<bool> status(n, false);  // ya visitado
    dist[start] = 0;
 
    for (int k = 0; k < n; k++) {
        // buscar el vértice no visitado con la menor distancia
        int index = -1;
        for (int i = 0; i < n; i++) {

            if (!status[i] && (index == -1 || dist[i] < dist[index])) {
                index = i;
            }
        }

        // si ya no hay vértices alcanzables--> terminar
        if (dist[index] == INT_MAX) {
            break;
        }
        status[index] = true;
        // actualizamos la distancia de los vecinos
        for (auto neighbor : adjList[index]) {
            int neighborIndex = findVertex(neighbor.target);

            if (dist[index] + neighbor.weight < dist[neighborIndex]) {
                dist[neighborIndex] = dist[index] + neighbor.weight;
                prev[neighborIndex] = index;
            }
        }
    }
 
    // imprimir
    for (int i = 0; i < n; i++) {
        cout << vertices[start] << " -> " << vertices[i] << ": ";
        if (dist[i] == INT_MAX) {
            cout << "no hay camino" << endl;
        } else {
            // armamos el camino de atrás hacia adelante
            vector<int> path;
            for (int v = i; v != -1; v = prev[v]) {
                path.push_back(v);
            }
            for (int j = path.size() - 1; j >= 0; j--) {
                cout << vertices[path[j]];
                if (j > 0) {
                    cout << " - ";
                }
            }
            cout << " (" << dist[i] << ")" << endl;
        }
    }
}
 
template <typename T>
void Graph<T>::print() {
    for (int i = 0; i < (int)vertices.size(); i++) {
        cout << vertices[i] << ": ";
        for (int j = 0; j < (int)adjList[i].size(); j++) {
            cout << adjList[i][j].target << "-" << adjList[i][j].weight;
            if (j < (int)adjList[i].size() - 1) {
                cout << ", ";
            }
        }
        cout << endl;
    }
}
 
 
 
#endif /* Graph_h */
 