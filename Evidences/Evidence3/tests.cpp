// Allison Charlize Arriaza Chachagua
// A00844457
// Tests (Heap y BST)

#include <iostream>
#include <vector>
using namespace std;
#include "Heap.h"

// Comparadores -- Deciden quien tiene mayor prioridad
struct Mayor {
    bool operator()(int a, int b) const { return a > b; }
};
struct Menor {
    bool operator()(int a, int b) const { return a < b; }
};

int main() {

    //heap por nieveles
    vector<int> list{30, 50, 20, 90, 40, 80, 70};
    Heap<int, Mayor> maxHeap(list);
    cout << "Heap:" << endl;
    maxHeap.printTree(0, 0);
    cout << endl;

    // Prueba: size, top y height
    cout << "Prueba: size, top y height" << endl;
    cout << "Resultado: " << maxHeap.size() << " " << maxHeap.top() << " " << maxHeap.height() << endl;
    cout << "Esperado:  7 90 2" << endl;
    cout << endl;

    // Prueba1: MaxHeap
    cout << "Prueba 1: MaxHeap" << endl;
    cout << "Resultado: ";
    for (int i = 0; i < 7; i++) {
        cout << maxHeap.pop() << " ";
    }
    cout << endl;
    cout << "Esperado:  90 80 70 50 40 30 20" << endl;
    cout << "Comparaciones: " << maxHeap.getComparaciones() << endl;
    cout << endl;

    // Prueba 2: MinHeap
    cout << "Prueba 2: MinHeap" << endl;
    Heap<int, Menor> minHeap;
    for (int i = 0; i < list.size(); i++) {
        minHeap.push(list[i]);
    }
    cout << "Resultado: ";
    
    for (int i = 0; i < 7; i++) {
        cout << minHeap.pop() << " ";
    }
    cout << endl;
    cout << "Esperado:  20 30 40 50 70 80 90" << endl;
    cout << "Comparaciones: " << minHeap.getComparaciones() << endl;
    cout << endl;

    // Prueba: heap vacio
    cout << "Prueba: heap vacio" << endl;
    Heap<int, Mayor> vacio;
    cout << "Resultado: " << vacio.empty() << " " << vacio.size()<< " " << vacio.height()<< endl;
    cout << "Esperado: 1 0 -1" << endl;
    cout << endl;

    // Prueba: un solo elemento
    cout << "Prueba: un solo elemento" << endl;
    Heap<int, Mayor> unoElemento;
    unoElemento.push(42);
    cout << "Resultado: altura " << unoElemento.height() << ", top " << unoElemento.top() << endl;
    cout << "Esperado: altura 0, top 42" << endl;

    return 0;
}