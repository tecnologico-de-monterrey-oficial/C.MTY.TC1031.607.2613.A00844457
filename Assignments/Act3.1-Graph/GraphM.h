#ifndef GraphM_h
#define GraphM_h
#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <stack>
#include <climits>
#include <stdexcept>
#include "Edge.h"

using namespace std;

//Graph Dirigido y ponderado
template <typename T>
class GraphM{
    private:
    int matrix [10][10];
    T vertices [10];
    int size;
    int findVertex(T vertex);


    public:
    GraphM();
    GraphM(vector<T> listaVertices, vector< Edge<T> > listaArcos);
    void addVertex(T vertex);
    void addEdge(T source, T target, int weight);
    void addEdge(Edge<T> edge);
    void removeVertex(T vertex);
    void removeEdge(Edge<T> edge);
    void print();
    void BFS(T vertex);
    void DFS(T vertex);
    void dijkstra(T vertex);
};

// constructor
template <typename T>
GraphM<T>::GraphM(){
    for (int i =0; i<10; i++){
        vertices [i] =T();
        for (int j =0; j<10; j++){
            matrix [i] [j] = 0;
        }
    }

    size = 0;
}

// constructor con una lista de vértices y una lista de arcos
template <typename T>
GraphM<T>::GraphM(vector<T> listaVertices, vector< Edge<T> > listaArcos) : GraphM() {
    // agregamos cada vértice de la lista
    for (int i = 0; i < (int)listaVertices.size(); i++) {
        addVertex(listaVertices[i]);
    }
    // agregamos cada arco de la lista
    for (int i = 0; i < (int)listaArcos.size(); i++) {
        addEdge(listaArcos[i]);
    }
}

// encuentra el vertice y regresa la posicion
template <typename T>
int GraphM<T>:: findVertex(T vertex){
    for (int i =0; i<size; i++){
        if (vertices[i] == vertex){
            return i;
        }
    }

    return -1;
}

// agregar un vertice
template <typename T>
void GraphM<T>::addVertex(T vertex){
    // validar que el vertice no exista
    if (findVertex(vertex) != -1){
        throw invalid_argument("El vertice ya existe");
    }
    //  validar el espacio disponible en la mayriz
    if (size< 10){
        vertices[size] = vertex;
        size ++;


    } else {
        throw out_of_range("La matriz está llena");
    }


}

// Agregar arsita
template <typename T>
void GraphM<T>::addEdge(T source, T target, int weight){
    // validar que los vertices existen
    int sourceIndex = findVertex(source);
    int targetIndex = findVertex(target);
    if(sourceIndex != -1 && targetIndex != -1){
        matrix[sourceIndex][targetIndex] = weight;
    } else {
        throw invalid_argument("El destino no existe");

    }


}

// Agregar arista recibiendo un Edge
template <typename T>
void GraphM<T>::addEdge(Edge<T> edge){
    addEdge(edge.source, edge.target, edge.weight);
}

// elimina un vértice y todos los arcos donde aparece
template <typename T>
void GraphM<T>::removeVertex(T vertex){
    int index = findVertex(vertex);
    if (index == -1){
        throw invalid_argument("El vertice no existe");
    }
    // recorremos los vértices una posición a la izquierda
    for (int i = index; i < size - 1; i++){
        vertices[i] = vertices[i + 1];
    }
    // recorremos los renglones de abajo una posición hacia arriba
    for (int i = index; i < size - 1; i++){
        for (int j = 0; j < size; j++){
            matrix[i][j] = matrix[i + 1][j];
        }
    }
    // recorremos las columnas de la derecha una posición a la izquierda
    for (int i = 0; i < size; i++){
        for (int j = index; j < size - 1; j++){
            matrix[i][j] = matrix[i][j + 1];
        }
    }
    // limpiamos el último renglón y la última columna
    for (int i = 0; i < size; i++){
        matrix[size - 1][i] = 0;
        matrix[i][size - 1] = 0;
    }
    vertices[size - 1] = T();
    size--;
}

