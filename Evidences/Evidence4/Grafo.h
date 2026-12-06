#ifndef GRAFO_H
#define GRAFO_H

#include <queue>
#include <string>
#include <vector>

#include "HashTable.h"
#include "miniHeap.h"
using namespace std;

const int INF = 1000000000;

// Lista de letras con acentos y sin acentos
string normalizar(string texto) {
    vector<vector<string>> acentos = {
        {"á", "a"}, {"à", "a"}, {"â", "a"}, {"ä", "a"}, {"ã", "a"}, {"å", "a"}, {"ą", "a"},
        {"é", "e"}, {"è", "e"}, {"ê", "e"}, {"ë", "e"}, {"ę", "e"},
        {"í", "i"}, {"ì", "i"}, {"î", "i"}, {"ï", "i"},
        {"ó", "o"}, {"ò", "o"}, {"ô", "o"}, {"ö", "o"}, {"õ", "o"}, {"ø", "o"}, {"ő", "o"},
        {"ú", "u"}, {"ù", "u"}, {"û", "u"}, {"ü", "u"},
        {"ñ", "n"}, {"ń", "n"}, {"ç", "c"}, {"č", "c"}, {"ć", "c"},
        {"š", "s"}, {"ś", "s"}, {"ž", "z"}, {"ź", "z"}, {"ż", "z"},
        {"ł", "l"}, {"ř", "r"}, {"ß", "ss"},
        {"Á", "a"}, {"Ä", "a"}, {"Å", "a"}, {"É", "e"}, {"Í", "i"},
        {"Ó", "o"}, {"Ö", "o"}, {"Ø", "o"}, {"Ú", "u"}, {"Ü", "u"},
        {"Ñ", "n"}, {"Č", "c"}, {"Š", "s"}, {"Ś", "s"}, {"Ž", "z"}, {"Ż", "z"}, {"Ł", "l"}};

    for (int i = 0; i < (int)acentos.size(); i++) {
        string conAcento = acentos[i][0];
        string sinAcento = acentos[i][1];


        size_t pos = texto.find(conAcento);
        while (pos != string::npos) {
            texto.replace(pos, conAcento.size(), sinAcento);
            pos = texto.find(conAcento);
        }
    }

    // Mayusculas a minusculas
    for (int i = 0; i < (int)texto.size(); i++) {
        if (texto[i] >= 'A' && texto[i] <= 'Z') {
            texto[i] = texto[i] + 32;
        }

    }


    return texto;
}

// Convierte minutos a hora
string formatoTiempo(int minutos) {
    int horas = minutos / 60;
    int resto = minutos % 60;

    string texto = to_string(horas) + ":";
    if (resto < 10) {
        texto += "0";
    }

    texto += to_string(resto);
    return texto;
}

// conexion entre ciudades
// Si no hay tren ---> sus datos valen -1.
struct Arista {
    int destino;
    int trenMin;
    int trenKm;
    int carroMin;
    int carroKm;
};

//  Dijkstra
struct ResultadoDijkstra {
    bool hayRuta = false;
    vector<int> ruta;
    int km = 0;
    int minutos = 0;
    int tramos = 0;

    // Contadores
    int push = 0;
    int pop = 0;
    int descartados = 0;
    int relajaciones = 0;
};

class Grafo {
private:
    vector<string> nombres; 
    vector<string> claves; 
    vector<vector<Arista>> ady; 
    HashTable tabla;  

    // Regresa true si la ciudad a va antes que la b en orden alfabetico
    bool vaAntes(int a, int b) {
        if (claves[a] != claves[b]) {
            return claves[a] < claves[b];
        }
        // desempata con el nombre original
        return nombres[a] < nombres[b];
    }

    void mergeSort(vector<int> &lista, int inicio, int fin, long long &comparaciones) {
        if (fin - inicio <= 1) {
            return;
        }

        int mitad = (inicio + fin) / 2;
        mergeSort(lista, inicio, mitad, comparaciones);
        mergeSort(lista, mitad, fin, comparaciones);


        vector<int> aux;
        int i = inicio;
        int j = mitad;

        while (i < mitad && j < fin) {

            comparaciones++;
            if (vaAntes(lista[j], lista[i])) {
                aux.push_back(lista[j]);
                j++;

            } else {
                aux.push_back(lista[i]);
                i++;
            }
        }
        while (i < mitad) {

            aux.push_back(lista[i]);
            i++;
        }
        while (j < fin) {

            aux.push_back(lista[j]);
            j++;
        }

        for (int k = 0; k < (int)aux.size(); k++) {

            lista[inicio + k] = aux[k];
        }
    }

    // DFS recursivo en preorden:
    void dfsRec(int ciudad, vector<bool> &visitado, vector<int> &orden) {

        visitado[ciudad] = true;
        orden.push_back(ciudad);

        for (Arista a : ady[ciudad]) {
            if (!visitado[a.destino]) {
                dfsRec(a.destino, visitado, orden);
            }
        }
    }

public:
    int numCiudades() {
        return nombres.size();
    }

    string nombre(int i) {
        return nombres[i];
    }

    string clave(int i) {
        return claves[i];
    }

    vector<Arista> vecinos(int i) {
        return ady[i];
    }

    HashTable &getTabla() {
        return tabla;
    }

    // Agrega ciudad
    int agregarCiudad(string nombre) {
        string clave = normalizar(nombre);
        int indice = tabla.search(clave);

        if (indice != -1) {
            return indice;
        }

        indice = nombres.size();
        nombres.push_back(nombre);
        claves.push_back(clave);
        ady.push_back(vector<Arista>());
        tabla.insert(clave, indice);
        return indice;
    }

