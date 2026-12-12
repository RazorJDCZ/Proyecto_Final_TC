import argparse
import runpy
import shlex
import tempfile
from pathlib import Path

from test_py2cpp import ROOT, compare, run_cpp, run_python, translate, valid_programs


def extra_cpp(program, example):
    return [
        example("C++ con tabs, booleanos y segundo cierre", program("""
            int i = 1;
    \t\twhile (i < 3) {
    \t\t\tif (i == 1)
    \t\t\t\tcout << true << endl;
    \t\t\telse
    \t\t\t\tcout << false << endl;
    \t\t\ti = i + 1;
    \t\t}
            cout << i << endl;
        """)),
        example("C++ con alcance, float de salida y cocientes negativos", program("""
            int z;
            if (true) { z = -9; }
            int d = 2;
            cout << z / d << endl;
            {
                double cociente = z / 4.0;
                cout << cociente << endl;
            }
        """)),
        example("C++ con strings que parecen números y reales de alta precisión", program("""
            cout << "1.23456789" << endl;
            cout << 1.23456789 << endl;
            cout << ("comillas: \\\"") << endl;
            cout << -0.0 << endl;
            cout << (!2 == 3) << endl;
            cout << (!(2 == 3)) << endl;
        """)),
        example("C++ con tres niveles de else y factorial anidado", program("""
            int x = 3;
            if (x > 0)
                if (x >= 3)
                    if (x < 5)
                        cout << factorial(x) << endl;
                    else
                        cout << "A" << endl;
                else
                    cout << "B" << endl;
            else
                cout << "C" << endl;
        """)),
    ]


def main():
    parser = argparse.ArgumentParser(description="Verifica ida y vuelta con las dos interfaces de terminal.")
    parser.add_argument("cpp2py", type=Path)
    parser.add_argument("py2cpp", type=Path)
    parser.add_argument("--compiler", default="g++")
    args = parser.parse_args()
    cpp2py = args.cpp2py.resolve(strict=True)
    py2cpp = args.py2cpp.resolve(strict=True)
    compiler = shlex.split(args.compiler)
    part2 = runpy.run_path(str(ROOT.parent / "Parte_2" / "tests" / "cases.py"))
    cpp_cases = [*part2["PDF_EXAMPLES"], *part2["CUSTOM_EXAMPLES"], *part2["generated_examples"](),
                 *extra_cpp(part2["program"], part2["Example"])]
    python_cases = valid_programs()

    with tempfile.TemporaryDirectory(prefix="traductores-integracion-") as temp:
        directory = Path(temp)
        for case in cpp_cases:
            original = run_cpp(case.source, directory, compiler)
            python = translate(cpp2py, case.source)
            compare(run_python(python, directory), original, context=case.name)
            final_cpp = translate(py2cpp, python)
            compare(run_cpp(final_cpp, directory, compiler), original, context=case.name)
            print(f"C++ → Python → C++  {case.name}")

        for case in python_cases:
            original = run_python(case.source, directory)
            cpp = translate(py2cpp, case.source)
            compare(run_cpp(cpp, directory, compiler), original, case.floats, case.name)
            final_python = translate(cpp2py, cpp)
            compare(run_python(final_python, directory), original, case.floats, case.name)
            print(f"Python → C++ → Python  {case.name}")

    print(f"{len(cpp_cases)} vueltas desde C++ y {len(python_cases)} desde Python verificadas.")


if __name__ == "__main__":
    main()
