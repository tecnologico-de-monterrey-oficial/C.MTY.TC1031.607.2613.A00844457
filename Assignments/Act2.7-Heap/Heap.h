// Allison Charlize Arriaza Chachagua
// A00844457

#ifndef Heap_h
#define Heap_h
#include <iostream>
#include <vector>
#include <stdexcept>
using namespace std;

template <typename T>
class Heap {
private:
    vector<T> heap;
    void swap(int a, int b);
public:
    Heap() {};
    Heap(vector<T> list);
    void push(T data);
    T pop();
    T top();
    bool empty();
    int size();
    void print();
    void printTree(int index, int space);
};

template <typename T>
Heap<T>::Heap(std:: vector<T> list){
    heap = list;
    // Ultimo de los padres hasta el primero
    int lastParent = heap.size() / 2 -1;
    int parent = lastParent;

    while (parent >= 0){
        int aux = parent;
        // mientras los hijos de aux sean padres
        while(aux <= lastParent){
            // calcular el indice del primer hijo
            int first = aux * 2 + 1;
            int elder;

            // validar si aux tiene dos o un hijo
                // un solo hijo
            if(first == (int)heap.size() -1){
                // tiene un hijo
                elder = first;

            } else {
                // tiene dos hijos
                int second = aux*2 +2;
                // evaluar el de mayor prioridad
                elder = (heap[first] > heap[second]) ? first : second;

            }

            // comparar si el mas grande de los hijos es mayor que aux
            if(heap[elder] > heap[aux]){
                swap(aux, elder);
                // cambiar el valor de aux
                aux = elder;

            } else {
                aux = lastParent + 1;
            }


        }

        parent --;
    }


}







// swap function to swap two elements in the heap
template <typename T>
void Heap<T>::swap(int a, int b) {
    T temp = heap[a];
    heap[a] = heap[b];
    heap[b] = temp;
}

template <typename T>
void Heap<T>::push(T data) {
    // agrego el elemento al final de lista
    heap.push_back(data);
    // determino el índice del elemento agregado
    int index = heap.size()-1;
    // encuentro el indice del padre
    int father = (index - 1) / 2;
    // itero mientras el índice del padre sea mayor o igual a 0
    while (father >= 0) {
        // comparo si el valor del indice es mayor al valor del padre
        if (heap[index] > heap[father]) {
            // si es mayor
            // intercambio los valores
            swap(index, father);
            // hago que el indice sea igual al padre
            index = father;
            // calculo el nuevo padre
            father = (index - 1) / 2;
        } else {
            // no es mayor
            // me salgo de la función
            return;
        }
    }
}

// pop: saca el dato con mayor prioridad
template <typename T>
T Heap<T>::pop() {
    // validar que el heap tenga al menos un dato
    if (empty()) {
        throw out_of_range("Heap is empty");
    }
    // guardar el dato del tope
    T data = heap[0];
    // el ultimo pasa a la raiz y se borra del final
    heap[0] = heap[size() - 1];
    heap.pop_back();

    // bajar la raiz a su lugar (igual que en el constructor)
    int lastParent = size() / 2 - 1;
    int aux = 0;
    // mientras los hijos de aux sean padres
    while (aux <= lastParent) {
        // calcular el indice del primer hijo
        int first = aux * 2 + 1;
        int elder;

        // validar si aux tiene dos o un hijo
        if (first == size() - 1) {
            // tiene un hijo
            elder = first;
        } else {
            // tiene dos hijos
            int second = aux * 2 + 2;
            // evaluar el de mayor prioridad
            elder = (heap[first] > heap[second]) ? first : second;
        }

        // comparar si el mas grande de los hijos es mayor que aux
        if (heap[elder] > heap[aux]) {
            swap(aux, elder);
            // cambiar el valor de aux
            aux = elder;
        } else {
            aux = lastParent + 1;
        }
    }

    return data;
}

// top: regresa el dato con mayor prioridad sin sacarlo
template <typename T>
T Heap<T>::top() {
    // validar que el heap tenga al menos un dato
    if (empty()) {
        throw out_of_range("Heap is empty");
    }
    return heap[0];
}

// empty: regresa true si el heap no tiene datos
template <typename T>
bool Heap<T>::empty() {
    return size() == 0;
}

// size: regresa la cantidad de datos del heap
template <typename T>
int Heap<T>::size() {
    return heap.size();
}

// print function to print the elements of the heap
template <typename T>
void Heap<T>::print() {
    for (int i = 0; i < (int)heap.size(); i++) {
        cout << heap[i] << " ";
    }
    cout << endl;
}

// print del tree
template <typename T>
void Heap<T>::printTree(int index, int space) {
    if (index >= (int)heap.size()) {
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
