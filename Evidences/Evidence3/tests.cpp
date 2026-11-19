// Allison Charlize Arriaza Chachagua
// A00844457
// Pruebas de las estructuras (Heap y BST)

#include <iostream>
#include <vector>
using namespace std;
#include "Heap.h"

int main() {
    // Prueba 1: construir el heap desde una lista
    vector<int> list{30, 50, 20, 90, 40, 80, 70};
    Heap<int> heap(list);

    cout << "Heap:" << endl;
    heap.print();
    heap.printTree(0, 0); // posicion del heap

    // Prueba 2: sacar todos con pop (mayor a menor)
    cout << "Ordenado mayor o menor: ";
    for (int i = 0; i < 7; i++) {
        cout << heap.pop() << " ";
    }
    cout << endl;
    // Esperado: 90 80 70 50 40 30 20

    return 0;
}