import argparse
import ast
import json
import os
import shlex
import subprocess
import sys
import tempfile
from pathlib import Path

from cases import CUSTOM_EXAMPLES, INVALID_PROGRAMS, PDF_EXAMPLES, generated_examples


PROJECT = Path(__file__).resolve().parents[1]
ENVIRONMENT = dict(os.environ, LC_ALL="C", PYTHONIOENCODING="utf-8")


def require(condition, message):
    if not condition:
        raise AssertionError(message)


def run(command, *, source=None, timeout=10):
    return subprocess.run(
        [str(argument) for argument in command], input=source, capture_output=True,
        env=ENVIRONMENT, timeout=timeout,
    )


def verify_shape(python):
    """Contrato para la Parte 3. La única forma de salida añadida es .6g."""
    for line in python.split("\n"):
        indent = line[:len(line) - len(line.lstrip(" \t"))]
        require("\t" not in indent and len(indent) % 4 == 0, "Sangría distinta de 4 espacios")

    tree = ast.parse(python)
    allowed = (
        ast.Module, ast.ImportFrom, ast.alias, ast.Pass, ast.Assign, ast.If, ast.While, ast.Expr,
        ast.Name, ast.Load, ast.Store, ast.Constant, ast.BinOp, ast.UnaryOp, ast.BoolOp,
        ast.Add, ast.Sub, ast.Mult, ast.Div, ast.FloorDiv, ast.Not, ast.USub, ast.And, ast.Or,
        ast.Compare, ast.Lt, ast.LtE, ast.Gt, ast.GtE, ast.Eq, ast.NotEq, ast.Call,
    )

    def check_node(node, parent=None):
        require(isinstance(node, allowed), f"Forma fuera del contrato: {ast.dump(node)}")
        if isinstance(node, ast.ImportFrom):
            require(node.level == 0 and node.module == "math" and len(node.names) == 1
                    and node.names[0].name == "factorial" and node.names[0].asname is None,
                    "Importación fuera del contrato")
        elif isinstance(node, ast.Compare):
            require(len(node.ops) == 1, "Se encadenaron comparaciones de C++")
        elif isinstance(node, ast.Expr):
            require(isinstance(node.value, ast.Call) and isinstance(node.value.func, ast.Name)
                    and node.value.func.id == "print", "Sentencia de expresión fuera del contrato")
        elif isinstance(node, ast.Call):
            require(isinstance(node.func, ast.Name) and not node.keywords,
                    "Llamada fuera del contrato")
            name = node.func.id
            if name == "format":
                require(isinstance(parent, ast.Call) and parent.func.id == "print"
                        and len(node.args) == 2 and isinstance(node.args[1], ast.Constant)
                        and node.args[1].value == ".6g", "Formato de salida fuera del contrato")
            else:
                require(name in {"print", "factorial"} and len(node.args) == 1,
                        "Solo se permiten print y factorial")
        elif isinstance(node, ast.Constant) and isinstance(node.value, str):
            require(isinstance(parent, ast.Call) and parent.func.id in {"print", "format"},
                    "Cadena fuera de una impresión")
        for child in ast.iter_child_nodes(node):
            check_node(child, node)

    check_node(tree)


def decode_cpp2py(result):
    return result.stdout.decode("utf-8").replace("\r\n", "\n")


def compare_executions(case, python, compiler, work):
    cpp_path = work / "original.cpp"
    python_path = work / "translation.py"
    executable = work / ("original.exe" if os.name == "nt" else "original")
    cpp_path.write_bytes(case.source.encode("utf-8"))
    python_path.write_bytes(python.encode("utf-8"))

    build = run([*compiler, "-std=c++17", "-O0", "-I", PROJECT, cpp_path, "-o", executable],
                timeout=30)
    require(build.returncode == 0, f"C++ original no compiló\n{build.stderr.decode('utf-8', 'replace')[:3000]}")
    original = run([executable])
    translated = run([sys.executable, python_path])
    require(original.returncode == 0, f"El original falló: {original.stderr!r}")
    require(translated.returncode == 0, f"La traducción falló: {translated.stderr!r}\n{python}")
    if case.expected is not None:
        expected = case.expected.encode("utf-8")
        require(original.stdout.replace(b"\r\n", b"\n") == expected,
                f"Salida documentada {expected!r}; original {original.stdout!r}")
    require(original.stdout == translated.stdout,
            f"C++: {original.stdout[:450]!r}\nPython: {translated.stdout[:450]!r}\n"
            f"Traducción:\n{python[:2200]}")


def audit(translator, compiler, reference):
    baseline = {}
    examples = [*PDF_EXAMPLES, *CUSTOM_EXAMPLES, *generated_examples()]
    with tempfile.TemporaryDirectory(prefix="cpp2py-tests-") as temp:
        work = Path(temp)
        for case in examples:
            try:
                result = run([translator], source=case.source.encode("utf-8"))
                python = decode_cpp2py(result)
                require(result.returncode == 0 and not result.stderr,
                        f"No se generó Python válido: {python} {result.stderr!r}")
                verify_shape(python)
                for fragment in case.fragments:
                    require(fragment in python, f"Falta el fragmento {fragment!r}")
                if reference is None:
                    compare_executions(case, python, compiler, work)
                else:
                    require(python == reference[case.name], "La traducción difiere de la verificada en Linux")
                baseline[case.name] = python
                print(f"OK  {case.name}")
            except Exception as error:
                raise AssertionError(f"{case.name}\n{error}") from error

        for case in INVALID_PROGRAMS:
            result = run([translator], source=case.source.encode("utf-8"))
            error = decode_cpp2py(result)
            prefix = f"error {case.category} (línea {case.line}): "
            require(result.returncode == 1 and not result.stderr and error.startswith(prefix)
                    and len(error.splitlines()) == 1 and case.detail in error,
                    f"{case.name}: se esperaba un solo diagnóstico {prefix!r} con {case.detail!r}; "
                    f"código {result.returncode}, salida {error!r}, stderr {result.stderr!r}")
            if reference is not None:
                require(error == reference[case.name], f"{case.name}: diagnóstico distinto al de Linux")
            baseline[case.name] = error

    checked = "equivalencia de ejecución" if reference is None else "coincidencia con la ejecución de Linux"
    print(f"{len(examples)} programas válidos ({checked}) + {len(INVALID_PROGRAMS)} errores verificados.")
    return baseline


def main():
    parser = argparse.ArgumentParser(description="Prueba la interfaz estándar de cpp2py.")
    parser.add_argument("translator", type=Path)
    parser.add_argument("--compiler", default=os.environ.get("CXX", "g++"))
    snapshot = parser.add_mutually_exclusive_group()
    snapshot.add_argument("--save-baseline", type=Path)
    snapshot.add_argument("--compare-baseline", type=Path)
    args = parser.parse_args()

    reference = None
    if args.compare_baseline:
        reference = json.loads(args.compare_baseline.read_text(encoding="utf-8"))
    results = audit(args.translator.resolve(strict=True), shlex.split(args.compiler), reference)
    if args.save_baseline:
        args.save_baseline.write_text(json.dumps(results, ensure_ascii=False, indent=2), encoding="utf-8")


if __name__ == "__main__":
    main()
