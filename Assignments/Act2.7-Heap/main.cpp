// Allison Charlize Arriaza Chachagua
// A00844457

#include <iostream>
#include <vector>
#include "Heap.h"
#include "minHeap.h"
using namespace std;

// Heap Sort ascendente -> el MinHeap siempre saca el más chico primero
vector<int> heapSortAscendente(vector<int> list) {
    MinHeap<int> heap(list);
    vector<int> ordenada;
    while (!heap.empty()) {
        ordenada.push_back(heap.pop());
    }
    return ordenada;
}

// Heap Sort descendente -> el MaxHeap siempre saca el más grande primero
vector<int> heapSortDescendente(vector<int> list) {
    Heap<int> heap(list);
    vector<int> ordenada;
    while (!heap.empty()) {
        ordenada.push_back(heap.pop());
    }
    return ordenada;
}

void imprimirLista(vector<int> list) {
    for (int i = 0; i < (int)list.size(); i++) {
        cout << list[i] << " ";
    }
    cout << endl;
}

int main() {
    Heap<int> maxHeap;
    MinHeap<int> minHeap;
    int opcion = -1;
    int tipo;
    int valor;

    while (opcion != 0) {
        cout << "\n===== MENU =====" << endl;
        cout << "1. Insertar valor" << endl;
        cout << "2. Eliminar el tope" << endl;
        cout << "3. Consultar el tope" << endl;
        cout << "4. Verificar si esta vacio" << endl;
        cout << "5. Obtener el tamano" << endl;
        cout << "6. Mostrar heap" << endl;
        cout << "7. Heap Sort" << endl;
        cout << "0. Salir" << endl;
        cout << "Opcion: ";
        cin >> opcion;


        if (opcion >= 1 && opcion <= 6) {
            cout << "1 = MaxHeap, 2 = MinHeap: ";
            cin >> tipo;
        }

        if (opcion == 1) {
            cout << "Valor a insertar: ";
            cin >> valor;
            if (tipo == 1) {
                maxHeap.push(valor);
            } else {
                minHeap.push(valor);
            }
            cout << "Valor insertado" << endl;
        }
        else if (opcion == 2) {
            if (tipo == 1) {
                if (maxHeap.empty()) {
                    cout << "El heap esta vacio" << endl;
                } else {
                    cout << "Se elimino: " << maxHeap.pop() << endl;
                }
            } else {
                if (minHeap.empty()) {
                    cout << "El heap esta vacio" << endl;
                } else {
                    cout << "Se elimino: " << minHeap.pop() << endl;
                }
            }
        }
        else if (opcion == 3) {
            if (tipo == 1) {
                if (maxHeap.empty()) {
                    cout << "El heap esta vacio" << endl;
                } else {
                    cout << "Tope: " << maxHeap.top() << endl;
                }
            } else {
                if (minHeap.empty()) {
                    cout << "El heap esta vacio" << endl;
                } else {
                    cout << "Tope: " << minHeap.top() << endl;
                }
            }
        }
        else if (opcion == 4) {
            bool vacio;
            if (tipo == 1) {
                vacio = maxHeap.empty();
            } else {
                vacio = minHeap.empty();
            }
            if (vacio) {
                cout << "Esta vacio" << endl;
            } else {
                cout << "Tiene datos" << endl;
            }
        }
        else if (opcion == 5) {
            if (tipo == 1) {
                cout << "Tamano: " << maxHeap.size() << endl;
            } else {
                cout << "Tamano: " << minHeap.size() << endl;
            }
        }
        else if (opcion == 6) {
            if (tipo == 1) {
                maxHeap.print();
                maxHeap.printTree(0, 0);
            } else {
                minHeap.print();
                minHeap.printTree(0, 0);
            }
        }
        else if (opcion == 7) {
            int n;
            cout << "Cuantos numeros quieres ordenar? ";
            cin >> n;
            vector<int> list;
            for (int i = 0; i < n; i++) {
                cout << "Numero " << i + 1 << ": ";
                cin >> valor;
                list.push_back(valor);
            }
            cout << "Original:    ";
            imprimirLista(list);
            cout << "Ascendente:  ";
            imprimirLista(heapSortAscendente(list));
            cout << "Descendente: ";
            imprimirLista(heapSortDescendente(list));
        }
        else if (opcion == 0) {
            cout << "Adios!" << endl;
        }
        else {
            cout << "Opcion no valida" << endl;
        }
    }

    return 0;
}
