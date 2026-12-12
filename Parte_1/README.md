# Parte 1 · Calculadoras binaria y romana

`calc_bin` y `calc_rom` leen una expresión por línea de la entrada estándar. Cada línea produce un resultado o un diagnóstico en la salida estándar. Ambos ejecutables se generan a partir del mismo analizador Flex y de la misma gramática Bison.

## Abrir la ventana

En Windows, abre `Calculadoras.pyw` con Python 3. La ventana incluye modos binario y romano, un teclado, ejemplos y un botón para copiar el resultado. Enter calcula y Escape limpia. En Linux o macOS, después de ejecutar `make`, usa `python3 Calculadoras.pyw`. Esta ventana requiere Tkinter, incluido en algunas instalaciones de Python.

La ventana llama al ejecutable correspondiente para cada expresión. Da hasta seis segundos a cada cálculo para mantener la interfaz disponible. Ese tiempo aplica solo a la ventana.

## Compilar y probar

Para Linux o macOS, se requieren GNU Make, Flex, Bison 3.2 o posterior y un compilador C++17. `make test` también requiere Python 3. En macOS, si el Bison del sistema es demasiado antiguo, indica la ruta de una instalación actual con `make BISON=/ruta/a/bison`.

```sh
make
make test
printf '11!\n1 / 0\n10 + 1\n' | ./calc_bin
printf 'II + III!\nVII!\n(I - I) + I\n' | ./calc_rom
```

Para reconstruir los ejecutables de Windows, abre PowerShell en `Parte_1` con Docker Desktop iniciado. La imagen contiene las herramientas de compilación. Los archivos `.exe` se guardan en `build/windows` y se ejecutan directamente en Windows.

```powershell
Get-Content -Raw Dockerfile | docker build --tag parte1-calculadoras-toolchain -
$parte1Path = (Get-Location).Path
docker run --rm --mount "type=bind,source=$parte1Path,target=/project" --workdir /project parte1-calculadoras-toolchain make -j4 test windows
python tests/test_calculators.py build/windows/calc_bin.exe build/windows/calc_rom.exe
pythonw .\Calculadoras.pyw
```

## Cómo funciona

| Archivo | Responsabilidad |
| --- | --- |
| `src/lexer.l` | Separa candidatos a numeral, operadores y finales de línea. Cuenta las líneas y acepta un último renglón sin salto final. |
| `src/parser.y` | Define expresiones y precedencia. Evalúa con las acciones semánticas y retoma la lectura en la regla `error NEWLINE`. |
| `src/calculator.cpp` | Convierte los numerales de entrada, escribe resultados y conserva el primer diagnóstico de cada línea. |
| `src/natural.cpp` | Opera con enteros no negativos mediante un vector de palabras de 32 bits. Su tamaño puede crecer con el resultado. |
| `tests/test_calculators.py` | Comprueba las dos interfaces de terminal con resultados esperados calculados de forma independiente en Python. |

Las producciones principales, omitiendo las acciones de C++, son las siguientes.

```text
entrada   → ε | entrada línea
línea     → expresión FIN_DE_LÍNEA | error FIN_DE_LÍNEA
expresión → NÚMERO | '(' expresión ')' | expresión '!'
          | expresión '+' expresión | expresión '-' expresión
          | expresión '*' expresión | expresión '/' expresión
```

El factorial se aplica primero, luego multiplicación y división, y al final suma y resta. Los operadores binarios asocian a la izquierda. `11!!` en binario se interpreta como `(11!)!`. La división descarta el resto. Una resta negativa y una división por cero se comprueban al evaluar la operación. Una línea vacía se diagnostica como error de sintaxis.

El scanner agrupa `[0-9A-Za-z_]+` antes de validar un numeral entero. Eso permite señalar `102`, `VX` o `I42` como numerales mal formados. La binaria valida `[01]+`. La romana convierte un candidato y solo lo acepta si al volver a imprimir el valor obtiene la misma escritura. La expresión regular equivalente, aplicada al numeral completo y excluyendo la cadena vacía, es esta.

```regex
M{0,3}(CM|CD|D?C{0,3})(XC|XL|L?X{0,3})(IX|IV|V?I{0,3})
```

Los grupos representan miles, centenas, decenas y unidades. El lenguaje es regular porque consta de 3999 cadenas y todo lenguaje finito es regular. Los valores intermedios pueden superar 3999 o ser cero. La restricción de `I` a `MMMCMXCIX` se comprueba al imprimir el resultado final.

`make` guarda el informe de Bison en `build/native/parser.output` y falla si detecta conflictos shift/reduce o reduce/reduce. La batería prueba ejemplos de la consigna, los 3999 numerales romanos canónicos, candidatos inválidos, aritmética de precisión amplia, expresiones generadas y recuperación después de errores. El estado de salida del ejecutable indica si pudo procesar la entrada completa. Los errores de una expresión se leen de su línea de salida.

## Registro del uso de IA

Codex generó los fuentes, la interfaz y la batería inicial, y ejecutó la verificación. La consigna restringe el uso de agentes para resolver o ejecutar el proyecto y pide conservar el transcript completo de las interacciones con LLMs.
