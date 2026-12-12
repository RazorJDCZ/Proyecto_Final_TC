import random
from dataclasses import dataclass
from textwrap import dedent, indent
from typing import Optional


@dataclass(frozen=True)
class Example:
    name: str
    source: str
    expected: Optional[str] = None
    fragments: tuple = ()


@dataclass(frozen=True)
class Invalid:
    name: str
    source: str
    category: str
    line: int
    detail: str


def program(body="", preamble=None):
    if preamble is None:
        preamble = '#include <iostream>\n#include "factorial.h"\nusing namespace std;\n\n'
    content = indent(dedent(body).strip("\n"), "    ")
    if content:
        content += "\n"
    return preamble + "int main() {\n" + content + "    return 0;\n}\n"


PDF_EXAMPLES = [
    Example("PDF 1 – if anidados y división", program("""
        int a = 17;
        int b = 5;
        int q = a / b;
        double r = a / 2.0;
        if (q > 2) {
            if (a - q * b == 2) {
                cout << "resto 2" << endl;
            } else {
                cout << "otro resto" << endl;
            }
        } else {
            cout << "cociente pequeño" << endl;
        }
        cout << q << endl;
        cout << r << endl;
    """), "resto 2\n3\n8.5\n"),
    Example("PDF 2 – factorial y while", program("""
        int n = 1;
        int suma = 0;
        while (n <= 5) {
            suma = suma + factorial(n);
            n = n + 1;
        }
        cout << suma << endl;
        int k = factorial(n) / factorial(n - 2);
        cout << k << endl;
    """), "153\n30\n", ("from math import factorial",)),
    Example("PDF 3 – else if, double y lógica", program("""
        int nota = 83;
        double bono = 1.5;
        bool aprueba = nota >= 70 && !(nota > 100);
        if (nota >= 90) {
            cout << "A" << endl;
        } else if (nota >= 80) {
            if (nota + bono >= 84.5) {
                cout << "A-" << endl;
            } else {
                cout << "B+" << endl;
            }
        } else {
            cout << "C" << endl;
        }
        if (aprueba) {
            cout << "aprobado" << endl;
        }
    """), "A-\naprobado\n"),
    Example("PDF 4 – else colgante", program("""
        int x = 1;
        int y = -1;
        if (x > 0)
            if (y > 0)
                cout << "caso 1" << endl;
            else
                cout << "caso 2" << endl;
    """), "caso 2\n"),
]


def generated_examples():
    signed = [
        f"cout << (({a}) / ({b})) << endl;"
        for a in range(-8, 9)
        for b in range(-8, 9)
        if b != 0
    ]
    rng = random.Random(2526)
    expressions = []
    for _ in range(180):
        a, b, c = (rng.randint(-100, 100) for _ in range(3))
        d = rng.choice([value for value in range(-10, 11) if value != 0])
        expressions.append(f"cout << (((({a}) + ({b})) * ({c})) / ({d})) << endl;")
    return [
        Example("Matriz de división entera (272 cocientes)", program("\n".join(signed))),
        Example("Aritmética generada con semilla fija (180 expresiones)", program("\n".join(expressions))),
    ]