// elimina un arco
template <typename T>
void GraphM<T>::removeEdge(Edge<T> edge){
    int sourceIndex = findVertex(edge.source);
    int targetIndex = findVertex(edge.target);
    if (sourceIndex == -1 || targetIndex == -1){
        throw invalid_argument("La fuente o el destino no existen");
    }
    if (matrix[sourceIndex][targetIndex] == 0){
        throw invalid_argument("El arco no existe");
    }
    matrix[sourceIndex][targetIndex] = 0;
}

// imprime la matriz de adyacencia
template <typename T>
void GraphM<T>:: print(){
    cout << "\t";
    for (int i = 0; i < size; i++){
        cout << vertices[i] << "\t";
    }
    cout << endl;

    for (int i = 0; i < size; i++){
        cout << vertices[i] << "\t";
        for (int j = 0; j < size; j++){
            cout << matrix[i][j] << "\t";
        }
        cout << endl;
    }
}

// recorrido a lo ancho: los vecinos son las columnas distintas de 0
template <typename T>
void GraphM<T>::BFS(T vertex){
    vector<bool> status(size, false);
    queue<int> q;
    int index = findVertex(vertex);
    if (index != -1){
        q.push(index);
        status[index] = true;
        while (!q.empty()){
            index = q.front();
            cout << vertices[index] << " ";
            q.pop();
            for (int j = 0; j < size; j++){
                // hay arco y no lo hemos visitado
                if (matrix[index][j] != 0 && !status[j]){
                    q.push(j);
                    status[j] = true;
                }
            }
        }
        cout << endl;
    } else {
        throw invalid_argument("El vertice no existe");
    }
}

// igual que BFS, pero con una pila en lugar de una fila
template <typename T>
void GraphM<T>::DFS(T vertex){
    vector<bool> status(size, false);
    stack<int> s;
    int index = findVertex(vertex);
    if (index != -1){
        s.push(index);
        while (!s.empty()){
            index = s.top();
            s.pop();
            // solo lo visitar si no se había visitado
            if (!status[index]){
                status[index] = true;
                cout << vertices[index] << " ";
                for (int j = 0; j < size; j++){
                    if (matrix[index][j] != 0 && !status[j]){
                        s.push(j);
                    }
                }
            }
        }
        cout << endl;
    } else {
        throw invalid_argument("El vertice no existe");
    }
}

// camino más corto del vértice inicial a todos los demás
template <typename T>
void GraphM<T>::dijkstra(T vertex){
    int start = findVertex(vertex);
    if (start == -1){
        throw invalid_argument("El vertice no existe");
    }
    vector<int> dist(size, INT_MAX);   // distancia más corta encontrada
    vector<int> prev(size, -1);        // de qué vértice venimos
    vector<bool> status(size, false);  // ya visitado
    dist[start] = 0;

    for (int k = 0; k < size; k++){
        // buscamos el vértice no visitado (menor distancisa)
        int index = -1;
        for (int i = 0; i < size; i++){
            if (!status[i] && (index == -1 || dist[i] < dist[index])){
                index = i;
            }
        }
        
        if (dist[index] == INT_MAX){
            break;
        }
        status[index] = true;
        // actualizamos la distancia de sus vecinos
        for (int j = 0; j < size; j++){
            if (matrix[index][j] != 0 && dist[index] + matrix[index][j] < dist[j]){
                dist[j] = dist[index] + matrix[index][j];
                prev[j] = index;
            }
        }
    }

    // imprimimos el camino a cada vértice
    for (int i = 0; i < size; i++){
        cout << vertices[start] << " -> " << vertices[i] << ": ";
        if (dist[i] == INT_MAX){
            cout << "no hay camino" << endl;
        } else {

            vector<int> path;
            for (int v = i; v != -1; v = prev[v]){
                path.push_back(v);
            }
            for (int j = path.size() - 1; j >= 0; j--){
                cout << vertices[path[j]];
                if (j > 0){
                    cout << " - ";
                }
            }
            cout << " (" << dist[i] << ")" << endl;
        }
    }
}

#endif
