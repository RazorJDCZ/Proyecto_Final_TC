import random
from dataclasses import dataclass
from textwrap import dedent
from typing import Optional


@dataclass(frozen=True)
class Program:
    name: str
    source: str
    expected: Optional[str] = None
    floats: tuple = ()
    cpp_fragments: tuple = ()


@dataclass(frozen=True)
class Failure:
    name: str
    source: str
    category: str
    line: int
    detail: str


def source(text):
    return dedent(text).lstrip("\n")


PDF_PROGRAMS = [
    Program("PDF 1 · condicionales y división", source("""
        a = 17
        b = 5
        q = a // b
        r = a / 2.0
        if q > 2:
            if a - q * b == 2:
                print("resto 2")
            else:
                print("otro resto")
        else:
            print("cociente pequeño")
        print(q)
        print(r)
    """), "resto 2\n3\n8.5\n", (2,)),
    Program("PDF 2 · while y factorial", source("""
        from math import factorial
        n = 1
        suma = 0
        while n <= 5:
            suma = suma + factorial(n)
            n = n + 1
        print(suma)
        k = factorial(n) // factorial(n - 2)
        print(k)
    """), "153\n30\n"),
    Program("PDF 3 · elif, reales y lógica", source("""
        nota = 83
        bono = 1.5
        aprueba = nota >= 70 and not (nota > 100)
        if nota >= 90:
            print("A")
        elif nota >= 80:
            if nota + bono >= 84.5:
                print("A-")
            else:
                print("B+")
        else:
            if nota + bono >= 64.5:
                print("C")
            else:
                print("D")
        if aprueba:
            print("aprobado")
    """), "A-\naprobado\n"),
    Program("PDF 4 · equivalente del else colgante", source("""
        x = 1
        y = -1
        if x > 0:
            if y > 0:
                print("caso 1")
            else:
                print("caso 2")
    """), "caso 2\n"),
]


