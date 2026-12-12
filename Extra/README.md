# Punto extra de división entera con negativos

La corrección está en los traductores de las partes 2 y 3. Esta carpeta reúne ejemplos y pruebas que verifican esa corrección.

| Entrada original | Salida que debe conservarse |
| --- | --- |
| `-7 / 2` en C++ | `-3` |
| `-7 // 2` en Python | `-4` |
| `7 / -2` en C++ | `-3` |
| `7 // -2` en Python | `-4` |
| `-8 / 2` en C++ o `-8 // 2` en Python | `-4` |

Cuando los signos son opuestos y hay resto, el truncamiento de C++ queda una unidad por encima del piso de Python. `cpp2py` ajusta el numerador antes de usar `//`. `py2cpp` calcula el cociente truncado y le resta una unidad si los signos son opuestos y hay resto. Si la división es exacta, ambos resultados coinciden.

## Qué se prueba

- [Ejemplo de C++](ejemplos/division_cpp.cpp) y [su salida esperada](ejemplos/division_cpp.esperado.txt).
- [Ejemplo de Python](ejemplos/division_python.py) y [su salida esperada](ejemplos/division_python.esperado.txt).
- Combinaciones de signos, cocientes exactos y con resto, numerador cero, límites de enteros firmados de 64 bits y casos generados con semilla fija.
- Expresiones anidadas, condiciones de bucles que vuelven a evaluar la división y cortocircuito que evita evaluar un divisor cero.

`probar_division.py` ejecuta tanto los programas originales como sus traducciones y verifica también C++ → Python → C++ y Python → C++ → Python. El resultado esperado de C++ se calcula con la división de las magnitudes y el signo del cociente, sin pasar por punto flotante. El de Python se calcula con `//`. Los casos aritméticos tienen divisor distinto de cero y cociente representable en 64 bits. Por eso quedan fuera la división por cero ejecutada y `-9223372036854775808 / -1`.

## Cómo repetir las pruebas

Desde la raíz del proyecto, en Linux o macOS:

~~~sh
make -C Extra test
~~~

El comando construye los dos traductores si hace falta. También se puede ejecutar la batería con los traductores ya compilados y compilar los programas bajo el sanitizador de comportamiento indefinido:

~~~sh
python3 Extra/probar_division.py --compiler 'g++ -fsanitize=undefined -fno-sanitize-recover=undefined'
~~~

En Windows, se puede usar la imagen de Docker del proyecto desde PowerShell:

~~~powershell
$projectPath = (Get-Location).Path
docker run --rm --mount "type=bind,source=$projectPath,target=/project" --workdir /project parte1-calculadoras-toolchain make -C Extra test
~~~
