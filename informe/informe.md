<div class="portada" markdown="1">

**UNIVERSIDAD SAN FRANCISCO DE QUITO**<br>
Colegio de Ciencias e Ingenierías · Teoría de la Computación<br>
Semestre 202610 – Primer semestre 2026/2027

# Proyecto final

## Análisis lexicográfico y sintáctico con Lex y Yacc: calculadoras y traductor entre C++ y Python

**Integrantes:** [Integrante 1] · [Integrante 2]<br>
**Profesor:** Daniel Riofrío<br>
**Fecha:** diciembre de 2026

</div>

## Índice

1. Introducción a Lex y Yacc
2. Parte 1 – Calculadoras binaria y romana
3. El subconjunto de C++ y Python: decisiones comunes
4. Parte 2 – Traductor de C++ a Python (`cpp2py`)
5. Parte 3 – Traductor de Python a C++ (`py2cpp`)
6. Respuestas a las preguntas del enunciado
7. Batería de pruebas
8. Limitaciones conocidas
9. Declaración de contribuciones
10. Uso de inteligencia artificial
11. Bibliografía

---

## 1. Introducción a Lex y Yacc

Un compilador o traductor procesa el texto de entrada en dos etapas que corresponden
a dos niveles de la jerarquía de Chomsky:

- **Análisis léxico (Lex/Flex).** Divide el texto en *tokens* (palabras reservadas,
  identificadores, números, operadores). Cada clase de token se describe con una
  **expresión regular**; Flex une todas las expresiones en un único autómata finito
  determinista y genera la función `yylex()`, que en cada llamada devuelve el
  siguiente token. Si varias expresiones reconocen un prefijo de la entrada, Flex
  elige la coincidencia **más larga** y, a igual longitud, la regla que aparece
  primero.
- **Análisis sintáctico (Yacc/Bison).** Comprueba que la secuencia de tokens cumple
  una **gramática libre de contexto** y construye la estructura del programa. Bison
  genera un parser LALR(1), es decir, un **autómata de pila** determinista: la pila
  guarda los estados y símbolos ya reconocidos; en cada paso, según el estado y el
  siguiente token (*lookahead*), decide **desplazar** (*shift*: apilar el token) o
  **reducir** (*reduce*: reemplazar el lado derecho de una regla por su lado
  izquierdo).

Cada regla de la gramática puede llevar una **acción semántica** en C/C++. Las acciones
se ejecutan al reducir y calculan el **valor semántico** de la regla (`$$`) a partir del
de sus símbolos (`$1`, `$2`, …). El tipo de esos valores se declara con `%union`. En este
proyecto las acciones calculan el resultado de la expresión (calculadoras) o el código
traducido (traductores). La precedencia y asociatividad de los operadores se declaran
con `%left`, `%right` y `%nonassoc`, que Bison usa para resolver los conflictos que una
gramática de expresiones ambigua produciría.

**Organización del código.** Cada parte tiene su archivo `.l` (Flex) y su archivo `.y`
(Bison). Un único `Makefile` construye los cuatro programas con `make` y corre la
batería de pruebas con `make test`.

```
Parte_1/  calc.l  calc.y  numeros.hpp      → calc_bin, calc_rom
Parte_2/  cpp2py.l  cpp2py.y               → cpp2py
Parte_3/  py2cpp.l  py2cpp.y               → py2cpp
comun/    traductor.hpp                    (piezas compartidas por los traductores)
pruebas/  calculadoras/  cpp/  python/  correr_pruebas.py
factorial.h  Makefile
```

---

## 2. Parte 1 – Calculadoras binaria y romana

Las dos calculadoras se generan con **el mismo lexer y la misma gramática**. El
`Makefile` compila los fuentes dos veces, con `-DMODO_ROMANO=0` y `-DMODO_ROMANO=1`.
Según ese valor, `main()` activa una de las dos *condiciones de arranque* del lexer
(`BINARIO` o `ROMANO`), que deciden qué cuenta como número, y la calculadora imprime el
resultado en base 2 o en romano.

### 2.1 Tokens

