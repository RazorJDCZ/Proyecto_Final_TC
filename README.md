# Proyecto final de Teoría de la Computación

**Participantes**

- Juan Diego Cadena
- Pablo Jarrin

El proyecto implementa dos calculadoras y dos traductores con Flex y Bison. Los cuatro programas se ejecutan en terminal, leen de la entrada estándar y escriben el resultado o diagnóstico en la salida estándar.

## Resumen del proyecto

| Parte | Programas | Qué hacen |
| --- | --- | --- |
| 1. Calculadoras | `calc_bin`, `calc_rom` | Evalúan expresiones en binario y en números romanos. Comparten la gramática de suma, resta, multiplicación, división entera, paréntesis y factorial. Cuando una línea tiene un error, indican su número y siguen con la próxima. |
| 2. C++ a Python | `cpp2py` | Traduce un subconjunto de C++ a Python que incluye variables, condicionales, bucles y factorial. Genera la sangría de los bloques y asocia el `else` con el `if` pendiente más cercano. |
| 3. Python a C++ | `py2cpp` | Traduce un subconjunto de Python a C++17. Usa una pila de niveles de sangría para reconocer bloques e infiere el tipo de cada variable a partir de su primera asignación. |

Los dos traductores ajustan la división entera con operandos negativos para conservar el resultado del lenguaje de origen. `factorial.h` es el archivo del enunciado y `comun/traductor.hpp` contiene lógica compartida por los traductores.

## 1. Abrir la terminal antes de la presentación

**En Windows con Docker Desktop.** Abre PowerShell en la carpeta del proyecto. Si Docker Desktop está cerrado, inícialo primero con este comando.

```powershell
docker desktop start
```

Abre Bash con la imagen `tc-informe-render` que ya está instalada en la computadora de la demo. El montaje permite usar los archivos del proyecto dentro del contenedor.

```powershell
$proyecto = (Get-Location).Path
docker run --rm -it --mount "type=bind,source=$proyecto,target=/proyecto" --workdir /proyecto tc-informe-render bash
```

**En Linux, macOS o WSL.** Abre una terminal en la carpeta que contiene el `Makefile`. Necesitas `make`, Flex, Bison 3.x, un compilador compatible con C++17 y `python3`. Si usas Ubuntu o Debian y necesitas instalar las herramientas, hazlo antes de la presentación.

```sh
sudo apt update
sudo apt install flex bison g++ make python3
```

Ejecuta los pasos siguientes en la **misma sesión de Bash** o en la terminal de Linux, macOS o WSL, desde la raíz del proyecto.

## 2. Compilar y ensayar antes de la presentación

```sh
make
make test
```

La batería completa debe terminar con `52 de 52 pruebas pasaron.` Prepara el directorio de la demo, define los dos archivos de ejemplo y compila el C++ original.

```sh
demo_dir=build/demo
cpp_fuente=pruebas/cpp/04_ejemplo4_else_colgante.cpp
python_fuente=pruebas/python/02_ejemplo2_while_factorial.py
mkdir -p "$demo_dir"
g++ -std=c++17 -I. "$cpp_fuente" -o "$demo_dir/cpp_original"
```

Ensaya los tres pasos de la sección siguiente antes de exponer. Deja la terminal abierta con los binarios compilados y las variables de la demo definidas.

## 3. Demo en vivo

### 3.1 Calculadora binaria y árbol de derivación

```sh
printf '%s\n' '11!' '1/0' '10-1' | ./calc_bin
```

```text
110
error en línea 2: división por cero
1
```

El resultado de la tercera línea muestra que la calculadora continuó después del error. Para mostrar la precedencia en un árbol, usa la calculadora romana.

```sh
printf '%s\n' 'I+II*III' | ARBOL=1 ./calc_rom
```

La terminal muestra `VII`. Abre `arbol_rom.txt` en el editor para ver el árbol. La suma está en la raíz y la multiplicación forma parte de su rama derecha. El ejemplo en binario da `111` y guarda el árbol en `arbol_bin.txt`.

```sh
printf '%s\n' '1+10*11' | ARBOL=1 ./calc_bin
```

### 3.2 Traducir C++ a Python y comparar las salidas

Muestra los dos `if` del programa fuente. Traduce a Python con la traza habilitada y muestra el código generado.

```sh
cat "$cpp_fuente"
TRAZA=1 ./cpp2py < "$cpp_fuente" > "$demo_dir/cpp_generado.py" 2> "$demo_dir/cpp2py.traza" &&
    cat "$demo_dir/cpp_generado.py"
```

Este extracto de la traza muestra ejemplos de los tokens y las reducciones de Bison.

```sh
awk '/Next token is token|Reducing stack by rule/ { print; if (++n == 12) exit }' "$demo_dir/cpp2py.traza"
```

Ejecuta el C++ original y el Python generado. Ambos imprimen `caso 2`. `diff` confirma la igualdad al terminar con código `0` y salida vacía.

```sh
"$demo_dir/cpp_original" > "$demo_dir/cpp_original.txt" &&
    python3 "$demo_dir/cpp_generado.py" > "$demo_dir/cpp_traducido.txt" &&
    cat "$demo_dir/cpp_original.txt" "$demo_dir/cpp_traducido.txt" &&
    diff -u "$demo_dir/cpp_original.txt" "$demo_dir/cpp_traducido.txt"
```

### 3.3 Traducir Python a C++ y comparar las salidas

Muestra el bucle con factoriales. Genera el C++ y enseña las declaraciones al inicio de `main` y el `while`.

```sh
cat "$python_fuente"
./py2cpp < "$python_fuente" > "$demo_dir/python_generado.cpp" &&
    head -n 16 "$demo_dir/python_generado.cpp"
```

Compila el C++ generado y compara su ejecución con la del Python original. Cada programa imprime `153` y `30`, en ese orden.

```sh
g++ -std=c++17 -I. "$demo_dir/python_generado.cpp" -o "$demo_dir/python_traducido" &&
    python3 "$python_fuente" > "$demo_dir/python_original.txt" &&
    "$demo_dir/python_traducido" > "$demo_dir/python_traducido.txt" &&
    cat "$demo_dir/python_original.txt" "$demo_dir/python_traducido.txt" &&
    diff -u "$demo_dir/python_original.txt" "$demo_dir/python_traducido.txt"
```

## Comandos de consulta

`ARBOL=1` guarda los árboles de las expresiones evaluadas en `arbol_bin.txt` o `arbol_rom.txt`, según el ejecutable. Cada ejecución con `ARBOL` crea o reemplaza su archivo en el directorio actual. El árbol se escribe únicamente en el archivo. La terminal sigue mostrando el resultado habitual.

`TRAZA=1` muestra los tokens y las reducciones de Bison en `stderr` para los cuatro programas. La salida estándar sigue disponible para redirigir el resultado o la traducción.

```sh
printf '%s\n' 'I+II*III' | TRAZA=1 ARBOL=1 ./calc_rom
./calc_bin < pruebas/calculadoras/bin.txt
./calc_rom < pruebas/calculadoras/rom.txt
./cpp2py < programa.cpp > programa.py
./py2cpp < programa.py > programa.cpp
```

Los dos últimos comandos usan nombres de ejemplo para archivos de entrada propios. Las pruebas válidas y las de errores están en `pruebas/cpp/` y `pruebas/python/`. `make test` deja las traducciones y salidas de comparación en `pruebas/salidas/`. El informe de la rama está en [informe/informe.pdf](informe/informe.pdf).