CUSTOM_EXAMPLES = [
    Example("Tres niveles de if/else", program("""
        int a = 3;
        int b = 2;
        int c = 1;
        if (a > 0) {
            if (b < a) {
                if (c > b) cout << "arriba" << endl;
                else cout << "centro" << endl;
            } else cout << "b" << endl;
        } else cout << "a" << endl;
    """), "centro\n"),
    Example("While anidados y variables locales", program("""
        int i = 0;
        int total = 0;
        while (i < 3) {
            int j = 0;
            while (j < 2) {
                int term = i * j;
                total = total + term;
                j = j + 1;
            }
            i = i + 1;
        }
        cout << total << endl;
    """), "3\n"),
    Example("Else colgante a través de un while sin llaves", program("""
        int n = 2;
        if (n)
            while (n)
                if (n > 1)
                    n = 0;
                else
                    cout << "interior" << endl;
        else
            cout << "exterior" << endl;
        cout << n << endl;
    """), "0\n"),
    Example("Precedencia, negación y comparaciones C++", program("""
        bool a = true;
        bool b = false;
        cout << (!a == b) << endl;
        cout << !(a == b) << endl;
        cout << (3 < 2 < 1) << endl;
        cout << 10 - 3 - 2 << endl;
        cout << 21 / 3 / 2 << endl;
        cout << (21 / (3 / 2)) << endl;
        cout << (true || false && false) << endl;
        cout << -true + (2 * 6) << endl;
        cout << (8 >= 7 && 9 != 0) << endl;
    """), "1\n1\n1\n5\n3\n21\n1\n11\n1\n"),
    Example("Booleanos y cortocircuito con operandos peligrosos", program("""
        int cero = 0;
        int sin_valor;
        int uno = 1;
        bool apagado = false;
        bool prendido = true;
        cout << (apagado && uno / cero > 0) << endl;
        cout << (prendido || uno / cero > 0) << endl;
        cout << (false && sin_valor > 0) << endl;
        cout << (true || sin_valor > 0) << endl;
        cout << (apagado || (prendido && uno / uno > 0)) << endl;
        cout << !prendido << endl;
    """), "0\n1\n0\n1\n1\n0\n", ("print(1)", "print(0)")),
    Example("Preámbulo del while se recalcula", program("""
        int n = -7;
        int divisor = 2;
        while (n / divisor < 0) {
            cout << n / divisor << endl;
            n = n + 3;
        }
        while (n > 0 && factorial(n) > 1)
            n = n - 1;
        cout << n << endl;
    """), "-3\n-2\n-1\n"),
    Example("Factores negativos, cero y 20!", program("""
        int n = -3;
        cout << factorial(n) << endl;
        cout << factorial(0) << endl;
        cout << factorial(factorial(3)) << endl;
        cout << factorial(20) << endl;
    """), "1\n1\n720\n2432902008176640000\n"),
    Example("Extremos enteros y paso a double", program("""
        long long bajo = -9223372036854775807LL - 1;
        long long alto = 9223372036854775807LL;
        long long exacto = 9007199254740993LL;
        int a = -5;
        int b = -2;
        cout << bajo / 3 << endl;
        cout << alto / b << endl;
        cout << 1 / bajo << endl;
        cout << a / b << endl;
        cout << exacto / 2 << endl;
        cout << (exacto == 9007199254740992.0) << endl;
        cout << (exacto > 9007199254740992.0) << endl;
    """), "-3074457345618258602\n-4611686018427387903\n0\n2\n4503599627370496\n1\n0\n"),
    Example("Formato double a seis cifras y conversión", program("""
        double asignada = 1;
        asignada = 3;
        cout << asignada / 2 << endl;
        cout << 1.23456789 << endl;
        cout << 1234567.89 << endl;
        cout << .000000123456789 << endl;
        cout << 5.e-2 << endl;
        cout << -0.0 << endl;
        cout << 1.e308 << endl;
        cout << 123.456789 + true << endl;
    """), "1.5\n1.23457\n1.23457e+06\n1.23457e-07\n0.05\n-0\n1e+308\n124.457\n",
            ('print(format(', '".6g"))')),
    Example("Asignación en ambas ramas y bloque simple", program("""
        bool lado = false;
        int x;
        int y;
        {
            if (lado) x = 3;
            else x = 4;
            y = x * 2;
        }
        cout << y << endl;
    """), "8\n"),
    Example("Rama constante y declaraciones sin inicializador", program("""
        int n;
        if (!false) n = 8;
        int m;
        { m = n + 2; }
        cout << m << endl;
    """), "10\n"),
    Example("Lecturas en cuerpos inalcanzables", program("""
        int x;
        if (false) cout << x << endl;
        else cout << "alcanzable" << endl;
        while (false) cout << x << endl;
        if (factorial(0)) cout << "también" << endl;
    """), "alcanzable\ntambién\n", ("if False:\n    pass", "while False:\n    pass")),
    Example("Bloques vacíos y cuerpos sin salida", program("""
        bool bandera = false;
        while (bandera) {}
        if (bandera) { int local; } else {}
        {}
    """), "", ("while bandera:\n    pass", "else:\n    pass")),
    Example("Main vacío", "int main() { return 0; }", "", ("pass\n",)),
    Example("Renombrado de variables y temporales", program("""
        int print = 7;
        int _cpp_print = 8;
        int _cpp_tmp_1 = 5;
        int format = 2;
        int def = 1;
        int True = 3;
        int __debug__ = 6;
        cout << print / format << endl;
        cout << (_cpp_print + _cpp_tmp_1 + def + True + __debug__) << endl;
        cout << 2.5 << endl;
    """), "3\n23\n2.5\n"),
    Example("Cadenas UTF-8, escapes y salida cualificada", program(r'''
        std::cout << ("¡Qué tal! // \"comilla\" \\") << std::endl;
        cout << "A\tB\nC" << endl;
        cout << "fin\000ignorado" << endl;
        cout << "\xC3\xB1" << endl;
        cout << "/* no es comentario */" << endl;
        cout << 010 + 1 << endl;
    '''), '¡Qué tal! // "comilla" \\\nA\tB\nC\nfin\nñ\n/* no es comentario */\n9\n'),
    Example("Preprocesador multilínea, BOM, comentarios y CRLF",
            "\ufeff" + program("""
                /* primera
                    segunda */ int a = 10; // comentario
                cout << a << endl;
            """, preamble='#include <iostream>\n#define UNUSED \\\n  5\nusing /* entorno */ namespace std;\n')
            .replace("\n", "\r\n").rstrip("\r\n"), "10\n"),
    Example("Comentario de línea continuado",
            program("int a = 10;\n// comentario \\\n@ ignorado\ncout << a << endl;"), "10\n"),
    Example("Expresión larga con materialización de subexpresiones",
            program("cout << (" + " + ".join(["1"] * 420) + ") << endl;"), "420\n"),
]