| Token | Expresión regular | Observación |
| --- | --- | --- |
| `NUMERO` (binaria) | `[01]+` | solo en la condición `BINARIO` |
| `NUMERO` (romana) | <code>M{0,3}(CM&#124;CD&#124;D?C{0,3})(XC&#124;XL&#124;L?X{0,3})(IX&#124;IV&#124;V?I{0,3})</code> | solo en la condición `ROMANO` |
| `INVALIDO` | `[A-Za-z0-9_]+` | cualquier otra palabra: número mal formado |
| `'+' '-' '*' '/' '!' '(' ')'` | `[-+*/!()]` | el carácter mismo es el token |
| `FIN_LINEA` | `\n` | también al final del archivo si falta el último `\n` |
| (ignorado) | `[ \t\r]+` | espacios |
| `INVALIDO` | `.` | carácter no reconocido |

Por la regla de la coincidencia más larga, `IIII` no se parte en `III` + `I`: la regla
`[A-Za-z0-9_]+` reconoce las cuatro letras, más que la regla de los romanos (tres), y el
lexer lo marca como numeral mal formado. Lo mismo pasa con `VX`, `IC` o `102`. Con `IV`
ambas reglas reconocen dos letras y gana la de los romanos, que aparece primero.

### 2.2 Gramática (BNF)

```
<entrada> ::= ε | <entrada> <linea>
<linea>   ::= <expr> FIN_LINEA | FIN_LINEA | error FIN_LINEA
<expr>    ::= NUMERO | "(" <expr> ")" | <expr> "!"
            | <expr> "*" <expr> | <expr> "/" <expr>
            | <expr> "+" <expr> | <expr> "-" <expr>
```

### 2.3 Precedencia y asociatividad

```
%left '+' '-'      /* menor precedencia */
%left '*' '/'
%left '!'          /* mayor precedencia: factorial posfijo */
```

Así `II + III!` es `II + (III!)` y `10 - 1 - 1` es `(10 - 1) - 1`.

### 2.4 Decisiones semánticas

- **Números de tamaño arbitrario.** El enunciado permite resultados intermedios de
  cualquier tamaño (por ejemplo, `XXI! / XX!` pasa por 21!, que no cabe en 64 bits). Por
  eso cada número se guarda como una cadena de bits (`"101"`), y `numeros.hpp`
  implementa la suma, la resta, la multiplicación (desplazar y sumar) y la división
  larga con los algoritmos de primaria en base 2. La calculadora binaria imprime la
  cadena tal cual.
- **Romanos.** El lexer ya validó el numeral con la expresión regular, así que basta
  la regla usual (un símbolo menor que el siguiente se resta) para obtener su valor. Al
  imprimir, el resultado debe estar entre 1 y 3999; si no, se informa
  `resultado fuera de 1..3999`.
- **Errores y recuperación.** Una resta negativa o una división por cero se detectan
  en la acción de la regla. La acción anota el mensaje y ejecuta `YYERROR`, que inicia
  la recuperación de errores de Bison igual que un error de sintaxis. La regla
  `<linea> ::= error FIN_LINEA` descarta el resto de la línea, imprime
  `error en línea N: <mensaje>` y, con `yyerrok`, la calculadora sigue con la línea
  siguiente. Solo se informa el primer error de cada línea.
- **Conflictos.** `bison -v` no reporta conflictos (`build/calc.output`): la ambigüedad
  de la gramática de expresiones queda resuelta con las declaraciones de precedencia.

### 2.5 Ejemplos de ejecución

Entrada `pruebas/calculadoras/bin.txt` y salida de `./calc_bin`:

<div class="lado" markdown="1">

```
@@incluir pruebas/calculadoras/bin.txt@@
```

```
@@incluir pruebas/salidas/bin.salida@@
```

</div>

Entrada `pruebas/calculadoras/rom.txt` y salida de `./calc_rom`:

<div class="lado" markdown="1">

```
@@incluir pruebas/calculadoras/rom.txt@@
```

```
@@incluir pruebas/salidas/rom.salida@@
```

</div>

(La línea vacía de la entrada binaria no produce salida.)

---

## 3. El subconjunto de C++ y Python: decisiones comunes

Los dos traductores siguen el mismo esquema, implementado en `comun/traductor.hpp`.

**Traducción dirigida por la sintaxis.** Las acciones de Bison arman el programa
traducido de abajo hacia arriba, como texto. El valor semántico de una expresión es

```cpp
struct Expr {
    std::string codigo;   // código ya traducido al lenguaje destino
    Tipo tipo;            // ENTERO, REAL, BOOLEANO o CADENA
    int prec;             // precedencia del operador principal en el lenguaje destino
    bool no_negativo;     // se sabe que su valor es >= 0
};
```

y el de una sentencia es su código (una o más líneas). La `%union` contiene punteros a
estas estructuras. Por ejemplo, la regla `expr: expr '*' expr` toma `$1->codigo` y
`$3->codigo`, decide el tipo del resultado y produce un `Expr` nuevo con
`"a * b"`. No se construye un árbol sintáctico: el código traducido ya es el resultado.

**Tabla de símbolos.** Cada traductor guarda el tipo de cada variable en un
`std::map<std::string, …>`. Con ese tipo se deciden la traducción de la división, la
impresión de valores `bool` y las conversiones implícitas. También sirve para detectar
los errores semánticos.

**Paréntesis según la precedencia.** Cada `Expr` lleva la precedencia de su operador
principal en el lenguaje destino. Al usar una subexpresión como operando, la función
`parentesis(e, minima)` la encierra entre paréntesis si su precedencia es menor que la
que exige el operador. Como los operadores binarios asocian a la izquierda, el operando
derecho exige precedencia estrictamente mayor, por eso `a - (b - c)` conserva sus
paréntesis y `(a - b) - c` se escribe `a - b - c`. Este mecanismo resuelve la diferencia
de precedencia entre `!` (C++) y `not` (Python) sin casos especiales.

**Errores.** Un error léxico, sintáctico o semántico detiene la traducción. En lugar del
programa se imprime una línea `error <clase> en línea N: <mensaje>` y el traductor
termina con código 1. Como la traducción se arma completa antes de imprimirse, nunca se
imprime una traducción a medias.

**Tipos.** `int` (C++) ↔ `int` (Python), traducido como `long long` en C++; `double` ↔
`float`; `bool` ↔ `bool`. En la aritmética, `bool` se comporta como entero en ambos
lenguajes (`true + 1` y `True + 1` valen 2). Las cadenas solo pueden aparecer en la
salida.

---

## 4. Parte 2 – Traductor de C++ a Python (`cpp2py`)

### 4.1 Tokens

| Token | Expresión regular / lexema |
| --- | --- |
| (ignorado) | `^[ \t]*"#".*` (preprocesador), `"using"[ \t]+"namespace"[ \t]+"std"[ \t]*";"` |
| (ignorado) | comentarios `"//".*` y `"/*" … "*/"` (condición `COMENTARIO`), espacios `[ \t\r]+`, `\n` |
| `INT LONG DOUBLE BOOL MAIN RETURN IF ELSE WHILE COUT ENDL TRUE FALSE FACTORIAL` | la palabra reservada |
| `SALIDA LE GE EQ NE AND OR` | <code>&lt;&lt;  &lt;=  &gt;=  ==  !=  &amp;&amp;  &#124;&#124;</code> |
| `'+' '-' '*' '/' '<' '>' '!' '=' '(' ')' '{' '}' ';'` | `[-+*/<>!=(){};]` |
| `LIT_REAL` | <code>{D}"."{D}?{E}? &#124; "."{D}{E}? &#124; {D}{E}</code> con `D=[0-9]+`, `E=[eE][+-]?{D}` |
| `LIT_ENTERO` | `[0-9]+` |
| `ID` | `[A-Za-z_][A-Za-z0-9_]*` |
| `LIT_CADENA` | <code>\"([^"\\\n]&#124;\\.)*\"</code> |
| errores léxicos | cadena sin cerrar, comentario sin cerrar, literal octal `0[0-9]+`, cualquier otro carácter `.` |

