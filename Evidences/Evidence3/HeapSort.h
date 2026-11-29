// Allison Charlize Arriaza Chachagua 
// A00844457

#ifndef HeapSort_h
#define HeapSort_h
#include <vector>
#include "Heap.h"
using namespace std;

template <typename T, typename Compare>
void HeapSort(vector<T>& lista, long& comparaciones, int& altura){
    Heap<T, Compare> heap;

    for(int i= 0; i<lista.size(); i++){
        heap.push(lista[i]);
    }
    altura = heap.height();
    for(int j=0; j<lista.size(); j++){
        lista[j] = heap.pop();     
    }
    comparaciones = heap.getComparaciones();


}



#endif