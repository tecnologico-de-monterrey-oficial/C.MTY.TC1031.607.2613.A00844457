# Evidencia 4 - Rutas entre ciudades de Europa
Allison Charlize Arriaza Chachagua  
A00844457

## Descripción
En esta evidencia se trabajó con un grafo dirigido para representar las conexiones entre diferentes ciudades de Europa. Se utilizó una tabla hash para buscar 
las ciudades por nombre y se implementaron los recorridos BFS y DFS, además del algoritmo de Dijkstra para encontrar
las rutas más cortas y rápidas en tren y carro.

## Archivos
- `main.cpp`: lectura del CSV, validaciones y menú.
- `Grafo.h`: implementación del grafo, Merge Sort, BFS, DFS y Dijkstra.
- `HashTable.h`: tabla hash por encadenamiento y rehash.
- `miniHeap.h`: min-heap utilizado en Dijkstra.
- `tests.cpp`: pruebas de funcionamiento.
- `EuropeCities2026.csv`: datos de las ciudades y sus conexiones.

## Compilación y ejecución
Para compilar el programa:

```bash
g++ -std=c++17 main.cpp -o app
```

Para ejecutarlo:

```bash
./app
```

El archivo `EuropeCities2026.csv` debe estar en la carpeta desde donde se ejecuta el programa.
## Archivos de salida

- `output602-1.out`: ciudades en orden alfabético.
- `output602-2.out`: lista de adyacencias.
- `output602-3.out`: recorrido BFS.
- `output602-4.out`: recorrido DFS.

La última ciudad que utilicé para los recorridos BFS y DFS fue Madrid.
## Pruebas obligatorias

### Lectura y validación del CSV
De los 237 renglones del archivo, 7 fueron descartados por contener datos inválidos.
```text
Linea 44: origen y destino son la misma ciudad
Linea 55: un tiempo no tiene formato h:mm
Linea 68: no tiene  6 campos
Linea 103: la ciudad de origen o de destino viene vacia
Linea 118: una distancia no es un entero positivo
Linea 191: conexion repetida Riga -- Tallinn
Linea 236: vienen vacios los datos de tren y de carro

Renglones leidos     : 237
Renglones validos    : 230
Renglones descartados: 7
Ciudades             : 85
Estadisticas de la tabla hash
  m               : 197
  n               : 85
  alfa            : 0.431472
  Casillas vacias : 127
  Lista mas larga : 3
  Rehashes        : 4
```



### Opción 1: Orden alfabético

```text
45. Madrid
46. Málaga
47. Marseille
48. Milan
49. Montpellier
50. Munich
51. Napoles
52. Nice
53. Oslo
54. Östersund
55. Pamplona
56. Paris

Algoritmo: Merge Sort
Ciudades: 85
Comparaciones: 433
Tu prediccion: 40 y 60
Comparacion sin normalizar: Las letras con acentos podrían afectar el orden alfabético
```

El orden completo de las ciudades se encuentra en `output602-1.out`.


### Opción 2: Lista de adyacencias
```text
Aberdeen -> Edinburgh (tren 3:50 262 km | carro 2:54 250 km)
Akureyri -> Reykjavik (tren -- | carro 4:48 388 km)
Amsterdam -> Berlin (tren 3:19 650 km | carro 7:17 657 km), Brussels (tren 2:25 214 km | carro 2:54 208 km), Cologne (tren 3:20 220 km | carro 2:54 208 km)

Estadisticas de la tabla hash
  m               : 197
  n               : 85
  alfa            : 0.431472
  Casillas vacias : 127
  Lista mas larga : 3
  Rehashes        : 4
```

La lista completa se encuentra en `output602-2.out`.


### Opción 3: BFS y DFS
Ciudad de inicio: Madrid.

**BFS**
```text
Madrid                   nivel 0
Barcelona                nivel 1
Bordeaux                 nivel 1
Málaga                   nivel 1
Pamplona                 nivel 1
Santander                nivel 1
Santiago de Compostela   nivel 1
Sevilla                  nivel 1
Valencia                 nivel 1
Montpellier              nivel 2
Lyon                     nivel 2
Paris                    nivel 2
Faro                     nivel 2
...
Bari                     nivel 12

No alcanzables: Akureyri, Höfn, Reykjavik
```

**DFS**
```text
1  Madrid
2  Barcelona
3  Montpellier
4  Marseille
5  Lyon
6  Bern
7  Frankfurt
8  Brussels
9  Amsterdam
10  Berlin
...
82  Santiago de Compostela

No alcanzables: Akureyri, Höfn, Reykjavik
```

En ambos recorridos se visitaron 82 de las 85 ciudades. Los recorridos completos se encuentran en `output602-3.out` y `output602-4.out`.


### Opción 4: Rutas entre ciudades
**Prueba 1: Barcelona -> Sevilla**

```text
Prediccion: la ruta mas corta y la mas rapida seran la misma? No, porque la ruta con menos kilometros no necesariamente es la mas rapida.
Prediccion: sera mas rapido el tren o el carro? Tren

TREN - mas corta (km)
  Ruta      : Barcelona -> Sevilla
  Distancia : 550 km
  Tiempo    : 5:40 h
  Tramos    : 1
  Contadores: push 10, pop 6, pop descartados 0, relajaciones 9

TREN - mas rapida (minutos)
  Ruta      : Barcelona -> Madrid -> Sevilla
  Distancia : 1099 km
  Tiempo    : 5:20 h
  Tramos    : 2
  Contadores: push 17, pop 7, pop descartados 0, relajaciones 16

CARRO - mas corta (km)
  Ruta      : Barcelona -> Sevilla
  Distancia : 994 km
  Tiempo    : 9:49 h
  Tramos    : 1
  Contadores: push 22, pop 11, pop descartados 0, relajaciones 21

CARRO - mas rapida (minutos)
  Ruta      : Barcelona -> Sevilla
  Distancia : 994 km
  Tiempo    : 9:49 h
  Tramos    : 1
  Contadores: push 18, pop 9, pop descartados 1, relajaciones 17

En tren, la ruta mas corta y la mas rapida son DIFERENTES.
Es mas rapido el tren.
```