INVALID_PROGRAMS = [
    Invalid("carácter inválido", "int main() {\n@;\nreturn 0;\n}\n", "léxico", 2, "carácter"),
    Invalid("operador omitido", "int main() {\nint a = 0;\na++;\nreturn 0;\n}\n", "léxico", 3, "operador"),
    Invalid("keyword fuera del subconjunto", "int main() {\nfor (;;) {}\nreturn 0;\n}\n", "léxico", 2, "fuera"),
    Invalid("comentario abierto", "int main() {\n/* comentario\n todavía", "léxico", 2, "sin cerrar"),
    Invalid("cadena abierta", 'int main() {\ncout << "abierta\nreturn 0;}', "léxico", 2, "sin cerrar"),
    Invalid("octal incorrecto", "int main() {\nint a = 08;\nreturn 0;\n}\n", "léxico", 2, "entero inválido"),
    Invalid("exponente incompleto", "int main() {\ndouble d = 1e+;\nreturn 0;\n}\n", "léxico", 2, "numérico"),
    Invalid("entero fuera de rango", "int main() {\nint a = 9223372036854775808;\nreturn 0;\n}\n", "léxico", 2, "64 bits"),
    Invalid("real fuera de rango", "int main() {\ndouble d = 1e309;\nreturn 0;\n}\n", "léxico", 2, "rango"),
    Invalid("escape fuera de alcance", 'int main() {\ncout << "\\q" << endl;\nreturn 0;}\n', "léxico", 2, "escape"),
    Invalid("punto y coma ausente", "int main() {\nint a = 1\ncout << a << endl;\nreturn 0;\n}\n", "sintáctico", 3, "inesperado"),
    Invalid("main ausente", "", "sintáctico", 1, "fin de entrada"),
    Invalid("llave final ausente", "int main() {\nreturn 0;\n", "sintáctico", 3, "fin de entrada"),
    Invalid("retorno incorrecto", "int main() {\nreturn 1;\n}\n", "sintáctico", 2, "return 0"),
    Invalid("cadena fuera de cout", 'int main() {\nint a = "texto";\nreturn 0;}\n', "sintáctico", 2, "cadena"),
    Invalid("cout con varias expresiones", "int main() {\ncout << 1 << 2 << endl;\nreturn 0;}\n", "sintáctico", 2, "inesperado"),
    Invalid("comparación sin paréntesis en cout", "int main() {\ncout << 2 < 5 << endl;\nreturn 0;}\n", "sintáctico", 2, "inesperado"),
    Invalid("función del usuario", "int doble() {return 0;}\nint main(){return 0;}", "sintáctico", 1, "inesperado"),
    Invalid("factorial posfijo", "int main() {\ncout << 4! << endl;\nreturn 0;}\n", "sintáctico", 2, "inesperado"),
    Invalid("variable inexistente", "int main() {\ncout << x << endl;\nreturn 0;\n}\n", "semántico", 2, "sin declarar"),
    Invalid("asignación antes de declarar", "int main() {\nx = 1;\nint x;\nreturn 0;}\n", "semántico", 2, "sin declarar"),
    Invalid("lectura sin inicializar", "int main() {\nint x;\ncout << x << endl;\nreturn 0;}\n", "semántico", 3, "sin asignar"),
    Invalid("autorreferencia", "int main() {\nint x = x;\nreturn 0;}\n", "semántico", 2, "sin asignar"),
    Invalid("alcance cerrado", "int main() {\n{int x = 1;}\ncout << x << endl;\nreturn 0;}\n", "semántico", 3, "alcance"),
    Invalid("alcance de cuerpo implícito", "int main() {\nif (true) int x = 1;\ncout << x << endl;\nreturn 0;}\n", "semántico", 3, "alcance"),
    Invalid("redeclaración interna", "int main() {\nint x = 1;\n{ int x = 2; }\nreturn 0;}\n", "semántico", 3, "redeclaración"),
    Invalid("redeclaración en bloques distintos", "int main() {\n{ int x; }\n{ int x; }\nreturn 0;}\n", "semántico", 3, "redeclaración"),
    Invalid("cambio de tipo", "int main() {\nint x = 1;\nx = 1.5;\nreturn 0;}\n", "semántico", 3, "tipo incompatible"),
    Invalid("tipo de inicializador", "int main() {\nbool x = 1.5;\nreturn 0;}\n", "semántico", 2, "tipo incompatible"),
    Invalid("factorial double", "int main() {\ncout << factorial(2.5) << endl;\nreturn 0;}\n", "semántico", 2, "argumento entero"),
    Invalid("factorial bool", "int main() {\ncout << factorial(true) << endl;\nreturn 0;}\n", "semántico", 2, "argumento entero"),
    Invalid("asignación solo en una rama", "int main() {\nbool b = false;\nint x;\nif(b) x=1;\ncout<<x<<endl;\nreturn 0;}\n", "semántico", 5, "sin asignar"),
    Invalid("while puede no ejecutarse", "int main() {\nint i = 0;\nint x;\nwhile(i) x=1;\ncout<<x<<endl;\nreturn 0;}\n", "semántico", 5, "sin asignar"),
    Invalid("código parcial nunca se imprime", "int main(){\ncout << 1 << endl;\ncout << y << endl;\nreturn 0;}\n", "semántico", 3, "sin declarar"),
    Invalid("línea de error después de preprocesador y comentarios",
            '#include <iostream>\n/* uno\n dos */\nint main() {\n  @\nreturn 0;}', "léxico", 5, "carácter"),
]
