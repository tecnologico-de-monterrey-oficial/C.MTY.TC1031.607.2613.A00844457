
#include <iostream>
#include <vector>
using namespace std;
#include "Heap.h"

// Comparadores: deciden quien tiene mas prioridad
struct Mayor {
    bool operator()(int a, int b) const { return a > b; }
};
struct Menor {
    bool operator()(int a, int b) const { return a < b; }
};
