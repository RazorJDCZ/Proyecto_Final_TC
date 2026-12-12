import itertools
import math
import operator
import random
import subprocess
import sys
from dataclasses import dataclass
from pathlib import Path


@dataclass(frozen=True)
class Case:
    expression: str
    expected: str
    is_error: bool = False

    def output(self, line):
        if self.is_error:
            return f"error (línea {line}): {self.expected}"
        return self.expected


NEGATIVE = "resultado negativo"
ZERO_DIVISION = "división por cero"
ROMAN_RANGE = "resultado fuera de 1..3999"
ROMAN_FORMAT = "numeral mal formado"
BINARY_FORMAT = "número binario mal formado"
SYNTAX = "sintaxis inválida"
UNKNOWN = "carácter no reconocido"

OPERATIONS = {"+": operator.add, "-": operator.sub, "*": operator.mul, "/": operator.floordiv}


def binary(value):
    return format(value, "b")


def roman(value):
    """Oráculo independiente por posición decimal para valores de 1 a 3999."""
    thousands, remainder = divmod(value, 1000)
    hundreds, remainder = divmod(remainder, 100)
    tens, ones = divmod(remainder, 10)
    return (
        "M" * thousands
        + ["", "C", "CC", "CCC", "CD", "D", "DC", "DCC", "DCCC", "CM"][hundreds]
        + ["", "X", "XX", "XXX", "XL", "L", "LX", "LXX", "LXXX", "XC"][tens]
        + ["", "I", "II", "III", "IV", "V", "VI", "VII", "VIII", "IX"][ones]
    )


def run_cases(program, name, cases, newline="\n", final_newline=True):
    input_text = newline.join(case.expression for case in cases)
    if final_newline and cases:
        input_text += newline
    result = subprocess.run(
        [str(program)], input=input_text.encode("utf-8"), capture_output=True, timeout=30
    )
    if result.returncode != 0 or result.stderr:
        raise AssertionError(f"{name}: código {result.returncode}, stderr={result.stderr!r}")
    actual = result.stdout.decode("utf-8").splitlines()
    if len(actual) != len(cases):
        raise AssertionError(f"{name}: {len(cases)} líneas esperadas, {len(actual)} obtenidas")
    for number, (case, output) in enumerate(zip(cases, actual), start=1):
        expected = case.output(number)
        if output != expected:
            raise AssertionError(
                f"{name}, línea {number}: {case.expression[:150]!r}\n"
                f"  esperado: {expected[:150]!r}\n  obtenido: {output[:150]!r}"
            )
    print(f"{name}: {len(cases)} líneas verificadas")
    return len(cases)


def arithmetic_case(expression, value, encode):
    if value < 0:
        return Case(expression, NEGATIVE, True)
    if encode is roman and not 1 <= value <= 3999:
        return Case(expression, ROMAN_RANGE, True)
    return Case(expression, encode(value))


def operation_case(left, right, symbol, encode):
    expression = f"{encode(left)} {symbol} {encode(right)}"
    if symbol == "/" and right == 0:
        return Case(expression, ZERO_DIVISION, True)
    return arithmetic_case(expression, OPERATIONS[symbol](left, right), encode)


def expression_tree(rng, encode, depth):
    if depth == 0:
        value = rng.randint(int(encode is roman), 28)
        return encode(value), value

    left_text, left = expression_tree(rng, encode, depth - 1)
    if left <= 9 and rng.randrange(5) == 0:
        return f"({left_text})!", math.factorial(left)

    right_text, right = expression_tree(rng, encode, depth - 1)
    symbol = rng.choice(tuple(OPERATIONS))
    if (symbol == "-" and left < right) or (symbol == "/" and right == 0):
        symbol = "+"
    return f"({left_text}) {symbol} ({right_text})", OPERATIONS[symbol](left, right)


def generated_cases(encode, seed):
    rng = random.Random(seed)
    for _ in range(500):
        source, value = expression_tree(rng, encode, rng.randint(1, 4))
        yield arithmetic_case(source, value, encode)


def binary_examples():
    return [
        Case("1 + 1", "10"),
        Case("10 - 1", "1"),
        Case("((101+10)*11)-111", "1110"),
        Case("11!", "110"),
        Case("101!", "1111000"),
        Case("110 / 100", "1"),
        Case("1 - 10", NEGATIVE, True),
        Case("1 / 0", ZERO_DIVISION, True),
        Case("0000", "0"),
        Case("000101", "101"),
        Case("0!", "1"),
        Case("1!", "1"),
        Case("11!!", binary(math.factorial(6))),
        Case("10 + 11! * 10", "1110"),
        Case("(10 + 11)!", "1111000"),
        Case("1010 - 11 - 10", "101"),
        Case("1000 / 10 / 10", "10"),
        Case("1001 / 10 * 10", "1000"),
        Case(" \t ( 10 * 11 ) \t ", "110"),
    ]


