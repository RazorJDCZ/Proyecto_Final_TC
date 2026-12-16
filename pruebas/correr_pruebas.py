#!/usr/bin/env python3
"""Batería de pruebas del proyecto (la corre `make test` desde la raíz).

1. Calculadoras: cada archivo de pruebas/calculadoras/*.txt se pasa por la
   calculadora y la salida se compara con su .esperado.
2. Programas C++ válidos (pruebas/cpp/*.cpp): se compila y ejecuta el original,
   se traduce con cpp2py y se ejecuta con python3, y luego se hace la ida y
   vuelta C++ -> Python -> C++. Las tres salidas deben coincidir.
3. Programas Python válidos (pruebas/python/*.py): se ejecuta el original, se
   traduce con py2cpp, se compila y se ejecuta. Las salidas deben coincidir.
4. Programas con errores (pruebas/*/errores/): la primera línea dice qué error
   se espera, por ejemplo "// ERROR: semántico 7". El traductor debe imprimir
   "error semántico en línea 7: ..." en lugar de una traducción.

Las traducciones y salidas quedan en pruebas/salidas/ para revisarlas.
"""
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

RAIZ = Path(__file__).resolve().parent.parent
PRUEBAS = RAIZ / "pruebas"
SALIDAS = PRUEBAS / "salidas"


def correr(comando, entrada=None):
    try:
        r = subprocess.run(comando, input=entrada, capture_output=True, text=True, timeout=30)
    except subprocess.TimeoutExpired:
        return -1, "<<tiempo agotado>>"
    return r.returncode, r.stdout + r.stderr


def compilar_y_ejecutar(fuente, ejecutable):
    codigo, salida = correr(["g++", "-std=c++17", "-I", str(RAIZ), str(fuente), "-o", str(ejecutable)])
    if codigo != 0:
        return f"<<no compila>>\n{salida}"
    return correr([str(ejecutable)])[1]


def misma_salida(a, b, estricta=False):
    """Iguales línea por línea; dos números reales pueden diferir en el formato.

    estricta=False (programas C++ originales): se comparan con 6 cifras
    significativas, porque el propio cout del original solo imprime 6
    (123456.789 sale 123457), así que 0.333333 == 0.3333333333333333.
    estricta=True (programas Python originales): el criterio del enunciado,
    diferencia relativa menor que 1e-6 (3 == 3.0, pero 1.23457e+06 != 1234567.5).
    """
    la, lb = a.splitlines(), b.splitlines()
    if len(la) != len(lb):
        return False
    for x, y in zip(la, lb):
        if x == y:
            continue
        try:
            fx, fy = float(x), float(y)
        except ValueError:
            return False
        if estricta:
            if abs(fx - fy) > 1e-6 * max(abs(fx), abs(fy)):
                return False
        elif "%.6g" % fx != "%.6g" % fy:
            return False
    return True


def probar_calculadora(entrada):
    programa = "calc_bin" if entrada.stem.startswith("bin") else "calc_rom"
    esperado = entrada.with_suffix(".esperado").read_text(encoding="utf-8")
    salida = correr([str(RAIZ / programa)], entrada.read_text(encoding="utf-8"))[1]
    (SALIDAS / f"{entrada.stem}.salida").write_text(salida, encoding="utf-8")
    return salida == esperado, f"{programa} < {entrada.name}"


def probar_cpp(fuente):
    nombre = fuente.stem
    original = compilar_y_ejecutar(fuente, SALIDAS / f"{nombre}.orig")

    codigo, python = correr([str(RAIZ / "cpp2py")], fuente.read_text(encoding="utf-8"))
    (SALIDAS / f"{nombre}.py").write_text(python, encoding="utf-8")
    if codigo != 0:
        return False, f"{fuente.name}: cpp2py falló: {python.strip()}"
    traducida = correr([sys.executable, str(SALIDAS / f"{nombre}.py")])[1]

    codigo, vuelta = correr([str(RAIZ / "py2cpp")], python)
    (SALIDAS / f"{nombre}.vuelta.cpp").write_text(vuelta, encoding="utf-8")
    ida_y_vuelta = compilar_y_ejecutar(SALIDAS / f"{nombre}.vuelta.cpp", SALIDAS / f"{nombre}.vuelta")

    (SALIDAS / f"{nombre}.salida").write_text(original, encoding="utf-8")
    ok = misma_salida(original, traducida) and misma_salida(original, ida_y_vuelta)
    detalle = f"{fuente.name}: C++ -> Python -> C++"
    if not ok:
        detalle += f"\n  C++:\n{original}\n  Python:\n{traducida}\n  vuelta:\n{ida_y_vuelta}"
    return ok, detalle


def probar_python(fuente):
    nombre = fuente.stem
    original = correr([sys.executable, str(fuente)])[1]
    codigo, cpp = correr([str(RAIZ / "py2cpp")], fuente.read_text(encoding="utf-8"))
    (SALIDAS / f"{nombre}.cpp").write_text(cpp, encoding="utf-8")
    if codigo != 0:
        return False, f"{fuente.name}: py2cpp falló: {cpp.strip()}"
    traducida = compilar_y_ejecutar(SALIDAS / f"{nombre}.cpp", SALIDAS / f"{nombre}.bin")
    (SALIDAS / f"{nombre}.salida").write_text(original, encoding="utf-8")
    ok = misma_salida(original, traducida, estricta=True)
    detalle = f"{fuente.name}: Python -> C++"
    if not ok:
        detalle += f"\n  Python:\n{original}\n  C++:\n{traducida}"
    return ok, detalle


def probar_error(fuente):
    traductor = "cpp2py" if fuente.suffix == ".cpp" else "py2cpp"
    clase, linea = re.search(r"ERROR: (\S+) (\d+)", fuente.read_text(encoding="utf-8").splitlines()[0]).groups()
    codigo, salida = correr([str(RAIZ / traductor)], fuente.read_text(encoding="utf-8"))
    (SALIDAS / f"{fuente.stem}.salida").write_text(salida, encoding="utf-8")
    ok = codigo != 0 and salida.startswith(f"error {clase} en línea {linea}:")
    return ok, f"{fuente.name}: {salida.strip()}"


def main():
    SALIDAS.mkdir(exist_ok=True)
    grupos = [
        ("Calculadoras", probar_calculadora, sorted((PRUEBAS / "calculadoras").glob("*.txt"))),
        ("cpp2py (programas válidos)", probar_cpp, sorted((PRUEBAS / "cpp").glob("*.cpp"))),
        ("py2cpp (programas válidos)", probar_python, sorted((PRUEBAS / "python").glob("*.py"))),
        ("Errores léxicos, sintácticos y semánticos",
         probar_error, sorted((PRUEBAS / "cpp" / "errores").glob("*.cpp")) +
                       sorted((PRUEBAS / "python" / "errores").glob("*.py"))),
    ]
    total = fallos = 0
    with ThreadPoolExecutor(max_workers=8) as pool:
        for titulo, prueba, archivos in grupos:
            print(f"\n== {titulo}")
            for ok, detalle in pool.map(prueba, archivos):
                total += 1
                fallos += not ok
                print(("  OK    " if ok else "  FALLA ") + detalle)
    print(f"\n{total - fallos} de {total} pruebas pasaron.")
    sys.exit(1 if fallos else 0)


if __name__ == "__main__":
    main()
