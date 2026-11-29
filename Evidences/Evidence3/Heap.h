// Allison Charlize Arriaza Chachagua
// A00844457
#ifndef Heap_h
#define Heap_h
#include <iostream>
#include <stdexcept>
using namespace std;
#include <vector>

template <typename T, typename Compare>
class Heap {
private:
    vector<T> heap;
    Compare comp; // decide la prioridad
    long comparaciones; // contador de comparaciones
    void swap(int a, int b);
    bool prioridad(int i, int j);
    void shiftDown(int aux);

public:
    Heap():comparaciones(0) {};
    Heap(vector<T> list);
    void push(T data);
    T pop();
    void print();
    void printTree(int index, int space);
    long getComparaciones();
    T top();
    int size();
    bool empty();
    int height();
};

// shiftdown
template <typename T, typename Compare>
void Heap<T, Compare>::shiftDown(int aux) {
    // obtener el ultimo parent
    int lastParent = heap.size() / 2 - 1;
    // iteramos mientras los hijos de aux sean padres
    while (aux <= lastParent) {
        //  índice de primer hijo
        int first = aux * 2 + 1;
        // validar si aux tiene 2 hijos o 1 hijo

        int elder; // Hijo mayor 
        if (first == heap.size()-1) {
            elder = first;
        } else {
            // tiene dos hijos
            int second = aux * 2 + 2;
            // mayor prioridad
            elder = prioridad(first, second) ? first : second;
        }
        // comparar si el más grande de los hijos es mayor a aux
        if (prioridad(elder, aux)) {
            // el mayor de los hijos es de mayor priodidad que el padre
            swap(aux, elder);
            // cambiar el valor de aux igual a elder
            aux = elder;
        } else {
            aux = lastParent+1;
        }
    }
}

// constructor en base a una lista
template <typename T, typename Compare>
Heap<T, Compare>::Heap(std::vector<T> list) {
    // actualizar heap con el valor de list
    comparaciones =0;
    heap = list;
    // determinar cual es el último de los padres
    int lastParent = heap.size() / 2 - 1;
    // iterar esde el último de los padres hasta el primero
    int parent = lastParent;
    while (parent >= 0) {
        shiftDown(parent);
        parent--;
    }
}

//Swap
template <typename T, typename Compare>
void Heap<T, Compare>::swap(int a, int b) {
    T temp = heap[a];
    heap[a] = heap[b];
    heap[b] = temp;
}

// compara posiciones del heap y cuenta la comparacion
template<typename T, typename Compare>
bool Heap<T, Compare>:: prioridad(int i, int j){
    comparaciones++;
    return comp(heap[i], heap[j]);

}

// comparaciones realizadas
template<typename T, typename Compare>
long Heap<T, Compare>::getComparaciones(){
    return comparaciones;
}

template <typename T, typename Compare>
T Heap<T, Compare>::pop() {
    if (heap.size() > 0) {
        T data = heap[0];
        heap[0] = heap[heap.size()-1];
        heap.pop_back();
        shiftDown(0);
        return data;
    }
    throw std::out_of_range("Heap is empty");
}

template <typename T, typename Compare>
void Heap<T, Compare>::push(T data) {
    // agregar el elemento al final de lista
    heap.push_back(data);
    int index = heap.size()-1;
    // encuentrar el indice del padre
    int father = (index - 1) / 2;
    // iterar mientras el índice del padre sea mayor o igual a 0
    while (index > 0) {
        // comparo si el valor del indice es mayor al valor del padre
        if (prioridad(index,father)) {
            // si es mayor incrementar el valor
            swap(index, father);
            index = father;
            father = (index - 1) / 2;
        } else {
            // no es mayor, salirse de la funcion

            return;
        }
    }
}

// regresa el de mayor prioridad sin sacarlo
template <typename T, typename Compare>
T Heap<T, Compare>::top() {
    if (heap.size() == 0) {
        throw out_of_range("Heap is empty");
    }
    return heap[0];
}

// cantidad de elementos
template <typename T, typename Compare>
int Heap<T, Compare>::size() {
    return heap.size();
}

// true si esta vacio
template <typename T, typename Compare>
bool Heap<T, Compare>::empty() {
    return heap.size() == 0;
}

// altura del arbol: vacio = -1, un elemento = 0
template <typename T, typename Compare>
int Heap<T, Compare>::height() {
    int h = -1;
    int n = heap.size();
    while (n > 0) {
        n = n / 2;
        h++;
    }
    return h;
}


// -------- Print tree ------------------------
template <typename T, typename Compare>
void Heap<T, Compare>::print() {
    for (int i = 0; i < heap.size(); i++) {
        cout << heap[i] << " ";
    }
    cout << endl;
}


template <typename T, typename Compare>
void Heap<T, Compare>::printTree(int index, int space) {
    if (index >= heap.size()) {
        return;
    }
    space += 5;
    printTree(2 * index + 2, space);
    cout << endl;
    for (int i = 5; i < space; i++) {
        cout << " ";
    }
    cout << heap[index] << "\n";
    printTree(2 * index + 1, space);
}



#endif /* Heap_h */