def roman_examples():
    return [
        Case("V + IV", "IX"),
        Case("((V+II)*III)-VII", "XIV"),
        Case("III!", "VI"),
        Case("II + III!", "VIII"),
        Case("XIV / III", "IV"),
        Case("VII!", ROMAN_RANGE, True),
        Case("IIII + I", ROMAN_FORMAT, True),
        Case("I - V", NEGATIVE, True),
        Case("I - I", ROMAN_RANGE, True),
        Case("I / II", ROMAN_RANGE, True),
        Case("(I - I)!", "I"),
        Case("(I - I) + I", "I"),
        Case("V / (I - I)", ZERO_DIVISION, True),
        Case("MMMCMXCIX + I", ROMAN_RANGE, True),
        Case("(MMMCMXCIX + I) - I", "MMMCMXCIX"),
        Case("(MMMCMXCIX * MMMCMXCIX) / MMMCMXCIX", "MMMCMXCIX"),
        Case("MMMCMXCIX! / MMMCMXCIX!", "I"),
        Case("LXV! / LXIV!", "LXV"),
        Case("III!!", "DCCXX"),
        Case("II + III! * II", "XIV"),
        Case("X - III - II", "V"),
        Case("VIII / II / II", "II"),
    ]


def recovery_cases(encode):
    one = encode(1)
    invalid = "102" if encode is binary else "VX"
    number_error = BINARY_FORMAT if encode is binary else ROMAN_FORMAT
    failures = [
        (invalid, number_error),
        (f"{one} + {invalid}", number_error),
        (f"{one} +", SYNTAX),
        (f"-{one}", SYNTAX),
        (f"{one} {one}", SYNTAX),
        (f"{one})", SYNTAX),
        (f"({one}", SYNTAX),
        ("()", SYNTAX),
        (f"!{one}", SYNTAX),
        (f"{one} ** {one}", SYNTAX),
        (f"{one} $ {one}", UNKNOWN),
        ("\x00", UNKNOWN),
        ("💡", UNKNOWN),
        ("", SYNTAX),
        (" \t ", SYNTAX),
        (f"{one} - {encode(2)}", NEGATIVE),
        (f"{one} / ({one} - {one})", ZERO_DIVISION),
    ]
    for text, expected in failures:
        yield Case(text, expected, True)
        yield Case(f"{one} + {one}", encode(2))
    yield Case(f"{one} +", SYNTAX, True)
    yield Case(invalid, number_error, True)
    yield Case(f"{one} - {encode(2)}", NEGATIVE, True)
    yield Case(f"{one}!", one)


def large_binary_cases():
    rng = random.Random(160)
    for width in (31, 32, 33, 63, 64, 65, 127, 128, 129, 1024, 4096):
        carry_boundary = (1 << width) - 1
        left = rng.getrandbits(width) | (1 << (width - 1))
        right = rng.getrandbits(max(1, width // 2)) + 1
        for symbol in OPERATIONS:
            yield operation_case(left, right, symbol, binary)
        yield operation_case(carry_boundary, 1, "+", binary)
        yield operation_case(1 << width, 1, "-", binary)
        yield operation_case(left, left, "/", binary)
        yield operation_case(left, 1 << width, "/", binary)
    for value in (21, 65, 128, 500, 1024):
        yield Case(f"{binary(value)}!", binary(math.factorial(value)))
    yield Case("0" * 5000 + "1", "1")
    yield Case("(" * 3000 + "1" + ")" * 3000, "1")


def run_suite(bin_program, rom_program):
    total = 0
    total += run_cases(bin_program, "Binaria: ejemplos y precedencia", binary_examples())
    total += run_cases(bin_program, "Binaria: recuperación y CRLF", list(recovery_cases(binary)), "\r\n")
    total += run_cases(bin_program, "Binaria: las cuatro operaciones con operandos 0–31", [
        operation_case(a, b, symbol, binary)
        for a, b, symbol in itertools.product(range(32), range(32), OPERATIONS)
    ])
    total += run_cases(bin_program, "Binaria: precisión y anidamiento", list(large_binary_cases()))
    total += run_cases(bin_program, "Binaria: expresiones generadas", list(generated_cases(binary, 161)))

    total += run_cases(rom_program, "Romana: ejemplos y límites", roman_examples())
    total += run_cases(rom_program, "Romana: recuperación y CRLF", list(recovery_cases(roman)), "\r\n")
    canonical = {roman(value) for value in range(1, 4000)}
    total += run_cases(rom_program, "Romana: los 3999 numerales válidos", [
        Case(roman(value), roman(value)) for value in range(1, 4000)
    ])
    candidates = ["".join(chars) for size in range(1, 5) for chars in itertools.product("IVXLCDM", repeat=size)]
    candidates += ["IIIIIIIIIIIIIIII", "MMMMCMXCIX", "IXIX", "IC", "VX", "XIIII", "xv", "I42", "0", "42", "_I"]
    total += run_cases(rom_program, "Romana: reconocimiento canónico", [
        Case(word, word) if word in canonical else Case(word, ROMAN_FORMAT, True)
        for word in candidates
    ])
    total += run_cases(rom_program, "Romana: expresiones generadas", list(generated_cases(roman, 162)))

    for program, encode in ((bin_program, binary), (rom_program, roman)):
        total += run_cases(program, f"{program.stem}: archivo vacío", [])
        total += run_cases(program, f"{program.stem}: final sin salto y CR", [
            Case(encode(1), encode(1)),
            Case(f"{encode(1)} +", SYNTAX, True),
            Case(encode(2), encode(2)),
        ], "\r", final_newline=False)
        total += run_cases(program, f"{program.stem}: error al final sin salto", [
            Case("  ", SYNTAX, True)
        ], final_newline=False)

    print(f"Total: {total} líneas verificadas sin fallos.")


if __name__ == "__main__":
    if len(sys.argv) != 3:
        sys.exit("Uso: python tests/test_calculators.py <calc_bin> <calc_rom>")
    run_suite(*(Path(arg).resolve(strict=True) for arg in sys.argv[1:]))
