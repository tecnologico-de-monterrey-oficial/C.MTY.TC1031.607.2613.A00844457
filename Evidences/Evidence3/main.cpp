// Allison Charlize Arriaza Chachagua
// A00844457

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>
#include <cmath>
#include "Heap.h"
#include "HeapSort.h"
#include "BST.h"
#include "Registro.h"
using namespace std;

const string archivoLog = "log607-3.json";
const string salidaMax = "output607-1.out";
const string salidaMin = "output607-2.out";

// ---------- comparadores ----------------------
// MaxHeap-> sale primero el mayor
struct RegistroMayor {
    bool operator()(Registro a, Registro b) { return OrdenRegistro(b, a); }
};

// MinHeap-> sale primero el menor
struct RegistroMenor {
    bool operator()(Registro a, Registro b) { return OrdenRegistro(a, b); }
};

// top 10 registros
struct ConteoIP {
    long long ip;
    int registros;
};

// MaxHeap -> Ip mayor si los registros son iguales
struct MasRegistros {
    bool operator()(ConteoIP a, ConteoIP b) {
        if (a.registros != b.registros) {
            return a.registros > b.registros;
        }

        return a.ip < b.ip;
    }
};

// IP a texto
string ipTexto(long long ip) {
    return to_string((ip >> 24) & 255) + "." + to_string((ip >> 16) & 255) + "." + to_string((ip >> 8) & 255) + "." + to_string(ip & 255);
}

int leerOpcion(int min, int max) {
    string texto;
    getline(cin, texto);
    if (validarNum(texto) == false || texto.size() > 3) {

        return -1;
    }

    int valor = convertirNum(texto);
    if (valor < min || valor > max) {
        return -1;
    }

    return valor;
}

// techo de log2(n), sin usar punto flotante
int techoLog2(int n) {
    int k = 0;
    long potencia = 1;
    while (potencia < n) {
        potencia *= 2;
        k++;
    }
    return k;
}

// ---------- 1. lectura y validacion ----------

// Lee el JSON linea por linea, guarda los validos en registros
// y construye el BST de IPs una sola vez.
bool leerBitacora(string nombre, vector<Registro>& registros, BST<long long>& ips) {
    ifstream archivo(nombre);
    if (!archivo.is_open()) {
        cout << "No se pudo abrir " << nombre << endl;
        return false;
    }
    string linea;
    int numLinea = 0;
    int leidos = 0;
    vector<string> invalidos;
    while (getline(archivo, linea)) {
        numLinea++;
        // solo nos interesan las lineas con un objeto
        if ((int)linea.find('{') < 0) {
            continue;
        }
        leidos++;
        Registro r;
        string motivo;
        if (leerRegistro(linea, r, motivo)) {
            registros.push_back(r);
            ips.insert(r.ipNum);
        } else {
            invalidos.push_back("Registro #" + to_string(leidos) + " (linea " +
                                to_string(numLinea) + "): " + motivo);
        }
    }
    archivo.close();

    cout << "========== Lectura de " << nombre << " ==========" << endl;
    cout << "Registros leidos:   " << leidos << endl;
    cout << "Registros validos:  " << registros.size() << endl;
    cout << "Registros invalidos: " << invalidos.size() << endl;
    for (int i = 0; i < (int)invalidos.size(); i++) {
        cout << "  - " << invalidos[i] << endl;
    }
    cout << "IPs distintas (nodos del BST): " << ips.size() << endl;
    return true;
}

// ---------- opciones 1 y 2: ordenamientos ----------

// nombre de cada prediccion
string textoPrediccion(int p) {
    if (p == 1) return "aprox. igual";
    if (p == 2) return "aprox. el doble";
    if (p == 3) return "un poco mas del doble";
    return "aprox. cuatro veces";
}

// clasifica la razon comparaciones(2n) / comparaciones(n) en una de las 4 predicciones
int clasificarRazon(double razon) {
    if (razon < 1.5) return 1;
    if (razon < 2.05) return 2;
    if (razon < 3.0) return 3;
    return 4;
}

// ordena con el heap indicado, escribe el archivo y muestra los resultados
template <typename Compare>
void ordenar(vector<Registro> registros, string archivoSalida, string titulo) {
    cout << endl << "========== " << titulo << " ==========" << endl;
    cout << "Prediccion: si el archivo tuviera el DOBLE de registros," << endl;
    cout << "el numero de comparaciones creceria..." << endl;
    cout << "  1. aprox. igual" << endl;
    cout << "  2. aprox. el doble" << endl;
    cout << "  3. un poco mas del doble" << endl;
    cout << "  4. aprox. cuatro veces" << endl;
    int prediccion = -1;
    while (prediccion < 0) {
        cout << "Tu prediccion (1-4): ";
        prediccion = leerOpcion(1, 4);
        if (prediccion == -2) return;
        if (prediccion == -1) {
            cout << "Opcion no valida, escribe un numero del 1 al 4." << endl;
        }
    }

    // ordenar y medir
    vector<Registro> ordenados = registros;
    long comparaciones = 0;
    int altura = 0;
    auto inicio = chrono::high_resolution_clock::now();
    HeapSort<Registro, Compare>(ordenados, comparaciones, altura);
    auto fin = chrono::high_resolution_clock::now();
    double ms = chrono::duration<double, milli>(fin - inicio).count();

    // escribir archivo de salida
    ofstream salida(archivoSalida);
    for (int i = 0; i < (int)ordenados.size(); i++) {
        salida << RegistroSalida(ordenados[i]) << "\n";
    }
    salida.close();

    // experimento: mismo ordenamiento con el doble de registros
    vector<Registro> doble = registros;
    for (int i = 0; i < (int)registros.size(); i++) {
        doble.push_back(registros[i]);
    }
    long comparacionesDoble = 0;
    int alturaDoble = 0;
    HeapSort<Registro, Compare>(doble, comparacionesDoble, alturaDoble);
    double razon = (double)comparacionesDoble / comparaciones;
    int real = clasificarRazon(razon);

    cout << "Archivo generado: " << archivoSalida << endl;
    cout << "Registros ordenados:   " << ordenados.size() << endl;
    cout << "Tiempo de ejecucion:   " << ms << " ms" << endl;
    cout << "Comparaciones:         " << comparaciones << endl;
    cout << "Altura del heap:       " << altura << endl;
    cout << "Con el doble (" << doble.size() << " registros): " << comparacionesDoble
         << " comparaciones (x" << razon << ")" << endl;
    cout << "Tu prediccion: " << textoPrediccion(prediccion)
         << " | Resultado: " << textoPrediccion(real) << endl;
    if (prediccion == real) {
        cout << "La prediccion SI coincidio. Heap Sort es O(n log n)." << endl;
    } else {
        cout << "La prediccion NO coincidio. Heap Sort es O(n log n): al duplicar n," << endl;
        cout << "las comparaciones crecen un poco mas del doble." << endl;
    }
}

