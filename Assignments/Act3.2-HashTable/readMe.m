Allison CHarlize Arriaza Chachagua 
A00844457

## Preguntas

### 1. ¿Por qué sin lápidas fallan búsquedas de alumnos que sí están inscritos? ¿Por qué en encadenamiento no pasa?

En sondeo lineal, cuando una matrícula tiene una colisión se guarda en alguna de las siguientes casillas. Si al eliminar una matrícula dejamos su casilla vacía,
la búsqueda puede detenerse antes de llegar a la matrícula quese está busacando. 
Por ejemplo, A00844457 tiene un hash de 17, pero está guardada en la casilla 28. Al eliminar la matrícula que estaba en la posición 17 sin utilizar 
lápidas, el programa deja de buscar desde el primer sondeo, aunque A00844457 siga registrada.

En encadenamiento esto no pasa porque las matrículas con el mismo hash se guardan en una lista. 
Al eliminar una de ellas, todavía podemos recorrer la lista y encontrar las demás.

### 2. En el paso 3, buscar A01287161 (que se dio de baja) cuesta muchos sondeos. ¿Por qué? ¿Qué pasaría si hubiera cientos de bajas?

El programa no puede detenerse al encontrar una lápida porque existe la posibilidad de que la matrícula esté guardada más adelante. En el caso de A01287161, 
todas las casillas desde la 10 hasta la 29 están ocupadas o borradas,por lo que se realizan 21 sondeos hasta encontrar la casilla vacía en la posición 30. 
Si se tuveira cientos de bajas en una tabla más grande, las búsquedas podrían seguir siendo tardadas aunque quedaran pocos alumnos inscritos,
debido a la cantidad de lápidas acumuladas. Podríamos hacer un rehash para eliminarlas, ya que únicamente se vuelven a insertar las matrículas que siguen 
registradas.

### 3. ¿Qué habría pasado en el paso 4 con A00846007 si insertar usara la primera lápida sin seguir buscando?

Tendríamos la misma matrícula guardada en dos posiciones diferentes, en la 17 y en la 18,
donde ya estaba registrada. Por eso, en mi código guardo la posición de la primera lápida que encuentro, pero sigo buscando para comprobar que la matrícula 
no exista. Si la encuentro más adelante, rechazo la inserción y, si no está registrada, puedo aprovechar la posición que había guardado.

### 4. Con α = 0.90, ¿cuál método se degrada más y por qué? ¿Qué cambia con m = 67?

El sondeo lineal, porque al tener casi toda la tabla ocupada, las colisiones hacen que se formen bloques cada vez más largos. En las pruebas con 31 casillas 
se llegó a tener un bloque de 26 y un promedio de 2.821 sondeos por búsqueda, mientras que en encadenamiento el promedio fue de 1.536 comparaciones. 
En este último, aunque haya colisiones solo tenemos que recorrer la lista correspondiente.
Al aumentar el tamaño de la tabla a 67, el factor de carga bajó a 0.42 y el bloque más largo pasó de 26 a 4 casillas. La diferencia entre ambos métodos ya era
bastante pequeña, pues se obtuvo un promedio de 1.107 comparaciones en encadenamiento y 1.179 sondeos en sondeo lineal.

### 5. ¿Qué hace buena o mala a una función hash para matrículas? Usa los datos de tu tabla.

Para mí, lo importante de una función hash es que aproveche la mayor cantidad de casillas disponibles. Con la función que implementé, en la tabla de 31 quedaron 12 casillas
vacías, la lista más larga fue de 3 elementos y el bloque más largo fue de 25 casillas. Con la función módulo obtuve 14 casillas vacías, una lista de 4 elementos y un bloque de 26,
por lo que mi función tuvo resultados un poco mejores.

En el caso de la función polinomial, no fue conveniente utilizar una base de 31 con una tabla del mismo tamaño, porque al hacer el módulo el 
resultado termina dependiendo únicamente del último dígito de la matrícula. Esto explica por qué quedaron 21 casillas vacías y se llegó a tener una lista 
de 7 elementos.

La misma función dio mejores resultados con una tabla de 67 casillas. De hecho, en mis pruebas hubo una mayor diferencia al aumentar el tamaño de la tabla 
que al cambiar de función hash.