### 4.2 Gramática (BNF)

```
<programa> ::= "int" "main" "(" ")" "{" <sents> "return" LIT_ENTERO ";" "}"
<sents>    ::= ε | <sents> <sent>
<sent>     ::= <tipo> ID ";"
             | <tipo> ID "=" <expr> ";"
             | ID "=" <expr> ";"
             | "cout" "<<" <expr> "<<" "endl" ";"
             | "if" "(" <expr> ")" <sent>                    %prec SIN_ELSE
             | "if" "(" <expr> ")" <sent> "else" <sent>
             | "while" "(" <expr> ")" <sent>
             | <bloque>
             | ";"
<bloque>   ::= "{" <sents> "}"
<tipo>     ::= "int" | "long" "long" | "double" | "bool"
<expr>     ::= LIT_ENTERO | LIT_REAL | "true" | "false" | LIT_CADENA | ID
             | "(" <expr> ")" | "factorial" "(" <expr> ")"
             | "-" <expr> %prec UMENOS | "!" <expr>
             | <expr> <op> <expr>
<op>       ::= "*" | "/" | "+" | "-" | "<" | ">" | "<=" | ">=" | "==" | "!=" | "&&" | "||"
```

Las líneas del preprocesador y `using namespace std;` las descarta el lexer. El esqueleto
`int main() { … return 0; }` es parte fija de la gramática; si el valor de `return` no es
0, se informa un error.

### 4.3 Precedencia y asociatividad

```
%nonassoc SIN_ELSE        /* if sin else: la menor precedencia */
%nonassoc ELSE
%left OR                  /* || */
%left AND                 /* && */
%left EQ NE               /* == != */
%left '<' '>' LE GE
%left '+' '-'
%left '*' '/'
%right '!' UMENOS         /* ! y menos unario: la mayor precedencia */
```

### 4.4 Decisiones semánticas

**Tabla de símbolos y ámbitos.** Cada variable guarda su tipo, si es *visible* y si ya
fue *asignada*. Al abrir un bloque `{` se apila un ámbito; al cerrarlo, sus variables
dejan de ser visibles. Con eso se detectan los errores que pide el enunciado:

| Error semántico | Cómo se detecta |
| --- | --- |
| variable sin declarar | no está en la tabla o su bloque ya se cerró |
| variable sin asignar | se declaró con `int x;` y se lee antes de cualquier asignación |
| redeclaración | el nombre ya está en la tabla (en el subconjunto cada nombre se declara una sola vez, ni siquiera en un bloque interno) |
| factorial de un `double` | el argumento de `factorial` es de tipo real |
| cadena fuera de `cout` | una cadena aparece en una asignación u operación |

Como en el subconjunto los nombres son únicos, todas las variables se pueden traducir a
variables de Python del mismo nombre (Python no tiene ámbitos de bloque). Si un nombre
válido en C++ es palabra reservada de Python (`lambda`, `pass`, `None`, `print`, …), se
traduce con un `_` al final.

**Declaraciones.** `int x = e;` se traduce como `x = e`. Una declaración sin valor
(`int x;`) se traduce como `x = 0` (o `0.0`, `False`) para que la variable exista en
Python.