**Prueba 2: Sevilla -> Barcelona**
```text
Prediccion: la ruta mas corta y la mas rapida seran la misma? No
Prediccion: sera mas rapido el tren o el carro? Tren

TREN - mas corta (km)
  Ruta      : Sevilla -> Barcelona
  Distancia : 550 km
  Tiempo    : 5:40 h
  Tramos    : 1
  Contadores: push 12, pop 5, pop descartados 0, relajaciones 11

TREN - mas rapida (minutos)
  Ruta      : Sevilla -> Madrid -> Barcelona
  Distancia : 1099 km
  Tiempo    : 5:05 h
  Tramos    : 2
  Contadores: push 11, pop 3, pop descartados 0, relajaciones 10

CARRO - mas corta (km)
  Ruta      : Sevilla -> Barcelona
  Distancia : 993 km
  Tiempo    : 10:16 h
  Tramos    : 1
  Contadores: push 12, pop 11, pop descartados 0, relajaciones 11

CARRO - mas rapida (minutos)
  Ruta      : Sevilla -> Madrid -> Barcelona
  Distancia : 1056 km
  Tiempo    : 9:20 h
  Tramos    : 2
  Contadores: push 13, pop 11, pop descartados 0, relajaciones 12

En tren, la ruta mas corta y la mas rapida son DIFERENTES.
En carro, la ruta mas corta y la mas rapida son DIFERENTES.
Es mas rapido el tren.
```


**Prueba 3: Madrid -> Reykjavik**
```text
Prediccion: la ruta mas corta y la mas rapida seran la misma? No
Prediccion: sera mas rapido el tren o el carro? tren

TREN - mas corta (km)
  No hay ruta en tren de Madrid a Reykjavik
  Contadores: push 83, pop 83, pop descartados 2, relajaciones 82

TREN - mas rapida (minutos)
  No hay ruta en tren de Madrid a Reykjavik
  Contadores: push 87, pop 87, pop descartados 6, relajaciones 86

CARRO - mas corta (km)
  No hay ruta en carro de Madrid a Reykjavik
  Contadores: push 85, pop 85, pop descartados 3, relajaciones 84

CARRO - mas rapida (minutos)
  No hay ruta en carro de Madrid a Reykjavik
  Contadores: push 83, pop 83, pop descartados 1, relajaciones 82

No existe ninguna ruta, ni en tren ni en carro.
```


### Experimento B.3: Comparación de funciones hash
```text
Que tan larga crees que sera la lista mayor con la funcion polinomial? 3 elementos
con la funcion del primer caracter? 8 elementos

Funcion hash            Polinomial      Primer caracter
m final                 197             197
alfa                    0.431           0.431
Casillas vacias         127             176
Lista mas larga         3               15
Comparaciones promedio  1.200           3.647
```


## Pruebas unitarias
Para compilar y ejecutar las pruebas:

```bash
g++ -std=c++17 tests.cpp -o tests
./tests
```

### Resultados

```text
== Normalizacion ==
[Ok]    Málaga -> malaga
[Ok]    Östersund -> ostersund
[Ok]    MALAGA -> malaga

Tabla hash ===========
[Ok]    Tamano de la tabla con 8 claves
[Ok]    Sin rehash
[Ok]    Tamano de la tabla con 9 claves
[Ok]    Se hizo un rehash
[Ok]    encuentra paris despues del rehash
[Ok]    una clave que no existe regresa -1

Min-heap ===========
[Ok]    el heap saca de menor a mayor

Grafo: busqueda y orden =======
[Ok]    Buscar AVILA
[Ok]    Buscar avila
[Ok]    orden alfabetico correcto

BFS y DFS desde Ávila ======
[Ok]    Recorrido BFS
[Ok]    Girona: nivel 1
[Ok]    Denia: nivel 2
[Ok]    Elche: nivel 3
[Ok]    No se llega a Ferrol
[Ok]    Recorrido DFS

Dijkstra Ávila -> Elche =====
[Ok]    Hay ruta en tren
[Ok]    Distancia en tren: 190 km
[Ok]    Tiempo en tren: 120 min
[Ok]    Tramos: 4
[Ok]    Push: 6
[Ok]    Pop: 6
[Ok]    Descartados: 1
[Ok]    Relajaciones: 5
[Ok]    Carro por km: 205 km
[Ok]    Ruta mas corta en carro
[Ok]    Carro por minutos: 115 min
[Ok]    Ruta mas rapida en carro

Grafo dirigido y casos sin ruta =======
[Ok]    Elche -> Ávila en tren: 300 km
[Ok]    No hay ruta a Ferrol en tren
[Ok]    No hay ruta a Ferrol en carro
[Ok]    No hay ruta a Girona en tren
[Ok]    Hay ruta a Girona en carro

36 aprobadas, 0 fallidas
```

## Video
https://drive.google.com/drive/folders/1H2jdRdagfyVLzXr78MdtBiL5TzUk1f7o?usp=sharing