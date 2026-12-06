#include "HashTable.h"

int main() {
    HashTable tabla;
    for (int i = 0; i < 9; i++) {
        tabla.insert("ciudad" + to_string(i), i);
    }
    tabla.imprimirEstadisticas();
    return 0;
}