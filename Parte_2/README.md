# Parte 2 · C++ a Python

`cpp2py` traduce por entrada y salida estándar. Espera el esqueleto `int main() { … return 0; }` del enunciado, con las sentencias del subconjunto. La ventana usa el mismo ejecutable.

## Abrir la ventana

En Windows, abre `Traductor.pyw` con Python 3 y Tkinter. El ejecutable de Windows está en `build/windows/cpp2py.exe`. En Linux o macOS, compila con `make` y usa `python3 Traductor.pyw`. Ambas direcciones reutilizan `interfaz_traductores.py` en la raíz del proyecto.

1. Escribe o pega C++ a la izquierda. **Usar ejemplo** carga un programa con `while` y factorial.
2. Pulsa **Traducir** o Ctrl+Enter. El Python aparece a la derecha. Si hay un error, el diagnóstico sale debajo y se resalta la línea de C++.
3. Usa **Copiar Python** para llevarte el resultado. La ventana da hasta diez segundos al proceso de traducción.

## Compilar y probar

En Linux o macOS se necesitan GNU Make, Flex, Bison 3.8 o posterior y un compilador C++17. La batería requiere Python 3.8 o posterior. En macOS, indica la ruta de un Bison reciente con `make BISON=/ruta/a/bison` si el del sistema es antiguo.

~~~sh
make
make test
./cpp2py < programa.cpp > programa.py
python3 programa.py
make test-ui
~~~

Para regenerar el ejecutable de Windows, abre PowerShell en `Parte_2` con Docker Desktop iniciado. Se reutiliza el entorno de compilación de la parte 1. Si la imagen ya existe, puedes empezar por `$parte2Path`.

~~~powershell
Get-Content -Raw '..\Parte_1\Dockerfile' | docker build --tag parte1-calculadoras-toolchain -
$parte2Path = (Get-Location).Path
docker run --rm --mount "type=bind,source=$parte2Path,target=/project" --workdir /project parte1-calculadoras-toolchain sh -ec 'make -j4 all windows && python3 tests/test_cpp2py.py ./cpp2py --save-baseline build/expected.json'
python tests/test_cpp2py.py build/windows/cpp2py.exe --compare-baseline build/expected.json
python tests/test_gui.py
pythonw .\Traductor.pyw
~~~

El código de salida es 0 con una traducción y 1 con un error de entrada. Los diagnósticos de entrada van a stdout en una sola línea. Se genera toda la traducción antes de imprimirla, así un error al final del programa tampoco deja Python parcial. Un problema interno devuelve 2 y escribe en stderr.

## Código y gramática

| Archivo | Qué hace |
| --- | --- |
| `src/lexer.l` | Reconoce tokens con Flex, cuenta líneas y omite comentarios y directivas. |
| `src/parser.y` | Reconoce el esqueleto y las sentencias, resuelve precedencias y construye los atributos semánticos. |
| `src/expressions.cpp` | Traduce operadores, promociones, división, factorial y cortocircuito. |
| `src/translation.cpp` | Mantiene símbolos y alcances, verifica inicialización y emite Python con cuatro espacios por nivel. |
| `src/literals.cpp` | Valida y convierte enteros, reales, booleanos y cadenas. |
| `factorial.h` | Contiene la función C++ del enunciado, usada para compilar los originales. |

Estas son las producciones principales. `flujo` acepta `cout` o `std::cout` y `fin_salida` acepta `endl` o `std::endl`.

~~~text
programa      ::= preámbulo "int" "main" "(" ")" "{" sentencias "return" "0" ";" "}"
preámbulo     ::= ε | preámbulo "using" "namespace" "std" ";"
sentencias    ::= ε | sentencias sentencia
tipo          ::= "int" | "long" "long" | "double" | "bool"
sentencia     ::= tipo ID ";" | tipo ID "=" expresión ";" | ID "=" expresión ";"
                | flujo "<<" salida "<<" fin_salida ";"
                | "{" sentencias "}"
                | "if" "(" expresión ")" sentencia
                | "if" "(" expresión ")" sentencia "else" sentencia
                | "while" "(" expresión ")" sentencia
salida        ::= aritmética | cadena_salida
cadena_salida ::= CADENA | "(" cadena_salida ")"
expresión     ::= aritmética | expresión operador_de_comparación_o_lógico expresión
aritmética    ::= ENTERO | DOUBLE_LITERAL | "true" | "false" | ID | "(" expresión ")"
                | "factorial" "(" expresión ")" | "-" aritmética | "!" aritmética
                | aritmética operador_aritmético aritmética
~~~