**Conversiones implícitas.** C++ convierte al asignar: `int t = 7.9;` guarda 7. Python no
lo hace, así que el traductor inserta la conversión explícita cuando el tipo de la
expresión difiere del de la variable: `t = int(7.9)`, `d = float(3)`, `v = bool(n)`.
`int()` de Python también trunca hacia cero, igual que C++.

**División.** El tipo de cada subexpresión viaja en `$$`. Si algún operando es `double`,
`/` es división real en ambos lenguajes y se deja igual. Si los dos son enteros, C++
trunca hacia cero (`-7 / 2 == -3`) y `//` de Python redondea hacia abajo
(`-7 // 2 == -4`):

- Si se sabe que los dos operandos son no negativos (literales, `factorial(…)`, sumas,
  productos y cocientes de no negativos), se traduce directamente con `//`.
- En el caso general (**punto extra**), el piso queda una unidad por debajo del
  truncamiento exactamente cuando la división no es exacta y los signos son distintos:

  ```
  a / b   ⟶   a // b + int(a // b * b != a and (a < 0) != (b < 0))
  ```

  Como las expresiones del subconjunto no tienen efectos secundarios, repetir `a` y `b`
  no cambia el resultado. La traducción es exacta, sin pasar por punto flotante.

**Impresión.** `cout << e << endl;` se traduce como `print(e)`, salvo que `e` sea `bool`:
`cout << true` imprime `1` y `print(True)` imprime `True`, así que se traduce
`print(int(e))`. Para los `double`, C++ imprime 6 cifras significativas y Python la
representación más corta exacta. El enunciado acepta esa diferencia (`3` frente a `3.0`).

**Operadores lógicos.** En C++, `a && b` vale `true` o `false`. En Python, `a and b`
devuelve uno de los operandos (`5 and 3` vale 3). Si un operando no es `bool`, se
envuelve en `bool(…)`. `!` se traduce como `not`, y las comparaciones de C++
`a < b < c` (que significan `(a < b) < c`) se escriben con paréntesis, porque en Python
serían una comparación encadenada.

**Precedencia de `!` y `not`.** `!a == b` es `(!a) == b` en C++. Al traducir, `not a`
tiene precedencia 3 y el operando de `==` exige al menos 5, así que se genera
`(not a) == b`. En cambio `!(a == b)` se traduce `not a == b`, que en Python ya
significa `not (a == b)`.

**Else colgante.** El conflicto se explica en la sección 6.2. La regla del `if` sin
`else` lleva `%prec SIN_ELSE`, menor que `ELSE`, y Bison desplaza el `else`, que queda
con el `if` más cercano. Al traducir, `else if` se convierte en `elif` (la sentencia
lleva un indicador `es_if`). Un cuerpo vacío se traduce como `pass` y la sangría es de 4
espacios por nivel.

**Conflictos.** `bison -v` no reporta conflictos para `cpp2py.y`.

### 4.5 Ejemplo: ejemplo 1 del enunciado

<div class="lado" markdown="1">

```cpp
@@incluir pruebas/cpp/01_ejemplo1_if_else_division.cpp@@
```

```python
@@incluir pruebas/salidas/01_ejemplo1_if_else_division.py@@
```

</div>

Salida de ambos programas: `resto 2`, `3`, `8.5`.

---

## 5. Parte 3 – Traductor de Python a C++ (`py2cpp`)

### 5.1 Tokens

| Token | Expresión regular / lexema |
| --- | --- |
| (ignorado, no cuenta para la sangría) | `^[ \t]*("#".*)?\r?\n` — línea en blanco o solo de comentario |
| `SANGRIA` (interno) | `^[ \t]+` — espacios al inicio de una línea con código |
| `IMPORTAR` | `"from"[ \t]+"math"[ \t]+"import"[ \t]+"factorial"` |
| `IF ELIF ELSE WHILE PRINT PASS TRUE FALSE AND OR NOT FACTORIAL INT FLOAT BOOL` | la palabra reservada (`int`, `float`, `bool` son las conversiones) |
| `DIVENT LE GE EQ NE` | `//  <=  >=  ==  !=` |
| `'+' '-' '*' '/' '<' '>' '=' '(' ')' ':'` | `[-+*/<>=():]` |
| `LIT_REAL`, `LIT_ENTERO`, `ID` | igual que en C++ |
| `LIT_CADENA` | <code>\"([^"\\\n]&#124;\\.)*\"</code> o <code>'([^'\\\n]&#124;\\.)*'</code> (se pasa a comillas dobles) |
| `NEWLINE` | `\n` al final de una línea con código |
| `INDENT`, `DEDENT` | los genera la pila de sangrías (abajo) |
| (ignorado) | `"#".*` al final de una línea, `[ \t\r]+` |

**La pila de sangrías.** Flex reconoce los tokens normales. La función `yylex()` que
llama el parser envuelve al scanner de Flex. Al comienzo de cada línea con código mide
su sangría (un tab avanza hasta el siguiente múltiplo de 8) y la compara con el tope de
una pila de niveles, que empieza en `[0]`:

