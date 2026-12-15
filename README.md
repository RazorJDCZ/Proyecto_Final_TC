# Proyecto final: calculadoras y traductor C++ ⇄ Python con Flex y Bison

| Programa | Qué hace | Fuentes |
| --- | --- | --- |
| `calc_bin` | calculadora binaria con `+ - * / !` y paréntesis | `Parte_1/calc.l`, `Parte_1/calc.y`, `Parte_1/numeros.hpp` |
| `calc_rom` | la misma calculadora con numerales romanos | los mismos archivos |
| `cpp2py` | traduce el subconjunto de C++ a Python | `Parte_2/cpp2py.l`, `Parte_2/cpp2py.y` |
| `py2cpp` | traduce el subconjunto de Python a C++ | `Parte_3/py2cpp.l`, `Parte_3/py2cpp.y` |

`comun/traductor.hpp` tiene lo que comparten los dos traductores (el valor semántico
`Expr`, la sangría y los mensajes de error). `factorial.h` es el archivo del enunciado.

## Compilar y probar (Linux o macOS)

Hace falta `flex`, `bison` (3.x), `g++` y `python3`.

```sh
make          # construye los cuatro programas
make test     # corre la batería de pruebas (pruebas/correr_pruebas.py)
make clean
```

En Windows se puede usar WSL (`sudo apt install flex bison g++ make python3`).

## Uso

```sh
./calc_bin < pruebas/calculadoras/bin.txt
./calc_rom < pruebas/calculadoras/rom.txt
./cpp2py < programa.cpp > programa.py
./py2cpp < programa.py > programa.cpp
```

Para la presentación, `TRAZA=1 ./cpp2py < programa.cpp` muestra en la salida de
error cada token que entrega el lexer y cada regla que reduce el parser.

## Pruebas

- `pruebas/calculadoras/`: entradas (`.txt`) y salidas esperadas (`.esperado`).
- `pruebas/cpp/` y `pruebas/python/`: programas válidos. `make test` ejecuta el
  original y su traducción y compara las salidas. Los programas de C++ también
  se prueban en ida y vuelta (C++ → Python → C++).
- `pruebas/*/errores/`: programas con errores léxicos, sintácticos y semánticos.
  La primera línea indica el error esperado (`// ERROR: semántico 7`).
- `pruebas/salidas/`: lo genera `make test` (traducciones y salidas, útil para revisar).

## Informe

`informe/informe.md` es la fuente; `informe/informe.pdf` se genera con
`python informe/generar_pdf.py` (necesita el paquete `markdown` y Chrome o Edge).