CUSTOM_PROGRAMS = [
    Program("Tres niveles, varios DEDENT y dos elif", source("""
        a = 1
        if a == 3:
            print("tres")
        elif a == 2:
            print("dos")
        elif a == 1:
            if a > 0:
                if a < 2:
                    print("interior")
                else:
                    print("no")
        else:
            print("otro")
        print("fuera")
    """), "interior\nfuera\n"),
    Program("While anidados y variables que salen del bloque", source("""
        i = 0
        total = 0
        while i < 2:
            j = 0
            while j < 2:
                total = total + j + i
                j = j + 1
            ultima = total
            i = i + 1
        print(j)
        print(ultima)
    """), "2\n4\n", cpp_fragments=("long long ultima", "long long j")),
    Program("Primera asignación en while de una vuelta",
            "i = 0\nwhile i < 1:\n    x = 42\n    i = i + 1\nprint(x)\n", "42\n"),
    Program("Primera asignación en las ramas", source("""
        b = 1
        if b == 1:
            x = 4
        else:
            x = 3
        print(x)
    """), "4\n"),
    Program("Tabs puros, comentarios y DEDENT al EOF",
            "if True:\n\tif True:\n\t\t# en medio\n\n\t\tprint(7)\n\tprint(8)", "7\n8\n"),
    Program("Tabs y espacios compatibles a profundidades distintas",
            "if True:\n    if True:\n    \t print(1)\n    print(2)\nprint(3)\n", "1\n2\n3\n"),
    Program("Dos espacios de sangría, con comentario más sangrado",
            "if True:\n        # comentario\n  print(1)\n  \t# no cambia la pila\n  print(2)\n", "1\n2\n"),
    Program("CRLF, BOM y última línea sin salto",
            "\ufeffx=2\r\nif x>0:\r\n\tprint(x)\r\nprint(4)", "2\n4\n"),
    Program("Indentación suspendida dentro de paréntesis",
            "if True:\n\tvalue = (\n  40\n\t\t+ 2  # parte de la misma expresión\n)\n\tprint(value)\n", "42\n"),
    Program("Continuación explícita sin cambiar el nivel",
            "if True:\n    x = 1 + \\\n9\n    print(x)\n", "10\n"),
    Program("Continuación explícita sin salto al EOF",
            "print(1 + \\\n2)", "3\n"),
    Program("Control de línea breve y pass",
            "if False: pass\nelif True: print(2)\nelse: pass\nwhile False: pass\n", "2\n"),
    Program("Entrada vacía o de comentarios", "\t# solo comentario\n \t\n", ""),
    Program("Booleanos, not y precedencia", source("""
        a = True
        b = False
        print(not a == b)
        print((not a) == b)
        print(a or b and b)
        print(not 0)
        print(-True + 6)
        print(True + True)
        print(not 2 == 3)
        print((not 2) == 3)
    """), "True\nTrue\nTrue\nTrue\n5\n2\nTrue\nFalse\n"),
    Program("and/or conservan valores y cortocircuito", source("""
        a = 7
        b = -4
        cero = 0
        f = False
        t = True
        print(a and b)
        print(cero and (a // cero))
        print(t or (a // cero > 0))
        print(f and (a // cero > 0))
        print(0 or True)
        print(9 and False)
        print(b or a)
    """), "-4\n0\nTrue\nFalse\nTrue\nFalse\n-4\n"),
    Program("Comparación encadenada y operando omitido", source("""
        a = 0
        b = 3
        print(a < b <= 4 != 6 > 5)
        print(b < a < b // a)
        print(3 < 2 < 1)
        print(b == 3 >= 3)
    """), "True\nFalse\nFalse\nTrue\n"),
    Program("División negativa, signos y extremos de 64 bits", source("""
        low = -9223372036854775808
        high = 9223372036854775807
        a = -7
        b = 2
        print(a // b)
        print(7 // -2)
        print(a // -2)
        print(low // 3)
        print(high // -2)
        print(1 // low)
        print(a // True)
        print(True // a)
    """), "-4\n-4\n3\n-3074457345618258603\n-4611686018427387904\n-1\n-7\n-1\n"),
    Program("Se recalcula // en la condición del while", source("""
        n = -7
        d = 2
        while n // d < 0:
            print(n // d)
            n = n + 3
        print(n)
    """), "-4\n-2\n-1\n2\n"),
    Program("Comparaciones exactas entre entero y float", source("""
        big = 9007199254740993
        vale = 9007199254740992.0
        print(big == vale)
        print(big > vale)
        print(-big < -vale)
        print(9223372036854775807 < 9223372036854775808.0)
        print(-9223372036854775808 == -9223372036854775808.0)
    """), "False\nTrue\nTrue\nTrue\nTrue\n"),
    Program("División real, precisión y restablecimiento de cout", source("""
        a = 7 / 2
        b = 1.23456789
        print(a)
        print(b)
        print(format(b, ".6g"))
        print(-0.0)
        print(3.e-8 / 4)
        print(2.0 / 2)
    """), "3.5\n1.23456789\n1.23457\n-0.0\n7.5e-09\n1.0\n", (0, 1, 3, 4, 5),
            ("setprecision(17)", "setprecision(6)")),
    Program("Literales, cadenas Unicode y escapes",
            "print(0b_101 + 0x10 + 0o7 + 1_000)\n"
            r'print(("uno\\dos \"sí\" \t \u00f1 \U0001f642 \xe9" ))' "\n"
            "print('es # texto')\n", "1028\nuno\\dos \"sí\" \t ñ 🙂 é\nes # texto\n"),
    Program("Nombres reservados de C++ y prefijo de temporales", source("""
        main = 7
        cout = -2
        py_tmp_1 = main // cout
        __debug_name = 1
        format = 9
        print(py_tmp_1 + __debug_name + format)
    """), "6\n"),
    Program("Factorial de 0 y 20 y precedencia", source("""
        from math import factorial
        print(factorial(0))
        print(factorial(20))
        print(factorial(3) * 2 + factorial(2))
    """), "1\n2432902008176640000\n14\n"),
    Program("Cadena aritmética larga", "print(" + " + ".join(["1"] * 400) + ")\n", "400\n"),
]


def generated_programs():
    rng = random.Random(2137)
    quotients = [f"print(({a}) // ({b}))" for a in range(-8, 9) for b in range(-8, 9) if b]
    tests = []
    for _ in range(128):
        a, b = (rng.randint(-5000, 5000) for _ in range(2))
        c = rng.choice([n for n in range(-13, 14) if n])
        tests.append(f"print((({a}) * ({b}) - ({c})) // ({c}))")
    decimals = [f"print({rng.randint(10000001, 99999999)}.1234567e{rng.randint(-140, 140)})"
                for _ in range(80)]
    return [
        Program("Matriz de 272 divisiones enteras", "\n".join(quotients)),
        Program("128 operaciones compuestas reproducibles", "\n".join(tests)),
        Program("80 reales y exponentes reproducibles", "\n".join(decimals), floats=tuple(range(80))),
    ]