- **más sangrada que el tope:** apila el nuevo nivel y emite `INDENT`;
- **menos sangrada:** desapila y emite un `DEDENT` por cada nivel cerrado; si al final
  no coincide con ningún nivel abierto, es un error léxico;
- **igual:** no emite nada.

Al final del archivo se emite un `NEWLINE` si faltaba y un `DEDENT` por cada nivel que
quede abierto. Como un paso puede producir varios tokens, se guardan en una cola y se
entregan de uno en uno.

### 5.2 Gramática (BNF)

```
<programa> ::= <cabecera> <sents>
<cabecera> ::= ε | IMPORTAR NEWLINE
<sents>    ::= ε | <sents> <sent>
<sent>     ::= <simple> NEWLINE
             | "if" <expr> ":" <suite> <elifs> <sino>
             | "while" <expr> ":" <suite>
<simple>   ::= ID "=" <expr> | "print" "(" <expr> ")" | "pass"
<suite>    ::= <simple> NEWLINE | NEWLINE INDENT <sents> DEDENT
<elifs>    ::= ε | <elifs> "elif" <expr> ":" <suite>
<sino>     ::= ε | "else" ":" <suite>
<expr>     ::= LIT_ENTERO | LIT_REAL | "True" | "False" | LIT_CADENA | ID
             | "(" <expr> ")" | "factorial" "(" <expr> ")"
             | "int" "(" <expr> ")" | "float" "(" <expr> ")" | "bool" "(" <expr> ")"
             | "-" <expr> %prec UMENOS | "not" <expr>
             | <expr> <op> <expr>
<op>       ::= "*" | "/" | "//" | "+" | "-" | "<" | ">" | "<=" | ">=" | "==" | "!=" | "and" | "or"
```

`INDENT` y `DEDENT` cumplen el papel de `{` y `}`. Aquí no hay else colgante: el `else`
siempre va después del `DEDENT` del bloque al que pertenece.

### 5.3 Precedencia y asociatividad

```
%left OR
%left AND
%right NOT
%nonassoc '<' '>' LE GE EQ NE     /* sin comparaciones encadenadas */
%left '+' '-'
%left '*' '/' DIVENT
%right UMENOS
```

### 5.4 Decisiones semánticas

**Declaraciones y alcance.** La tabla de símbolos registra el tipo de la primera
asignación de cada variable y el orden en que aparecen. Al terminar el programa, todas
las variables se declaran **al inicio de `main`** con su tipo (`long long`, `double`,
`bool`) y un valor inicial, y cada asignación de Python se traduce como una asignación
simple de C++. Así, una variable asignada por primera vez dentro de un `if` o un
`while` sigue existiendo después del bloque (pruebas 06 y 07).

**Errores semánticos.**

| Error | Cómo se detecta |
| --- | --- |
| variable sin asignar | se lee una variable que todavía no está en la tabla |
| cambio de tipo | se asigna a una variable un valor de tipo distinto al de su primera asignación |
| factorial de un `float` | el argumento de `factorial` es real |
| `factorial` sin importar | se usa `factorial` sin `from math import factorial` |
| cadena fuera de `print` | se asigna u opera con una cadena |
| `and`/`or` con operandos no `bool` | ver abajo |

**División.** `/` de Python siempre es real: si los dos operandos son enteros, se
traduce `(double)a / b`. `//` entre no negativos se traduce `a / b`. En el caso general
(**punto extra**), al cociente truncado de C++ se le resta 1 cuando la división no es
exacta y los signos son distintos:

```
a // b   ⟶   a / b - (a / b * b != a && (a < 0) != (b < 0))
```

**Impresión.** `print(e)` se traduce como `cout << e << endl;`, salvo que `e` sea `bool`:
`print(True)` imprime `True`, así que se traduce `cout << (e ? "True" : "False") << endl;`.
Si el programa imprime algún `float`, el traductor agrega `cout.precision(15);` al inicio de
`main`: `cout` usa 6 cifras significativas por omisión y Python todas las necesarias, así que
`print(1234567.5)` saldría `1.23457e+06`, una diferencia relativa de 2·10⁻⁶, mayor que la
tolerancia de 10⁻⁶ del enunciado. Con 15 cifras la diferencia queda por debajo de 10⁻¹⁴.

**Conversiones.** `int(e)`, `float(e)` y `bool(e)` se traducen como `(long long)(e)`,
`(double)(e)` y `(bool)(e)`. `int()` de Python y la conversión de C++ truncan hacia cero.

**Operadores lógicos.** `x and y` de Python devuelve uno de sus operandos y `x && y`
de C++ devuelve un `bool`: coinciden solo si los dos operandos son `bool`, y el
traductor lo exige. `not a == b` es `not (a == b)` en Python; como `!` tiene más
precedencia en C++, la traducción es `!(a == b)`.

**Nombres.** Un nombre válido en Python puede ser palabra reservada en C++ (`new`,
`delete`, `auto`, …) o chocar con el esqueleto (`main`, `cout`, `endl`, `std`). En ese
caso se traduce con un `_` al final (prueba 12).