// ---------- opcion 3: top 10 ----------

void top10(BST<long long>& ips) {
    // conteos que ya tiene el BST
    vector<long long> lista;
    vector<int> conteos;
    ips.inOrder(lista, conteos);

    Heap<ConteoIP, MasRegistros> heap;
    for (int i = 0; i < (int)lista.size(); i++) {
        ConteoIP c;
        c.ip = lista[i];
        c.registros = conteos[i];
        heap.push(c);
    }

    cout << endl << " ============Top 10 de IPs con mas registros ==========" << endl;
    int lugar = 0;
    int ultimoConteo = 0;
    // sacar los 10 primeros del heap
    while (lugar < 10 && heap.empty() == false) {
        ConteoIP c = heap.pop();
        lugar++;
        cout << lugar << ". " << ipTexto(c.ip) << " - " << c.registros << " registros" << endl;
        ultimoConteo = c.registros;
    }
    // revisar si hay mas IPs empatadas con el lugar 10
    int IPempatadas = 0;
    while (heap.empty() == false && heap.top().registros == ultimoConteo) {
        heap.pop();
        IPempatadas++;
    }
    if (IPempatadas > 0) {
        cout << "Hay " << IPempatadas << " IP(s) mas con " << ultimoConteo << " registros fuera del top 10." << endl;
    }
}

// ---------- opcion 4: busqueda ----------

void buscarIP(BST<long long>& ips) {
    cout << endl << "========== Busqueda por IP ==========" << endl;
    long long ipNum = 0;
    string ip;
    bool valida = false;
    // pedir la IP
    while (valida == false) {
        cout << "IP a buscar: ";
        getline(cin, ip);

        // formato no valido
        if (cin.fail() == true) {
            return;
        }
        valida = validarIP(ip, ipNum);
        if (valida == false) {
            cout << "Formato no valido: deben ser 4 numeros entre 0 y 255 separados por un punto (.)" << endl;
        }
    }

    int comparaciones = 0;
    int veces = ips.search(ipNum, comparaciones);
    if (veces > 0) {
        cout << "La IP " << ip << " aparece " << veces << " veces en el archivo." << endl;
    } else {
        cout << "No hay registros para la IP " << ip << "." << endl;
    }
    // comparaciones y altura
    int n = ips.size();
    cout << "Comparaciones de la busqueda: " << comparaciones << endl;
    cout << "Altura actual del BST: " << ips.height() << endl;
    cout << "Altura si estuviera balanceado (log2 n hacia arriba, n = " << n << " IPs): " << ceil(log2(n)) << endl;
}

// ---------------------------------------- menu ------------------------------------------------

int main() {
    vector<Registro> registros;
    BST<long long> ips;
    // si no se pudo abrir el archivo, se termina el programa
    if (leerBitacora(archivoLog, registros, ips) == false) {
        return 1;
    }

    int opcion = 0;
    while (opcion != 5) {
        cout << endl << "=============== MENU ===============" << endl;
        cout << "1. Ordenar de mayor a menor (MaxHeap)" << endl;
        cout << "2. Ordenar de menor a mayor (MinHeap)" << endl;
        cout << "3. Top 10 de IPs con mas registros" << endl;
        cout << "4. Buscar una IP" << endl;
        cout << "5. Salir" << endl;
        cout << "Opcion: ";
        opcion = leerOpcion(1, 5);
        // si ya no hay nada que leer, se sale
        if (cin.fail() == true) {
            break;
        }
        try {
            if (opcion == 1) {
                ordenar<RegistroMayor>(registros, salidaMax, "Ordenar de mayor a menor (MaxHeap)");
            } else if (opcion == 2) {
                ordenar<RegistroMenor>(registros, salidaMin, "Ordenar de menor a mayor (MinHeap)");
            } else if (opcion == 3) {
                top10(ips);
            } else if (opcion == 4) {
                buscarIP(ips);
            } else if (opcion == -1) {
                cout << "Opcion no valida, escribe un numero del 1 al 5." << endl;
            }
        } catch (exception& e) {
            cout << "Ocurrio un error: " << e.what() << endl;
        }
    }
    cout << "Fin del programa." << endl;
    return 0;
}