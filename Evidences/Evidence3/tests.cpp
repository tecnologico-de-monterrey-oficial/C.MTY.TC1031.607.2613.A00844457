// Allison Charlize Arriaza Chachagua
// A00844457
// Tests (Heap y BST)

// =================================== PARTE A ======================================================================
#include <iostream>
#include <vector>
using namespace std;
#include "Heap.h"
#include "HeapSort.h"
#include "BST.h"

// Comparadores -- Deciden quien tiene mayor prioridad
struct Mayor {
    bool operator()(int a, int b) const { return a > b; }
};
struct Menor {
    bool operator()(int a, int b) const { return a < b; }
};

int main() {

    // ---------------------------- HEAP --------------------------------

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

    // Prueba: 1 elemento
    cout << "Prueba: un solo elemento" << endl;
    Heap<int, Mayor> unoElemento;
    unoElemento.push(42);
    cout << "Resultado: altura " << unoElemento.height() << ", top " << unoElemento.top() << endl;
    cout << "Esperado: altura 0, top 42" << endl;
    cout<<endl;

    // ----------------------------- HEAP SORT --------------------------------------
    cout << "Prueba: Heap Sort" << endl;
    vector<int> desorden{12, -3, 7, 7, 0, 25, -10};
    long comp;
    int altura;

    HeapSort<int, Menor>(desorden, comp, altura);
    cout << "Resultado: ";
    for (int i = 0; i < desorden.size(); i++) {
        cout << desorden[i] << " ";
    }
    cout << endl;

    cout << "Esperado:  -10 -3 0 7 7 12 25" << endl;
    cout << "Comparaciones: " << comp << ", altura: " << altura << endl;
    cout << endl;

    // --------------------- BST ---------------------------------------
    // Prueba: BST con repetidos
    cout << "Prueba: BST con repetidos" << endl;
    BST<int> bst;
    int datos[8] = {50, 30, 70, 30, 20, 30, 80, 70};
    for (int i = 0; i < 8; i++) {
        bst.insert(datos[i]);
    }

    int comparaciones;
    cout << "Resultado: size " << bst.size() << ", veces del 30: " << bst.search(30, comparaciones) << endl;
    cout << "Esperado:  size 5, veces del 30: 3" << endl;
    cout << endl;

    // Prueba: dato que no existe
    cout << "Prueba: dato que no existe" << endl;
    int veces = bst.search(99, comparaciones);
    cout << "Resultado: " << veces << " (comparaciones: " << comparaciones << ")" << endl;
    cout << "Esperado:  0" << endl;
    cout << endl;

    // Prueba: inorden con contador
    cout << "Prueba: inorden" << endl;
    vector<int> orden;
    vector<int> conteo;
    bst.inOrder(orden, conteo);
    cout << "Resultado: ";
    for (int i = 0; i < orden.size(); i++) {
        cout << orden[i] << "(" << conteo[i] << ") ";
    }
    cout << endl;
    cout << "Esperado:  20(1) 30(3) 50(1) 70(2) 80(1)" << endl;
    cout << endl;

    // Prueba: BST con IPs como numero

    cout << "Prueba: BST con IP" << endl;
    BST<long long> ips;
    // cada IP  se convierte a a*256^3 + b*256^2 + c*256 + d
    long long ip1 = 10LL * 16777216 + 14 * 65536 + 100 * 256 + 3;    // 10.14.100.3
    long long ip2 = 10LL * 16777216 + 14 * 65536 + 9 * 256 + 200;    // 10.14.9.200
    ips.insert(ip1);
    ips.insert(ip2);
    ips.insert(ip2); // Ip repetida
    cout << "10.14.9.200 ";
    cout<<endl;

    vector<long long> ordenIPs;
    vector<int> vecesIP;
    ips.inOrder(ordenIPs, vecesIP);
    cout << "Resultado: "<<(ordenIPs[0] == ip2) << " veces: " << vecesIP[0] << " nodos: " << ips.size() << endl;
    cout << "Esperado: 1,  veces: 2, nodos: 2" << endl;
    cout << endl;

    // Experimento: insertar datos ya ordenados
    cout << "Experimento: 1000 datos ordenados" << endl;
    BST<int> ordenado;
    for (int i = 1; i <= 1000; i++) {
        ordenado.insert(i);
    }
    cout << "Resultado: altura " << ordenado.height() << endl;
    cout << "Esperado:  altura 999" << endl;

    return 0;
}