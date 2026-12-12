import argparse
import itertools
import random
import shlex
import sys
import tempfile
from pathlib import Path


HERE = Path(__file__).resolve().parent
PROJECT = HERE.parent
sys.path.insert(0, str(PROJECT / "Parte_3" / "tests"))
from test_py2cpp import run_cpp, run_python, translate


MINIMUM = -(2 ** 63)
MAXIMUM = 2 ** 63 - 1
BATCH_SIZE = 256


def truncation(a, b):
    """Calcula el cociente de C++ sin convertir a punto flotante."""
    magnitude = abs(a) // abs(b)
    return -magnitude if (a < 0) != (b < 0) else magnitude


def div_pairs():
    small = itertools.product(range(-16, 17), range(-8, 9))
    boundary = (
        MINIMUM, MINIMUM + 1, MINIMUM + 2, -(2 ** 62), -(2 ** 32) - 1, -(2 ** 32),
        -(2 ** 31) - 1, -(2 ** 31), -17, -3, -2, -1, 0, 1, 2, 3, 17,
        2 ** 31 - 1, 2 ** 31, 2 ** 32 - 1, 2 ** 32, 2 ** 62, MAXIMUM - 2,
        MAXIMUM - 1, MAXIMUM,
    )
    limits = itertools.product(boundary, repeat=2)

    rng = random.Random(4012)
    wide = [(rng.randint(MINIMUM, MAXIMUM), rng.randint(MINIMUM, MAXIMUM)) for _ in range(128)]
    constructed = []
    for index in range(128):
        divisor = rng.randrange(2, 2 ** 31)
        quotient = rng.randrange(1, 2 ** 31)
        remainder = 0 if index % 2 == 0 else rng.randrange(1, divisor)
        dividend = quotient * divisor + remainder
        constructed.append((rng.choice((-1, 1)) * dividend, rng.choice((-1, 1)) * divisor))

    # MINIMUM / -1 excede el entero firmado de 64 bits.
    return list(dict.fromkeys((a, b) for a, b in itertools.chain(small, limits, wide, constructed)
                              if b != 0 and (a, b) != (MINIMUM, -1)))


def cpp_literal(value):
    if value == MINIMUM:
        return "(-9223372036854775807LL - 1LL)"
    return f"({value}LL)"


def cpp_source(pairs):
    lines = ["#include <iostream>", "using namespace std;", "int main() {"]
    lines.extend(f"    cout << ({cpp_literal(a)} / {cpp_literal(b)}) << endl;" for a, b in pairs)
    return "\n".join([*lines, "    return 0;", "}", ""])


def python_source(pairs):
    return "".join(f"print(({a}) // ({b}))\n" for a, b in pairs)


def verify_output(label, actual, expected, cases):
    lines = actual.splitlines()
    if len(lines) != len(expected):
        raise AssertionError(f"{label}: {len(lines)} líneas obtenidas, se esperaban {len(expected)}")
    for index, (line, result) in enumerate(zip(lines, expected), 1):
        if line != result:
            case = f", operandos {cases[index - 1]}" if cases else ""
            raise AssertionError(
                f"{label}, línea {index}{case}: se esperaba {result!r}, se obtuvo {line!r}"
            )


def check_cpp(cpp, expected, cases, cpp2py, py2cpp, directory, compiler):
    verify_output("C++ original", run_cpp(cpp, directory, compiler), expected, cases)
    python = translate(cpp2py, cpp)
    verify_output("C++ → Python", run_python(python, directory), expected, cases)
    result = translate(py2cpp, python)
    verify_output("C++ → Python → C++", run_cpp(result, directory, compiler), expected, cases)


def check_python(python, expected, cases, cpp2py, py2cpp, directory, compiler):
    verify_output("Python original", run_python(python, directory), expected, cases)
    cpp = translate(py2cpp, python)
    verify_output("Python → C++", run_cpp(cpp, directory, compiler), expected, cases)
    result = translate(cpp2py, cpp)
    verify_output("Python → C++ → Python", run_python(result, directory), expected, cases)


def main():
    parser = argparse.ArgumentParser(description="Comprueba la división entera de ambos traductores.")
    parser.add_argument("--cpp2py", type=Path, default=PROJECT / "Parte_2" / "cpp2py")
    parser.add_argument("--py2cpp", type=Path, default=PROJECT / "Parte_3" / "py2cpp")
    parser.add_argument("--compiler", default="g++")
    args = parser.parse_args()
    cpp2py = args.cpp2py.resolve(strict=True)
    py2cpp = args.py2cpp.resolve(strict=True)
    compiler = shlex.split(args.compiler)

    pairs = div_pairs()
    with tempfile.TemporaryDirectory(prefix="division-signos-") as folder:
        directory = Path(folder)
        for name, extension, check in (
            ("division_cpp", ".cpp", check_cpp),
            ("division_python", ".py", check_python),
        ):
            input_path = HERE / "ejemplos" / (name + extension)
            expected = input_path.with_suffix(".esperado.txt").read_text(encoding="utf-8").splitlines()
            check(input_path.read_text(encoding="utf-8"), expected, None,
                  cpp2py, py2cpp, directory, compiler)
            print(f"OK  {input_path.name} ({len(expected)} líneas de salida)", flush=True)

        for start in range(0, len(pairs), BATCH_SIZE):
            batch = pairs[start:start + BATCH_SIZE]
            cpp_expected = [str(truncation(a, b)) for a, b in batch]
            python_expected = [str(a // b) for a, b in batch]
            check_cpp(cpp_source(batch), cpp_expected, batch, cpp2py, py2cpp, directory, compiler)
            check_python(python_source(batch), python_expected, batch, cpp2py, py2cpp, directory, compiler)
            print(f"OK  pares {start + 1} a {start + len(batch)}", flush=True)

    differences = sum(truncation(a, b) != a // b for a, b in pairs)
    print(f"{len(pairs)} pares verificados en cada dirección, incluida la ida y vuelta.")
    print(f"{differences} pares dan cocientes distintos en C++ y en Python.")


if __name__ == "__main__":
    main()
