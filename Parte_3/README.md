# Parte 3 · Python a C++

`py2cpp` lee Python por la entrada estándar y escribe un programa C++17 por la salida estándar. La ventana usa el mismo ejecutable. En Windows, abre `Traductor.pyw` con Python 3 y Tkinter. En Linux o macOS, compila primero y abre la ventana con `python3 Traductor.pyw`. Ambas ventanas usan `interfaz_traductores.py` en la raíz del proyecto.

1. Escribe o pega Python a la izquierda. **Usar ejemplo** carga un programa con factorial y un bucle.
2. Pulsa **Traducir** o Ctrl+Enter. El C++ aparece a la derecha. Una entrada inválida muestra un diagnóstico y resalta la línea correspondiente.
3. **Copiar C++** copia el resultado. Para compilarlo, deja `factorial.h` al lado del archivo generado o indica su carpeta con `g++ -I`.

Al pegar código, la ventana conserva los tabs y espacios. En el editor Python, un tab se muestra con saltos de ocho columnas. El botón Tab sigue la sangría de la línea o la del primer bloque del documento. En un documento sin sangría inserta cuatro espacios.

## Compilar y probar

En Linux o macOS se necesitan GNU Make, Flex, Bison 3.8 o posterior y un compilador C++17. La batería requiere Python 3.8 o posterior. En macOS se puede indicar un Bison reciente con `make BISON=/ruta/a/bison`.

Desde la raíz del proyecto:

~~~sh
make
make test
make test-roundtrip
Parte_3/py2cpp < programa.py > programa.cpp
g++ -std=c++17 -I Parte_3 programa.cpp -o programa
./programa
~~~

`make test` ejecuta las tres baterías y la prueba de ida y vuelta. `make -C Parte_3 test` ejecuta solo la de Python → C++. `make -C Parte_3 test-ui` prueba la ventana cuando hay una pantalla disponible.

En Windows, los ejecutables están en `Parte_2/build/windows` y `Parte_3/build/windows`. Para regenerarlos desde PowerShell en la raíz, inicia Docker Desktop y usa el entorno de compilación de la parte 1. Omite el primer comando si la imagen ya existe.

~~~powershell
Get-Content -Raw '.\Parte_1\Dockerfile' | docker build --tag parte1-calculadoras-toolchain -
$projectPath = (Get-Location).Path
docker run --rm --mount "type=bind,source=$projectPath,target=/project" --workdir /project parte1-calculadoras-toolchain sh -ec 'make -j4 test && make windows && python3 Parte_3/tests/test_py2cpp.py Parte_3/py2cpp --save-baseline Parte_3/build/expected.json'
python Parte_3/tests/test_py2cpp.py Parte_3/build/windows/py2cpp.exe --compare-baseline Parte_3/build/expected.json
python Parte_3/tests/test_gui.py
pythonw .\Parte_3\Traductor.pyw
~~~

Un resultado correcto devuelve 0. Un error de entrada devuelve 1 y escribe en stdout un diagnóstico léxico, de sangría, sintáctico o semántico, con el número de línea. Se emite el C++ solo al terminar la verificación. Un fallo interno devuelve 2 y escribe en stderr.

## Archivos

| Archivo | Responsabilidad |
| --- | --- |
| `src/lexer.l` y `src/layout.cpp` | Tokens, saltos lógicos y pila de niveles de sangría. |
| `src/parser.y` | Gramática Bison, precedencia y acciones con atributos de tipo. |
| `src/literals.cpp` | Lectura de enteros, reales, booleanos y cadenas. |
| `src/expressions.cpp` | Operadores, cortocircuito y traducción de divisiones. |
| `src/facts.cpp` | Propagación acotada de valores conocidos para comprobar inicialización. |
| `src/translation.cpp` | Tabla de símbolos, verificación de asignaciones y emisión de C++17. |
| `factorial.h` | Función que acompaña al enunciado. |
| `tests/` | Ejemplos, diagnósticos, comparación con CPython e integración con la parte 2. |

## Tokens y sangría

| Familia | Regla |
| --- | --- |
| Identificador | `[A-Za-z_][A-Za-z0-9_]*` y comprobación de palabras reservadas. |
| Enteros | Dígitos con separadores opcionales `_`. También se reconocen `0b`, `0o` y `0x`. |
| Reales | Punto decimal o exponente de la forma `[eE][+-]?DÍGITOS`. |
| Cadenas | Comillas simples o dobles, con escapes de una línea y texto UTF-8. |
| Operadores y delimitadores | `+ - * / // < <= > >= == != and or not = ( ) : ,`. |
| Estructura | `NEWLINE` al cerrar una línea lógica, `INDENT` al abrir nivel y un `DEDENT` por cada nivel cerrado. |

