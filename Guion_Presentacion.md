## Diapositiva 1 · Presentación del proyecto · Juan Diego Cadena

Somos Juan Diego Cadena y Pablo Jarrin. Construimos dos calculadoras y dos traductores. Vamos a mostrar las decisiones que tomamos al implementarlos y luego vamos a ejecutarlos en vivo.

## Diapositiva 2 · Cómo comprobamos una regla · Juan Diego Cadena

Trabajamos con ejemplos pequeños que podíamos comprobar. Primero elegimos una entrada y decidimos qué debía producir. Flex la separa en tokens y Bison aplica la gramática. Con once escrito en base dos, por ejemplo, Flex reconoce el numeral y Bison aplica el factorial. Después corremos el programa para comparar lo que devuelve con lo que esperábamos.

## Diapositiva 3 · Implementación de las calculadoras · Juan Diego Cadena

Para la primera parte compartimos la gramática entre las dos calculadoras. El lexer cambia según el modo. En binario reconoce ceros y unos. En romano exige la escritura canónica y convierte el valor a la misma representación en bits. Aquí se ve dónde fijamos la precedencia. El factorial se evalúa primero. También agregamos una regla de error al final de la línea para que una expresión inválida no interrumpa las demás.

## Diapositiva 4 · Ejecución de las calculadoras · Juan Diego Cadena

Probamos el factorial de tres en los dos modos. En binario entra uno uno, y sale uno uno cero. En romano entra tres íes y sale VI. Luego pusimos a propósito una división por cero entre dos líneas válidas. La terminal muestra el error de la segunda línea y el resultado de la tercera. Así comprobamos que el programa sí se recupera.

## Diapositiva 5 · Implementación de C++ a Python · Juan Diego Cadena

En la segunda parte probamos dos if anidados con un solo else. Justo al encontrar el else, Bison tiene que decidir si cierra el if interior o lo completa con esa alternativa. Le dimos menor precedencia a la regla del if sin else. Así el analizador consume el else y lo une al if interior. Después generamos Python usando sangría para conservar ese bloque y cambiamos cout por print para emitir la salida.

## Diapositiva 6 · Resultados de C++ a Python · Juan Diego Cadena

Aquí ejecutamos el C++ original, el Python generado y el C++ que obtuvimos al traducir de vuelta. Como equis vale uno y ye vale menos uno, se cumple la condición de afuera y falla la de adentro. En la captura se ve la sangría del else en Python. Las tres ejecuciones imprimieron caso dos. Pablo les cuenta cómo hicimos la traducción en sentido contrario.

## Diapositiva 7 · Implementación de Python a C++ · Pablo Jarrin

En la tercera parte tuvimos que reconstruir los bloques porque Python usa sangría. Guardamos las columnas abiertas en una pila. En este ejemplo empezamos en cero. Al avanzar a la columna cuatro, guardamos el nivel y emitimos INDENT. Cuando volvemos a cero, sacamos el nivel y emitimos DEDENT. Con esos tokens podemos poner las llaves en C++. Para declarar cada variable, tomamos el tipo de su primera asignación registrada.

## Diapositiva 8 · Resultados de Python a C++ · Pablo Jarrin

Para verificar eso tomamos un bucle que suma factoriales. Las variables empiezan con enteros, así que el C++ generado las declara como long long. Compilamos la traducción y ejecutamos tanto el original como el programa compilado. Los dos imprimen ciento cincuenta y tres, que es la suma de los factoriales, y treinta, que es el cociente de seis factorial entre cuatro factorial.

## Diapositiva 9 · División entera con negativos · Pablo Jarrin

La división entera nos dejó un caso extra. Menos siete entre dos da menos tres en C++, pero con la doble barra Python da menos cuatro. Cuando hay resto y signos opuestos, la traducción ajusta el resultado en una unidad. En la captura se ve que cada programa traducido mantiene la salida de su original.

## Diapositiva 10 · Demo en vivo

### Juan Diego Cadena

Pasemos a la terminal. Aquí mando tres expresiones a la calculadora binaria. La primera calcula un factorial. La segunda divide por cero. La tercera resta uno de dos. Fíjense en que el error queda en la segunda línea y aparece un resultado debajo. Ahora ejecuto el traductor de C++ a Python. El programa que se acaba de crear tiene el else dentro del bloque del primer if. Al ejecutarlo vemos que imprime caso dos.

### Pablo Jarrin

Ahora vamos en el otro sentido. Esta entrada en Python tiene un bucle y dos llamadas a print. Ejecuto py2cpp para generar el archivo de C++. En la pantalla aparecen las declaraciones y el while que produjo el traductor. Voy a compilar ese archivo y ejecutar el binario. Ahí están ciento cincuenta y tres y treinta, los mismos dos valores de la ejecución original. Acabamos de pasar de un programa en Python a un ejecutable de C++ con nuestro traductor.

## Diapositiva 11 · Pruebas automáticas · Pablo Jarrin

Lo que vimos en la demo son casos que podemos seguir a mano. Para los demás usamos una batería automática. En las calculadoras comparamos archivos de resultados completos. Para los programas válidos ejecutamos el original y el código traducido y comparamos sus salidas. También mandamos entradas incorrectas y comprobamos el diagnóstico y la línea del error. Esta captura es la salida de make test al terminar. Pasaron las cincuenta y dos comprobaciones de la batería.

## Diapositiva 12 · Cierre · Pablo Jarrin

Terminamos con cuatro ejecutables que podemos compilar y probar. Vimos que una gramática compartida resuelve los dos formatos numéricos y que cada traductor conserva las salidas en los ejemplos probados. También dejamos documentado un límite: algunas mezclas de tabs y espacios que Python rechaza pasan nuestro análisis. Gracias.
