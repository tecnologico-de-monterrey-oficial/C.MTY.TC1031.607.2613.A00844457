// Allison Charlize Arriaza Chachagua
// A00844457

#ifndef MinHeap_h
#define MinHeap_h
#include <iostream>
#include <vector>
#include <stdexcept>
using namespace std;

template <typename T>
class MinHeap {
private:
    vector<T> heap;
    void swap(int a, int b);
public:
    MinHeap() {};
    MinHeap(vector<T> list);
    void push(T data);
    T pop();
    T top();
    bool empty();
    int size();
    void print();
    void printTree(int index, int space);


};

template <typename T>
MinHeap<T>::MinHeap(std:: vector<T> list){
    heap = list;
    // Ultimo de los padres hasta el primero
    int lastParent = heap.size() / 2 -1;
    int parent = lastParent;

    while (parent >= 0){
        int aux = parent;

        // mientras los hijos sean padres
        while(aux <= lastParent){
            int first = aux * 2 + 1;
            int elder;

            // validar si aux tiene dos o un hijo
            if(first == (int)heap.size() -1){
                elder = first;

            } else {

                int second = aux*2 +2;
                elder = (heap[first] < heap[second]) ? first : second;


            }

            // comparar si el mas chico de los hijos es menor que aux
            if(heap[elder] < heap[aux]){
                swap(aux, elder);
                aux = elder;

            } else {
                aux = lastParent + 1;
            }


        }

        parent --;
    }


}




template <typename T>
void MinHeap<T>::swap(int a, int b) {
    T temp = heap[a];
    heap[a] = heap[b];
    heap[b] = temp;
}

template <typename T>
void MinHeap<T>::push(T data) {
    heap.push_back(data);
    int index = heap.size()-1;
    int father = (index - 1) / 2;

    while (father >= 0) {
        // comparo si el valor del indice es menor al valor del padre
        if (heap[index] < heap[father]) {
            swap(index, father);
            index = father;
            father = (index - 1) / 2;


        } else {
            return;
        }
    }
}


template <typename T>
T MinHeap<T>::pop() {
    if (empty()) {
        throw out_of_range("Heap is empty");
    }

    T data = heap[0];
    heap[0] = heap[size() - 1];
    heap.pop_back();
    int lastParent = size() / 2 - 1;
    int aux = 0;


    while (aux <= lastParent) {
        // calcular el indice del primer hijo
        int first = aux * 2 + 1;
        int elder;

        // validar si aux tiene dos o un hijo
        if (first == size() - 1) {
            // un hijo
            elder = first;
        } else {
            // dos hijos
            int second = aux * 2 + 2;
            // evaluar el de mayor prioridad (el menor por ser minihesp)
            elder = (heap[first] < heap[second]) ? first : second;
        }

        // comparar si el mas chico de los hijos es menor que aux
        if (heap[elder] < heap[aux]) {
            swap(aux, elder);
            aux = elder;
        } else {
            aux = lastParent + 1;
        }
    }

    return data;


}


template <typename T>
T MinHeap<T>::top() {
    // validar que el heap tenga al menos un dato
    if (empty()) {
        throw out_of_range("Heap is empty");
    }
    return heap[0];
}


template <typename T>
bool MinHeap<T>::empty() {
    return size() == 0;
}

// size- regresa la cantidad de datos del heap
template <typename T>
int MinHeap<T>::size() {
    return heap.size();
}


template <typename T>
void MinHeap<T>::print() {
    for (int i = 0; i < (int)heap.size(); i++) {
        cout << heap[i] << " ";
    }
    cout << endl;
}


template <typename T>
void MinHeap<T>::printTree(int index, int space) {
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



#endif /* MinHeap_h */
