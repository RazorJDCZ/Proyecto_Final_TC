import argparse
import itertools
import json
import math
import os
import shlex
import subprocess
import sys
import tempfile
from pathlib import Path

from cases import CUSTOM_PROGRAMS, ERRORS, PDF_PROGRAMS, generated_programs


ROOT = Path(__file__).resolve().parents[1]
ENV = dict(os.environ, LC_ALL="C", PYTHONIOENCODING="utf-8")


def require(predicate, reason):
    if not predicate:
        raise AssertionError(reason)


def run(command, source=None, timeout=12):
    return subprocess.run([str(item) for item in command], input=source, capture_output=True,
                          timeout=timeout, env=ENV)


def text(raw):
    return raw.decode("utf-8").replace("\r\n", "\n")


def translate(program, source):
    result = run([program], source.encode("utf-8"))
    require(result.returncode == 0 and not result.stderr,
            f"{program.name} falló: {text(result.stdout)[:350]} {result.stderr[:350]!r}")
    return text(result.stdout)


def run_python(source, directory):
    script = directory / "programa.py"
    script.write_bytes(source.encode("utf-8"))
    result = run([sys.executable, script])
    require(result.returncode == 0 and not result.stderr, f"El Python falló: {result.stderr[:1500]!r}")
    return text(result.stdout)


def run_cpp(source, directory, compiler):
    path = directory / "programa.cpp"
    executable = directory / ("original.exe" if os.name == "nt" else "original")
    path.write_bytes(source.encode("utf-8"))
    build = run([*compiler, "-std=c++17", "-O0", "-I", ROOT, path, "-o", executable], timeout=30)
    require(build.returncode == 0, f"El C++ no compiló: {build.stderr[:4000]!r}")
    result = run([executable])
    require(result.returncode == 0 and not result.stderr, f"El C++ falló: {result.stderr[:800]!r}")
    return text(result.stdout)


def compare(actual, expected, floating_positions=(), context=""):
    if not floating_positions:
        require(actual == expected, f"{context}\nEsperado {expected[:400]!r}\nObtenido {actual[:400]!r}")
        return
    got, wanted = actual.split("\n"), expected.split("\n")
    require(len(got) == len(wanted), f"{context}: cantidad distinta de líneas")
    for index, (line, target) in enumerate(zip(got, wanted)):
        if index in floating_positions:
            a, b = float(line), float(target)
            if a == b == 0:
                equal = math.copysign(1, a) == math.copysign(1, b)
            else:
                equal = a == b or abs(a - b) < 1e-6 * abs(b)
            require(equal, f"{context}: real {line} difiere de {target} en línea {index + 1}")
        else:
            require(line == target, f"{context}: línea {index + 1}, {line!r} != {target!r}")


def valid_programs():
    return [*PDF_PROGRAMS, *CUSTOM_PROGRAMS, *generated_programs()]


def audit_indentation(translator):
    prefixes = ("", " ", "  ", "    ", "        ", "\t", " \t", "\t ", "\t\t", "    \t ")
    count = 0
    for first, second in itertools.product(prefixes, repeat=2):
        variants = (
            f"if True:\n{first}x = 1\n{second}print(x)\n",
            f"if True:\n{first}if True:\n{second}print(1)\n{first}print(2)\nprint(3)\n",
        )
        for source in variants:
            expected_line = None
            try:
                compile(source, "<sangría>", "exec")
            except IndentationError as failure:
                expected_line = failure.lineno
            result = run([translator], source.encode("utf-8"))
            output = text(result.stdout)
            if expected_line is None:
                require(result.returncode == 0, f"CPython aceptó {source!r} pero py2cpp devolvió {output}")
            else:
                prefix = f"error de sangría (línea {expected_line}): "
                require(result.returncode == 1 and output.startswith(prefix),
                        f"CPython señaló la línea {expected_line} de {source!r}; py2cpp devolvió {output}")
            count += 1
    print(f"{count} combinaciones de tabs y espacios comparadas con CPython.")


def audit(translator, compiler, baseline):
    snapshot = {}
    cases = valid_programs()
    with tempfile.TemporaryDirectory(prefix="py2cpp-tests-") as temp:
        directory = Path(temp)
        for case in cases:
            cpp = translate(translator, case.source)
            require("int main() {" in cpp and cpp.endswith("    return 0;\n}\n"),
                    f"{case.name}: falta el esqueleto de C++")
            for fragment in case.cpp_fragments:
                require(fragment in cpp, f"{case.name}: falta {fragment!r}")
            if baseline is None:
                python_result = run_python(case.source, directory)
                if case.expected is not None:
                    compare(python_result, case.expected, context=case.name)
                compare(run_cpp(cpp, directory, compiler), python_result, case.floats, case.name)
            else:
                require(cpp == baseline[case.name], f"{case.name}: difiere de la salida Linux")
            snapshot[case.name] = cpp
            print(f"OK  {case.name}")

        for error in ERRORS:
            result = run([translator], error.source.encode("utf-8"))
            message = text(result.stdout)
            prefix = f"error {error.category} (línea {error.line}): "
            require(result.returncode == 1 and not result.stderr and message.startswith(prefix)
                    and len(message.splitlines()) == 1 and error.detail in message,
                    f"{error.name}: se esperaba {prefix!r} con {error.detail!r}; se obtuvo {message!r}")
            if baseline is not None:
                require(message == baseline[error.name], f"{error.name}: diagnóstico distinto")
            snapshot[error.name] = message

    verified = "comparación C++/Python" if baseline is None else "misma traducción que Linux"
    print(f"{len(cases)} programas válidos ({verified}) y {len(ERRORS)} errores verificados.")
    audit_indentation(translator)
    return snapshot


def main():
    parser = argparse.ArgumentParser(description="Prueba py2cpp contra el intérprete de Python.")
    parser.add_argument("translator", type=Path)
    parser.add_argument("--compiler", default=os.environ.get("CXX", "g++"))
    group = parser.add_mutually_exclusive_group()
    group.add_argument("--save-baseline", type=Path)
    group.add_argument("--compare-baseline", type=Path)
    args = parser.parse_args()
    baseline = None
    if args.compare_baseline:
        baseline = json.loads(args.compare_baseline.read_text(encoding="utf-8"))
    snapshot = audit(args.translator.resolve(strict=True), shlex.split(args.compiler), baseline)
    if args.save_baseline:
        args.save_baseline.write_text(json.dumps(snapshot, ensure_ascii=False, indent=2), encoding="utf-8")


if __name__ == "__main__":
    main()