**Conflictos.** `bison -v` no reporta conflictos para `py2cpp.y`.

### 5.5 Ejemplo: ida y vuelta del ejemplo 1

El programa Python generado por `cpp2py` en la sección 4.5, traducido de vuelta con
`py2cpp`:

```cpp
@@incluir pruebas/salidas/01_ejemplo1_if_else_division.vuelta.cpp@@
```

La división entera se tradujo dos veces con la fórmula general. Por eso la expresión es
larga, pero el resultado es el mismo (`3`).

---

## 6. Respuestas a las preguntas del enunciado

### 6.1 ¿Por qué el lenguaje de los numerales romanos válidos es regular?

La expresión regular que usa el lexer es

```
M{0,3}(CM|CD|D?C{0,3})(XC|XL|L?X{0,3})(IX|IV|V?I{0,3})
```

(sin la cadena vacía). Cada grupo escribe una cifra decimal: millares (0 a 3 `M`),
centenas, decenas y unidades. Cada cifra tiene la misma forma con otros símbolos: 9 es
`CM`/`XC`/`IX`, 4 es `CD`/`XL`/`IV`, y 0–3 y 5–8 son un símbolo de cinco opcional
seguido de hasta tres símbolos de uno.

El lenguaje es regular por dos razones:

1. **Lo describe una expresión regular**, y todo lenguaje descrito por una expresión
   regular es regular (teorema de Kleene). `{0,3}` es una abreviatura de una unión
   finita (`ε | M | MM | MMM`).
2. **Es finito.** Hay exactamente 3999 numerales válidos, y todo lenguaje finito es
   regular: basta la unión de las 3999 cadenas, o un autómata que es un árbol de
   prefijos. Ninguna regla obliga a "contar" sin límite: como mucho se repite un
   símbolo tres veces, y eso lo recuerda un autómata finito con unos pocos estados.

### 6.2 El conflicto shift/reduce del else colgante

Sin la anotación `%prec SIN_ELSE`, `bison -v` informa:

```
cpp2py.y: warning: 1 shift/reduce conflict [-Wconflicts-sr]
State 87 conflicts: 1 shift/reduce

State 87
    9 sent: IF '(' expr ')' sent •
   10     | IF '(' expr ')' sent • ELSE sent

    ELSE  shift, and go to state 92
    ELSE      [reduce using rule 9 (sent)]
```

y con `-Wcounterexamples` muestra la entrada ambigua:

```
Example: IF '(' expr ')' IF '(' expr ')' sent • ELSE sent
  Shift derivation:  el else forma parte del if interno
  Reduce derivation: el if interno se cierra y el else queda para el externo
```

En el estado 87 el parser ya apiló `if (a) if (b) S1` y el siguiente token es `else`.
Hay dos acciones posibles:

- **Reducir** con la regla 9: cerrar el `if (b) S1` interno como una sentencia sin
  `else`. El `else` se usaría después para el `if (a)` externo.
- **Desplazar** el `else`: apilarlo encima de `if (b) S1`. La única regla que puede
  completarse es la 10 para el `if` **que está en el tope de la pila**, es decir, el
  interno.

En la pila de un parser LR el `if` más cercano al `else` es siempre el que está más
arriba. Por eso **preferir desplazar asocia el `else` al `if` más cercano**, que es la
regla de C++. Bison ya elige desplazar por defecto, pero deja un aviso. Lo resolvimos
de forma explícita con precedencias:

```
%nonassoc SIN_ELSE
%nonassoc ELSE            /* declarado después: mayor precedencia */
...
sent: IF '(' expr ')' sent %prec SIN_ELSE
    | IF '(' expr ')' sent ELSE sent
```

Ante un conflicto, Bison compara la precedencia de la regla (`SIN_ELSE`) con la del
token (`ELSE`). Como la del token es mayor, desplaza, y el conflicto ya no se reporta:
la gramática final tiene 0 conflictos. Las pruebas 04, 07 y 13 lo comprueban.

### 6.3 ¿Por qué no basta una expresión regular para reconocer bloques bien anidados?

Si cada `INDENT` se ve como un "(" y cada `DEDENT` como un ")", los programas con bloques
bien anidados contienen el lenguaje de los paréntesis balanceados. En particular
contienen `INDENT^n DEDENT^n` para todo `n` (n bloques anidados que se cierran juntos).
Ese lenguaje **no es regular**. Por el lema del bombeo para lenguajes regulares, con
longitud de bombeo `p` se toma `s = INDENT^p DEDENT^p`. Toda descomposición `s = xyz` con
`|xy| ≤ p` y `|y| ≥ 1` tiene `y = INDENT^k`, `k ≥ 1`, y `xy²z = INDENT^(p+k) DEDENT^p` no
está balanceada. Intuitivamente, un autómata finito tiene una cantidad fija de estados y
no puede recordar cuántos bloques hay abiertos si la profundidad no tiene límite.

**Relación con el autómata de pila.** Un autómata de pila sí reconoce este lenguaje:
apila un símbolo con cada "(" y desapila uno con cada ")". La pila de niveles de
sangría del lexer funciona igual:

| Pila de sangrías (lexer) | Autómata de pila |
| --- | --- |
| línea más sangrada: apilar el nivel, emitir `INDENT` | leer "(": apilar |
| línea menos sangrada: desapilar, un `DEDENT` por nivel | leer ")": desapilar |
| la sangría no coincide con ningún nivel: error | no hay transición: rechazar |
| fin del archivo: desapilar todo | aceptar con la pila vacía |

Por eso la sangría no se reconoce solo con expresiones regulares de Flex: el lexer
necesita una pila además del autómata finito. El parser de Bison, que es otro autómata
de pila, comprueba después que cada `INDENT` tenga su `DEDENT`, tratándolos como las
llaves de C++ en la regla `<suite> ::= NEWLINE INDENT <sents> DEDENT`.

### 6.4 «Declarar w y luego usar w»: { w#w : w ∈ {a,b}* } no es libre de contexto

Supongamos que `L = { w#w : w ∈ {a,b}* }` es libre de contexto y sea `p` su longitud de
bombeo. Tomamos

```
s = a^p b^p # a^p b^p ∈ L,      |s| ≥ p.
```

El lema del bombeo para lenguajes libres de contexto garantiza una descomposición
`s = uvxyz` con `|vxy| ≤ p`, `|vy| ≥ 1` y `u vⁱ x yⁱ z ∈ L` para todo `i ≥ 0`. Veamos que
ninguna descomposición cumple esto:

1. **`v` o `y` contiene `#`.** Con `i = 0` la cadena no tiene `#` y no está en `L`.
2. **`vxy` está entera a la izquierda de `#`.** Con `i = 0` la parte izquierda pierde
   `|vy| ≥ 1` símbolos y la derecha no cambia: las dos mitades tienen distinta longitud.
3. **`vxy` está entera a la derecha de `#`.** Es el caso simétrico.
4. **`vxy` contiene el `#` (dentro de `x`).** Como `|vxy| ≤ p`, `v` solo puede tener `b`
   del final de la mitad izquierda e `y` solo `a` del comienzo de la mitad derecha. Con
   `i = 0` queda `a^p b^(p-|v|) # a^(p-|y|) b^p`. Como `|v| + |y| ≥ 1`, cambia la cantidad
   de `b` de la izquierda o la cantidad de `a` de la derecha, y las mitades ya no son
   iguales.

En todos los casos se llega a una contradicción, así que `L` no es libre de contexto.

**Consecuencia para el proyecto.** "Toda variable usada fue declarada antes" pide
comparar un identificador (la `w` de la declaración) con otro arbitrariamente lejano
(la `w` del uso), y eso es justamente `w#w`. Una gramática libre de contexto, y por
tanto Bison, no puede expresarlo. Por eso esa regla se comprueba fuera de la gramática,
con la **tabla de símbolos** de las acciones semánticas.

---

## 7. Batería de pruebas

`make test` ejecuta `pruebas/correr_pruebas.py`, que hace lo siguiente:

- **Calculadoras:** pasa cada archivo de entrada por la calculadora y compara la salida
  con el archivo `.esperado`.
- **Programas C++ válidos** (`pruebas/cpp/`): compila y ejecuta el original con
  `g++ -std=c++17`, lo traduce con `cpp2py`, ejecuta la traducción con `python3`, la
  traduce de vuelta con `py2cpp`, la compila y la ejecuta (**ida y vuelta
  C++ → Python → C++**). Las tres salidas deben coincidir.
- **Programas Python válidos** (`pruebas/python/`): ejecuta el original, lo traduce con
  `py2cpp`, compila y ejecuta la traducción, y compara.
- **Programas con errores** (`pruebas/*/errores/`): la primera línea del archivo indica
  el error esperado (por ejemplo `// ERROR: semántico 7`). El traductor debe imprimir
  `error semántico en línea 7: …` en lugar de una traducción.

Las salidas se comparan línea por línea; dos números reales pueden diferir en el formato
(`3` frente a `3.0`). Cuando el original es Python se usa el criterio del enunciado:
diferencia relativa menor que 10⁻⁶. Cuando el original es C++ se comparan 6 cifras
significativas, porque el propio `cout` del original ya redondea a 6 cifras (`123456.789`
sale `123457`) y ninguna traducción puede recuperar las cifras que el original no imprimió.