Flex mide las sangrías con dos columnas. En la visual, el tab avanza al siguiente múltiplo de ocho. En la alternativa, cada tab o espacio avanza uno. Un nivel nuevo debe aumentar ambas columnas y un nivel repetido o recuperado debe coincidir en ambas. La segunda medida detecta mezclas ambiguas aunque parezcan alineadas. Se ignoran las líneas vacías y de comentario y se suspende el conteo dentro de paréntesis. Al EOF se cierra la última línea lógica y se desapilan los niveles abiertos.

La profundidad de anidamiento puede crecer y cada cierre depende del nivel que quedó en el tope. Por eso Flex usa una pila. Una expresión regular por sí sola no dispone de esa memoria. Bison consume `INDENT` y `DEDENT` como la apertura y el cierre de una suite. La sangría pone cada `else` en su lugar.

## Gramática y semántica

~~~text
programa       ::= importación_optativa sentencias
sentencias     ::= ε | sentencias sentencia
sentencia      ::= simple NEWLINE | "if" expresión ":" suite alternativas
                 | "while" expresión ":" suite
suite          ::= NEWLINE INDENT sentencias DEDENT | simple NEWLINE
alternativas   ::= ε | "else" ":" suite | "elif" expresión ":" suite alternativas
simple         ::= ID "=" expresión | "pass" | "print" "(" salida ")"
salida         ::= expresión | cadena_con_paréntesis | "format" "(" expresión "," CADENA ")"
expresión      ::= comparandos | "not" expresión | expresión ("and" | "or") expresión
comparandos    ::= aritmética | comparandos operador_relacional aritmética
aritmética     ::= literal_numérico | booleano | ID | "(" expresión ")"
                 | "factorial" "(" expresión ")" | "-" aritmética
                 | aritmética operador_aritmético aritmética
~~~

La precedencia, de menor a mayor, es `or`, `and`, `not`, comparaciones, suma y resta, multiplicación y divisiones, y menos unario. Los operadores aritméticos binarios asocian a la izquierda. Las comparaciones encadenadas se procesan en orden con cortocircuito y conservando el operando intermedio. Bison guarda tipos y código en atributos `variant` de C++. Su informe queda en `build/native/parser.output`. Los conflictos sin resolver detienen la compilación.

- **Ámbito y tipos.** La primera asignación fija el tipo de una variable. Las declaraciones C++ se emiten una vez al principio de `main`, como `long long`, `double` o `bool`, con un valor inicial neutro. La verificación del Python original se hace antes de emitirlas y exige una asignación real antes de la lectura. Se combinan los caminos de cada `if` y se reconocen entradas de bucle demostrables mediante valores conocidos. Cuando la comprobación no puede garantizar la asignación, informa un error.
- **Divisiones.** `/` genera una división real. `//` genera una división entera. Para signos opuestos, si el cociente truncado tiene resto, se le resta uno para obtener el piso de Python. Se usan temporales para evaluar cada operando una vez y respetar el cortocircuito.
- **Impresión.** Los booleanos se emiten como `"True"` o `"False"`. Los reales de `print(e)` se imprimen con 17 cifras significativas y se restablece la precisión a 6 en la misma sentencia. `print(format(e, ".6g"))`, que usa la parte 2 para conservar `cout`, vuelve a `cout` ordinario. `cpp2py` reconoce la variante con `setprecision` para el viaje inverso.
- **Alcance del subconjunto.** `//` se trata como operador de enteros, y las variables mantienen su tipo. En una expresión de valor, `and` y `or` requieren operandos del mismo tipo o un resultado decidible por cortocircuito. Los números deben mantenerse dentro de sus tipos. La división real de enteros usa la conversión estándar a `double`. Las cadenas de salida representan texto sin bytes nulos. Los programas válidos usan factorial de enteros no negativos con resultado representable.

## Revisión

| Punto del enunciado | Cómo se verifica |
| --- | --- |
| Analizadores Flex/Bison y salida C++17 | `make`, informe de Bison y compilación de cada traducción con `g++ -std=c++17`. |
| Ejemplos y programas propios | Los cuatro ejemplos se ejecutan, junto a programas de bucles, condicionales, precedencia, tipos y alcance. |
| Tabs, espacios y dedents | Casos positivos y negativos, además de una matriz que comprueba aceptación y número de línea frente a CPython. |
| Equivalencia | Se ejecuta el original y la traducción. Las líneas de texto, enteros y booleanos se comparan exactamente. Para reales se aplica la tolerancia del enunciado. |
| Compatibilidad entre traductores | Desde la raíz, `make test-roundtrip` ejecuta programas completos en ambas direcciones y compara sus salidas. |
| Interfaz | `tests/test_gui.py` verifica pegado con tabs, botón, atajo, copia, resaltado y recuperación. |

Codex generó el código y ejecutó las pruebas. El enunciado restringe el uso de agentes para resolver o ejecutar el proyecto y pide guardar el transcript completo de las interacciones con LLMs.
