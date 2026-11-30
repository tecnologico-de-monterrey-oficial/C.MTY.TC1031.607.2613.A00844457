
# Evidencia 3 - Heap, Heap Sort y BST

Nombre: Allison Charlize Arriaza Chachagua  
Matrícula: A00844457  
Grupo: 607

## Descripción
El programa permite leer, validar y analizar los registros de unan bitácora utilizando Heap, Heap Sort y BST.

## Estructura de archivos
- `Heap.h`: implementación del Heap.
- `HeapSort.h`: algoritmo de ordenamiento Heap Sort.
- `BST.h`: implementación del árbol binario de búsqueda.
- `NodeT.h`: estructura de los nodos del BST.
- `Registro.h`: lectura, validación y comparación de los registros.
- `main.cpp`: programa principal y menú de opciones.
- `tests.cpp`: pruebas de las estructuras de datos.
- `log607-3.json`: archivo original de la bitácora.
- `output607-1.out`: registros ordenados de mayor a menor.
- `output607-2.out`: registros ordenados de menor a mayor.
- `README.md`: instrucciones del programa.

## Compilación y ejecución
Para compilar el programa principal:

```bash
g++ -std=c++17 main.cpp -o main
```

Para ejecutarlo:
```bash
./main
```

Para compilar y ejecutar las pruebas:
```bash
g++ -std=c++17 tests.cpp -o tests
./tests
```

El archivo log607-3.json debe encontrarse en la misma carpeta desde la que se ejecuta el programa.

## Opciones del programa
1. Ordenar los registros de mayor a menor (MaxHeap).
2. Ordenar los registros de menor a mayor (MinHeap).
3. Mostrar las diez IPs con mayor cantidad de registros.
4. Buscar una dirección IP.
5. Salir del programa.

## Uso de inteligencia artificial

Utilicé Claude como herramienta de apoyo durante el desarrollo de la evidencia, principalmente para la lectura del archivo JSON, la comparación de las direcciones IP y el cálculo de la altura del BST balanceado.

También realicé consultas sobre funciones que desconocía y alternativas para poder simplificar algunas partes del código.
Las consultas y las dificultades que tuve al utilizar la IA se encuentran documentadas en la reflexión individual.

## Video explicativo
https://drive.google.com/drive/folders/1V4Zhls7bKD09dSxA9cLbRFVtkeBr5-1L?usp=sharing