| Programa | Qué prueba |
| --- | --- |
| `cpp/01–04`, `python/01–04` | los cuatro ejemplos del enunciado |
| `cpp/05`, `python/05` | if-else / elif anidados en tres niveles |
| `cpp/06`, `python/06` | lazos while anidados; en Python, variables que se usan fuera del bloque donde se asignan |
| `cpp/07` | else colgante dentro de un while y sin llaves |
| `cpp/08`, `python/08` | factorial: 0!, 5!, …, 20!, combinaciones, factorial anidado, negación |
| `cpp/09`, `python/09` | división entera y real, con negativos (punto extra) |
| `cpp/10`, `python/10` | precedencia: `!a == b`, `a - (b - c)`, comparaciones y lógicos |
| `cpp/11` | impresión de bool, `&&`/<code>&#124;&#124;</code> con enteros, `true + 1` |
| `cpp/12`, `python/13` | conversiones implícitas (C++) y explícitas `int()`, `float()`, `bool()` |
| `cpp/13`, `python/11` | comentarios, bloques vacíos (`pass`), sentencia vacía, else if en cadena, bloques de una línea, comillas simples |
| `cpp/14`, `python/12` | nombres reservados del otro lenguaje |
| `cpp/15`, `python/15` | formato de los `double` (en Python → C++, `cout.precision(15)`) |
| `cpp/16`, `python/16` | programa de la demo: if-else anidados, while y factorial |
| `python/07`, `python/14` | primera asignación dentro de if/else; varios DEDENT al final sin salto de línea |
| `cpp/errores` (11), `python/errores` (10) | errores léxicos (carácter inválido, cadena o comentario sin cerrar, sangría inconsistente), sintácticos (falta `;` o `:`, `for`, sangría inesperada) y semánticos (sin declarar, sin asignar, redeclaración, fuera de su bloque, cambio de tipo, factorial de real, cadena en variable, factorial sin importar) |

### 7.1 Ejecución de `make test`

<div class="terminal" markdown="1">

```
@@incluir pruebas/salidas/make_test.txt@@
```

</div>

### 7.2 Traza del parser (para la presentación)

Con la variable de entorno `TRAZA=1`, los traductores muestran cada token que entrega
el lexer y cada regla que reduce el parser (`%define parse.trace`). Fragmento para
un `main` con la sentencia `int x = 2;` (se dejaron solo las líneas de tokens y reducciones; la
regla 6 es `sent: tipo ID '=' expr ';'` y la 20 es `expr: LIT_ENTERO`):

<div class="terminal" markdown="1">

```
@@incluir pruebas/salidas/traza.txt@@
```

</div>

---

## 8. Limitaciones conocidas

- **Enteros.** Python tiene enteros sin límite y C++ no. Se siguió el enunciado (no se
  prueban valores fuera de 64 bits). Si el programa C++ original desborda un `int` de 32
  bits (por ejemplo `int x = factorial(13);`), la traducción a Python no reproduce el
  desbordamiento. Un literal entero se traduce igual en C++, así que una operación
  entre dos literales grandes podría desbordar un `int`.
- **Python** no admite en este subconjunto comparaciones encadenadas (`a < b < c`),
  `//` entre reales, `and`/`or` con operandos que no sean `bool`, ni líneas que
  continúan dentro de paréntesis. Todos estos casos producen un mensaje de error.
- **Ida y vuelta Python → C++ → Python.** El enunciado pide la ida y vuelta desde C++,
  y esa es la que se prueba. La vuelta desde Python no es posible, porque el C++ que
  genera `py2cpp` usa construcciones fuera del subconjunto de C++ (`?:` para imprimir
  bool y conversiones `(double)`).
- **`factorial` de un negativo** devuelve 1 en `factorial.h` y lanza un error en Python.
- **Memoria.** Las acciones crean los valores semánticos con `new` y no los liberan:
  cada traductor procesa un solo programa y termina, así que el sistema operativo
  libera toda la memoria al salir.

---

## 9. Declaración de contribuciones

| Integrante | Contribución |
| --- | --- |
| [Integrante 1] | [completar] |
| [Integrante 2] | [completar] |

---

## 10. Uso de inteligencia artificial

Usamos el asistente **Claude (modelo Claude Opus 5.5, Anthropic) a través de Claude
Code**, una herramienta agéntica que lee, escribe y ejecuta código en el equipo. El
enunciado no permite la IA agéntica; lo consultamos con el profesor y aceptamos la
penalización que nos indicó (20 %). La IA se usó para:

- reescribir de forma más simple el primer avance (lexers, gramáticas y acciones de las
  tres partes),
- escribir la batería de pruebas y el script `correr_pruebas.py`,
- redactar un primer borrador de este informe, que revisamos.

El transcript completo de la conversación (prompts y respuestas) se entrega como anexo,
como pide el enunciado. [Adjuntar el transcript.]

---

## 11. Bibliografía

- Aho, A. V., Lam, M. S., Sethi, R. y Ullman, J. D. (2006). *Compilers: Principles,
  Techniques, and Tools* (2.ª ed.). Addison-Wesley.
- Levine, J. (2009). *flex & bison*. O'Reilly Media.
- Free Software Foundation. *GNU Bison Manual* (versión 3.8).
  https://www.gnu.org/software/bison/manual/
- *Flex: The Fast Lexical Analyzer – Manual.* https://westes.github.io/flex/manual/
- Python Software Foundation. *The Python Language Reference*, §2.1.8 «Indentation».
  https://docs.python.org/3/reference/lexical_analysis.html#indentation
- Sipser, M. (2013). *Introduction to the Theory of Computation* (3.ª ed.). Cengage
  Learning. (Lema del bombeo para lenguajes regulares y libres de contexto.)
- cppreference.com. *C++ Operator Precedence* y *Arithmetic operators*.
  https://en.cppreference.com/w/cpp/language/operator_precedence
