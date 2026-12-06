#ifndef MINHEAP_H
#define MINHEAP_H

#include <vector>
using namespace std;


struct ElementoHeap {
    int dist;
    int ciudad;
};

// Min-heap
// hijos de i  en 2i+1 y 2i+2
class MinHeap {
private:
    vector<ElementoHeap> datos;

public:
    int pushes = 0;
    int pops = 0;

    bool empty() {
        return datos.empty();
    }

    void push(ElementoHeap elemento) {
        datos.push_back(elemento);
        pushes++;

        // Sube mientras sea menor que su padre
        int i = datos.size() - 1;
        while (i > 0) {
            int padre = (i - 1) / 2;
            if (datos[i].dist < datos[padre].dist) {
                swap(datos[i], datos[padre]);
                i = padre;
            } else {
                break;
            }
        }
    }

    ElementoHeap pop() {
        ElementoHeap raiz = datos[0];

        // El ultimo pasa a la raiz
        datos[0] = datos.back();
        datos.pop_back();
        pops++;

        // Baja intercambiando con el hijo menor
        int i = 0;
        int tam = datos.size();
        while (true) {
            int izq = 2 * i + 1;
            int der = 2 * i + 2;
            int menor = i;

            if (izq < tam && datos[izq].dist < datos[menor].dist) {
                menor = izq;
            }
            if (der < tam && datos[der].dist < datos[menor].dist) {
                menor = der;
            }

            if (menor == i) {
                break;
            }
            swap(datos[i], datos[menor]);
            i = menor;
        }
        return raiz;
    }
};

#endif