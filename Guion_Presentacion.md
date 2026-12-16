# Guion de la presentación

Duración prevista de las diapositivas 1 a 14: unos 6 min 35 s. Las diapositivas 15 a 24 son un anexo para preguntas de defensa y no se presentan.

## Diapositiva 1 · Presentación · Juan Diego Cadena · 15 s

Somos Juan Diego Cadena y Pablo Jarrin. Vamos a recorrer las reglas de Flex, las gramáticas de Bison y las dos formas en que aparece una pila en el proyecto.

## Diapositiva 2 · Flujo del proyecto · Juan Diego Cadena · 25 s

El flujo tiene dos niveles. Flex reconoce unidades pequeñas, como un numeral o un identificador. Esas unidades llegan a Bison como tokens. Bison reconoce estructuras formadas por varios tokens, como una expresión con paréntesis o un bloque dentro de otro. En Python agregamos una pila de columnas a la etapa léxica para generar INDENT y DEDENT.

## Diapositiva 3 · Lexer de las calculadoras · Juan Diego Cadena · 22 s

El archivo calc.l define dos modos de Flex. En modo binario se reconoce una secuencia de ceros y unos. En modo romano, la expresión regular combina las posiciones del numeral. Las dos reglas devuelven NUMERO, así que Bison usa una sola gramática para los dos formatos.

## Diapositiva 4 · Gramática de las calculadoras · Juan Diego Cadena · 24 s

Esta lista es la gramática que Bison extrae de calc.y. A la izquierda de cada producción hay un solo no terminal. Entrada permite repetir líneas. Cada línea válida contiene una expresión y el fin de línea. La recursión en expr permite agrupar subexpresiones y anidar paréntesis.

## Diapositiva 5 · Precedencia y árbol · Juan Diego Cadena · 24 s

Las declaraciones de precedencia aumentan de prioridad en orden. La suma y la resta quedan abajo. La multiplicación y la división quedan en el medio, y el factorial arriba. Si activamos ARBOL, la acción de cada reducción construye un nodo expr a partir de sus hijos. Así podemos mostrar en un archivo de texto cómo quedó agrupada la expresión.

## Diapositiva 6 · Lexer de C++ · Juan Diego Cadena · 27 s

El lexer de C++ distingue varios tipos de lexemas. Un identificador empieza con una letra o un guion bajo y después admite dígitos. Los números reales tienen variantes con punto o con exponente. Flex busca la coincidencia más larga y, si hay empate, gana la primera regla. Pablo va a mostrar cómo la gramática usa estos tokens para estructurar el programa.

## Diapositiva 7 · Gramática de C++ · Pablo Jarrin · 24 s

El símbolo programa define el esqueleto de main. Sents permite una secuencia de sentencias. Un bloque se abre con una llave y se cierra con la otra. Las producciones de if y while reciben una sentencia como cuerpo, y esa sentencia puede ser otro condicional, un lazo o un bloque completo.

## Diapositiva 8 · Dangling else · Pablo Jarrin · 25 s

Al ver ELSE, este estado tiene dos posibilidades. En la regla corta, el punto está al final y permite reducir. En la regla larga, el punto está antes de ELSE y permite desplazar. SIN_ELSE tiene menor precedencia que ELSE. Por eso Bison resuelve el conflicto desplazando, y el else queda asociado al if interior.

## Diapositiva 9 · División · Pablo Jarrin · 25 s

En C++ el tipo de los operandos decide qué hace la barra. Entre dos int trunca hacia cero, y con un double es la división real. Python separa los dos operadores: la barra simple siempre es real y la doble barra redondea hacia abajo. Por eso cada expresión lleva su tipo en el valor semántico y la tabla de símbolos guarda el tipo de cada variable. Si ningún operando puede ser negativo, basta con a // b. En el caso general, cuando hay resto y los signos son distintos, el piso queda una unidad por debajo, así que le sumamos uno. Las expresiones no tienen efectos secundarios, así que repetir a y b no cambia el resultado.

## Diapositiva 10 · Lexer de Python · Pablo Jarrin · 24 s

Para Python, Flex sigue reconociendo palabras clave, operadores y literales. El acento circunflejo ancla la regla de sangría al inicio de la línea. Medimos el ancho y producimos un token interno SANGRIA. Las líneas vacías y las que solo tienen un comentario no cuentan para este cálculo.