    // Busca una ciudad por nombre 
    int buscar(string nombre, int &comparaciones) {
        string clave = normalizar(nombre);
        return tabla.search(clave, comparaciones);
    }

    int buscar(string nombre) {
        int comparaciones;
        return buscar(nombre, comparaciones);
    }

    bool existeArista(int origen, int destino) {
        for (Arista a : ady[origen]) {
            if (a.destino == destino) {
                return true;
            }
        }
        return false;
    }

    void agregarArista(int origen, Arista a) {
        ady[origen].push_back(a);
    }

    // Ordena vecinos de cada ciudad alfabeticamente.
    // insertion sort porque cada ciudad tiene pocos vecinos.
    void ordenarVecinos() {
        for (int c = 0; c < numCiudades(); c++) {
            for (int i = 1; i < (int)ady[c].size(); i++) {
                Arista actual = ady[c][i];
                int j = i - 1;
                while (j >= 0 && vaAntes(actual.destino, ady[c][j].destino)) {
                    ady[c][j + 1] = ady[c][j];
                    j--;
                }
                ady[c][j + 1] = actual;
            }
        }
    }

    // Ordeado por orden alafabetico
    vector<int> ciudadesOrdenadas(long long &comparaciones) {
        vector<int> lista;
        for (int i = 0; i < numCiudades(); i++) {
            lista.push_back(i);
        }

        comparaciones = 0;
        mergeSort(lista, 0, lista.size(), comparaciones);
        return lista;
    }

    vector<int> ciudadesOrdenadas() {
        long long comparaciones;
        return ciudadesOrdenadas(comparaciones);
    }

    // Ciudades que no se visitaron, en orden alfabetico
    vector<int> noAlcanzables(vector<bool> &visitado) {
        vector<int> faltan;
        vector<int> orden = ciudadesOrdenadas();
        for (int i = 0; i < (int)orden.size(); i++) {
            if (!visitado[orden[i]]) {
                faltan.push_back(orden[i]);
            }
        }
        return faltan;
    }

    // BFS con cola. 
    vector<int> bfs(int inicio, vector<int> &nivel) {
        vector<int> orden;
        nivel = vector<int>(numCiudades(), -1);  // -1 = no visitada
        queue<int> cola;

        nivel[inicio] = 0;
        cola.push(inicio);

        while (!cola.empty()) {
            int actual = cola.front();
            cola.pop();
            orden.push_back(actual);

            for (Arista a : ady[actual]) {
                if (nivel[a.destino] == -1) {
                    nivel[a.destino] = nivel[actual] + 1;
                    cola.push(a.destino);
                }
            }
        }
        return orden;
    }

    vector<int> dfs(int inicio) {
        vector<bool> visitado(numCiudades(), false);
        vector<int> orden;
        dfsRec(inicio, visitado, orden);
        return orden;
    }

    // Dijkstra con min-heap
    ResultadoDijkstra dijkstra(int origen, int destino, bool usarTren, bool usarKm) {
        ResultadoDijkstra resultado;
        vector<int> dist(numCiudades(), INF);
        vector<int> anterior(numCiudades(), -1);
        vector<bool> visitado(numCiudades(), false);
        MinHeap heap;

        dist[origen] = 0;
        heap.push({0, origen});

        while (!heap.empty()) {
            ElementoHeap sacado = heap.pop();
            int actual = sacado.ciudad;

            if (visitado[actual] || sacado.dist > dist[actual]) {
                resultado.descartados++;
                continue;
            }
            visitado[actual] = true;

            // Se llega al destino
            if (actual == destino) {
                break;
            }

            for (Arista a : ady[actual]) {
                int km;
                int minutos;
                if (usarTren) {
                    km = a.trenKm;
                    minutos = a.trenMin;
                } else {
                    km = a.carroKm;
                    minutos = a.carroMin;
                }

                // No hay conexion por este medio
                if (km == -1) {
                    continue;
                }

                int peso;
                if (usarKm) {
                    peso = km;

                } else {
                    peso = minutos;
                }

                // Ruta mas rapido
                int nuevaDist = dist[actual] + peso;
                if (nuevaDist < dist[a.destino]) {
                    dist[a.destino] = nuevaDist;
                    anterior[a.destino] = actual;
                    heap.push({dist[a.destino], a.destino});
                    resultado.relajaciones++;
                }
            }
        }

        resultado.push = heap.pushes;
        resultado.pop = heap.pops;

        // Nunca se llego al destino
        if (dist[destino] == INF) {
            return resultado;
        }
        resultado.hayRuta = true;

        // La ruta se arma del destino hacia atras
        vector<int> alReves;
        int ciudad = destino;
        while (ciudad != -1) {
            alReves.push_back(ciudad);
            ciudad = anterior[ciudad];
        }
        for (int i = (int)alReves.size() - 1; i >= 0; i--) {
            resultado.ruta.push_back(alReves[i]);
        }

        // Suma los km y minutos 
        for (int i = 0; i < (int)resultado.ruta.size() - 1; i++) {
            int desde = resultado.ruta[i];
            int hasta = resultado.ruta[i + 1];

            for (Arista a : ady[desde]) {
                if (a.destino == hasta) {
                    if (usarTren) {
                        resultado.km += a.trenKm;
                        resultado.minutos += a.trenMin;
                    } else {
                        resultado.km += a.carroKm;
                        resultado.minutos += a.carroMin;
                    }
                }
            }
            resultado.tramos++;
        }
        return resultado;
    }
};

#endif