ERRORS = [
    Failure("sangría inicial", "  print(1)\n", "de sangría", 1, "inesperado"),
    Failure("falta el cuerpo", "if True:\nprint(1)\n", "de sangría", 2, "bloque"),
    Failure("falta el cuerpo al EOF", "if True:\n  # comentario", "de sangría", 2, "bloque"),
    Failure("dedent a columna que nunca se abrió", "if True:\n    print(1)\n  print(2)\n", "de sangría", 3, "nivel"),
    Failure("tab seguido de espacios equivalentes",
            "if True:\n\tprint(1)\n        print(2)\n", "de sangría", 3, "mezcla"),
    Failure("espacios seguidos de tab equivalente",
            "if True:\n        print(1)\n\tprint(2)\n", "de sangría", 3, "mezcla"),
    Failure("tab conflictivo al apilar",
            "if True:\n    if True:\n\tprint(1)\n", "de sangría", 3, "mezcla"),
    Failure("tab conflictivo al desapilar",
            "if True:\n\tif True:\n\t\tprint(1)\n        print(2)\n", "de sangría", 4, "mezcla"),
    Failure("sangría inesperada tras sentencia", "print(1)\n\tprint(2)\n", "de sangría", 2, "inesperado"),
    Failure("comentario no forma un cuerpo", "while False:\n    # comentario\nprint(3)", "de sangría", 3, "bloque"),
    Failure("carácter no reconocido", "x = 1\r\n@\r\n", "léxico", 2, "carácter"),
    Failure("cadena sin cerrar", 'print("hola\n', "léxico", 1, "sin cerrar"),
    Failure("escape inválido", r'print("\xZ0")', "léxico", 1, "escape"),
    Failure("cero inicial incorrecto", "x = 012\n", "léxico", 1, "numérico"),
    Failure("literal entero demasiado grande", "print(9223372036854775808)", "léxico", 1, "64 bits"),
    Failure("palabra fuera del subconjunto", "def f():\n    pass\n", "léxico", 1, "fuera"),
    Failure("operador fuera del subconjunto", "print(1 % 2)\n", "léxico", 1, "carácter"),
    Failure("faltan dos puntos", "if True\n    print(1)\n", "sintáctico", 1, "inesperado"),
    Failure("paréntesis no cerrado", "print(\n    2\n", "sintáctico", 3, "fin de entrada"),
    Failure("else sin if", "else:\n    pass\n", "sintáctico", 1, "inesperado"),
    Failure("print con varias expresiones", "print(1, 2)\n", "sintáctico", 1, "inesperado"),
    Failure("cadena asignada", 'x = "hola"\n', "sintáctico", 1, "cadena"),
    Failure("importación no admitida", "from algebra import factorial\n", "sintáctico", 1, "importación"),
    Failure("formato no reconocido", 'print(format(1.5, ".2g"))\n', "sintáctico", 1, "solo se admite"),
    Failure("variable inexistente", "print(x)\n", "semántico", 1, "sin asignar"),
    Failure("primera asignación lee la propia variable", "x = x + 1\n", "semántico", 1, "sin asignar"),
    Failure("asignación perdida en una rama", "if False:\n    x = 2\nprint(x)\n", "semántico", 3, "sin asignar"),
    Failure("while de cero vueltas", "i = 1\nwhile i < 1:\n    x = 5\nprint(x)\n", "semántico", 4, "sin asignar"),
    Failure("tipo cambia de int a float", "x = 1\nx = 1.5\n", "semántico", 2, "cambio de tipo"),
    Failure("tipo cambia de bool a int", "x = True\nx = 1\n", "semántico", 2, "cambio de tipo"),
    Failure("factorial sin importación", "print(factorial(2))\n", "semántico", 1, "requiere"),
    Failure("factorial float", "from math import factorial\nprint(factorial(2.5))", "semántico", 2, "entero"),
    Failure("factorial con negativo conocido", "from math import factorial\nprint(factorial(-2))", "semántico", 2, "no negativo"),
    Failure("división entera con reales", "print(5.5 // 2)\n", "semántico", 1, "requiere operandos enteros"),
    Failure("sin C++ parcial", "print(1)\nprint(no_asignada)\n", "semántico", 2, "sin asignar"),
]