## Diapositiva 11 · Pila de sangría · Pablo Jarrin · 30 s

La pila empieza con la columna cero. Si la columna aumenta, agregamos un nivel y emitimos INDENT. Si disminuye, cerramos todos los niveles necesarios y emitimos un DEDENT por cada uno. Al final verificamos que la columna coincida con un nivel abierto. Esta es la pila explícita del analizador de Python. Es distinta de la pila de estados que Bison usa al analizar el programa.

## Diapositiva 12 · Gramática de Python · Pablo Jarrin · 25 s

Suite representa el cuerpo de un if o de un while. Puede ser una sentencia simple en la misma línea o una secuencia de sentencias delimitada por INDENT y DEDENT. Como una sentencia puede contener otra suite, los bloques se pueden anidar. En esta gramática, la sangría determina dónde termina el cuerpo de un condicional.

## Diapositiva 13 · Demo en vivo · 90 s

Preparación: compilar con `make` en WSL antes de empezar y abrir la terminal en la carpeta del proyecto.

### Juan Diego Cadena · 40 s

Pasemos a la terminal. Este es el programa de la demo: un while que recorre los números del uno al cinco. Adentro hay un if con otro if y un else anidados, y al final acumula factoriales. Lo traduzco con la traza activada.

```bash
TRAZA=1 ./cpp2py < pruebas/cpp/16_demo_presentacion.cpp > demo.py 2> traza.txt
```

En traza.txt aparecen los tokens WHILE, IF, FACTORIAL y ELSE en el orden en que los entrega Flex. También se ve que Bison reduce el if-else interior antes que el exterior.

### Pablo Jarrin · 50 s

Abro el Python que se acaba de generar. El while y los dos if quedaron con sangría, y el else quedó al nivel del if interior, como dijimos en el dangling else. Ahora ejecuto los dos programas.

```bash
g++ -std=c++17 -I. pruebas/cpp/16_demo_presentacion.cpp -o demo && ./demo
python3 demo.py
```

Los dos imprimen impar, par, impar, par grande, impar, ciento cincuenta y tres y treinta coma seis. Ciento cincuenta y tres es la suma de los factoriales del uno al cinco, y treinta coma seis su promedio.

Si sobra tiempo, mostrar el árbol de la calculadora:

```bash
printf '11!\n1 / 0\n10 - 1\n' | ARBOL=1 ./calc_bin
```

Abrir arbol_bin.txt. La segunda línea da error y la tercera se evalúa igual, así que el programa se recupera.

## Diapositiva 14 · Pruebas y límites · Pablo Jarrin · 15 s

Para lo que no cabe en la demo usamos make test. Traduce cada programa, ejecuta el original y la traducción, y compara las salidas. Pasan las cincuenta y cinco pruebas. Incluyen los ejemplos del enunciado, nuestros programas, errores léxicos, sintácticos y semánticos, y la ida y vuelta de C++ a Python y de nuevo a C++. Como límites, no reproducimos desbordamientos fuera de 64 bits, y algunas mezclas de tabs y espacios que Python rechaza pasan nuestro análisis. Gracias.

## Anexo de defensa · diapositivas 15 a 24

Solo se muestran si el profesor pregunta. Cada una tiene en sus notas la explicación y las líneas de código de referencia.

- 15: código que genera Flex, la tabla de transiciones del autómata.
- 16: código que genera Bison, desplazamiento, reducción y la pila LALR con YYPOPSTACK.
- 17: expresión regular de los numerales romanos y la regla de coincidencia más larga.
- 18: recuperación de errores con la producción `error FIN_LINEA` y `yyerrok`.
- 19: condición de inicio COMENTARIO para los comentarios de bloque en C++.
- 20: precedencia de operadores lógicos y de comparación en cpp2py.
- 21: cálculo de columnas con tabs y la cola de tokens INDENT/DEDENT al final del archivo.
- 22: precedencia en py2cpp, con `not`, comparaciones no asociativas y la doble barra.
- 23: por qué la sangría anidada no es regular, con la intersección con I*D*.
- 24: lema de bombeo para el lenguaje de copia y su relación con la tabla de símbolos.