| Tokens de Flex | Patrones o familias |
| --- | --- |
| Identificador | `[A-Za-z_][A-Za-z0-9_]*`, salvo palabras reservadas |
| Entero | `[0-9]+(LL\|ll)?`. Si empieza por cero, se valida en base ocho. |
| Real | `(([0-9]+\.[0-9]*\|\.[0-9]+)EXP?\|[0-9]+EXP)` con `EXP = [eE][+-]?[0-9]+`. |
| Cadena | Comillas dobles con escapes, en una sola línea |
| Operadores | `+`, `-`, `*`, `/`, `<`, `<=`, `>`, `>=`, `==`, `!=`, `&&`, `\|\|`, `!` |
| Esqueleto | Palabras reservadas, `<<`, `::`, `=`, `;`, paréntesis y llaves |
| Texto omitido | Espacios, finales de línea, directivas iniciadas por `#`, comentarios `//` y `/* … */` |

La precedencia de menor a mayor es `||`, `&&`, igualdad, comparación de orden, suma y resta, multiplicación y división, y finalmente negación lógica y menos unario. Los binarios asocian a la izquierda. Los unarios se agrupan desde la derecha. El código Python usa paréntesis para mantener los grupos, especialmente alrededor de `!` y las comparaciones encadenadas.

El `if` sin `else` tiene precedencia `IF_WITHOUT_ELSE`, menor que `ELSE`. Cuando Bison lee un `else` puede reducir el `if` interior o desplazar el `else`. La precedencia favorece desplazarlo y completar así el `if` interior. `build/native/parser.output` registra esa resolución. La compilación convierte los conflictos sin resolver en errores.

## Semántica y decisiones para la parte 3

- **Tipos e inicialización.** El valor semántico de Bison lleva el tipo y la expresión Python. `api.value.type variant` administra la vida de los valores C++. La tabla de símbolos mantiene el tipo, el nombre y el alcance. Las ramas que pueden ejecutarse se analizan por separado y se considera que un `while` puede ejecutarse cero veces. Se reconocen ciertas condiciones constantes. Una declaración sin inicializador se omite de Python hasta que se asigne la variable.
- **Asignación y promoción.** Se exige el mismo tipo, con promoción explícita de entero a `double`. Los booleanos se pueden usar en condiciones y como operandos numéricos según las promociones de C++. El factorial exige un argumento entero.
- **División.** La real emite `/`. La entera emite `//`. Si el cociente puede ser negativo, se ajusta el numerador con `a + (b - 1)` para `a < 0 < b` o con `a + (b + 1)` para `b < 0 < a`. Así redondear hacia abajo da el resultado que C++ trunca hacia cero. Los temporales preservan el cortocircuito y se recalculan cuando se vuelve a evaluar la condición de un bucle.
- **Factorial y bloques.** Se importa `factorial` de `math` cuando aparece la operación. Un argumento negativo se lleva a cero para reproducir el 1 que devuelve `factorial.h`. Los bloques sin sentencias Python se escriben con `pass`. Los nombres que chocan con Python se renombran.
- **Salida e inversión.** Los booleanos se imprimen con un `if` que produce `1` o `0`. Para `double`, `print(format(e, ".6g"))` reproduce las seis cifras significativas de `cout`. La parte 3 reconoce esa forma y emite `cout` ordinario. Para recuperar `print(e)` de un real Python se reconoce la impresión con `setprecision(17)` seguida del restablecimiento con `setprecision(6)` en la misma sentencia. La parte 2 acepta `long long`. `make test-roundtrip` en la raíz verifica ambas direcciones.

El alcance son programas del subconjunto con resultados dentro de sus tipos, sin división por cero ejecutada y con directivas que no cambian la lógica. Las cadenas representan texto UTF-8.

## Verificación

| Requisito | Comprobación |
| --- | --- |
| Flex, Bison y conflictos | `make` genera los analizadores y el archivo `parser.output`. |
| Equivalencia | `make test` compila y ejecuta los cuatro originales del PDF, los casos propios y sus traducciones. Compara stdout byte por byte. |
| Anidamiento y semántica | Se comprueban tres niveles de `if/else`, bucles anidados, el `else` colgante, factorial, cortocircuito, enteros de 64 bits y precisión real. |
| Errores | Se verifica categoría, número de línea, código de salida y ausencia de Python parcial. |
| Contrato de la parte 3 | Se comprueban cuatro espacios por nivel y las construcciones acordadas. |
| Windows y ventana | Se comparan los resultados de Windows y Linux. `tests/test_gui.py` verifica el botón, el atajo, la copia, el diagnóstico y la recuperación. |

Codex generó el código y ejecutó la verificación. El enunciado restringe el uso de agentes para resolver o ejecutar el proyecto y pide conservar el transcript completo de la interacción con LLMs.
