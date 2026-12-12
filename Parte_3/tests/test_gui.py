import argparse
import runpy
import tkinter as tk
from pathlib import Path


HERE = Path(__file__).resolve().parents[1]


def main():
    parser = argparse.ArgumentParser(description="Prueba la ventana Python → C++ con el ejecutable real.")
    parser.add_argument("--screenshots", type=Path)
    args = parser.parse_args()
    support = runpy.run_path(str(HERE.parent / "Parte_2" / "tests" / "test_gui.py"))
    wait = support["wait_for_translation"]
    screenshot = support["screenshot"]
    namespace = runpy.run_path(str(HERE / "Traductor.pyw"))
    root = tk.Tk()
    app = namespace["TranslatorWindow"](root)
    root.geometry("1080x675+65+60")
    root.update()
    root.lift()
    root.focus_force()
    try:
        app.translate_button.invoke()
        wait(root, app)
        assert "while (" in app.target.value() and "factorial(n)" in app.target.value()
        assert "int main() {" in app.target.value() and app.target.text.cget("state") == "disabled"
        if args.screenshots:
            screenshot(root, args.screenshots, "traduccion.png")
        tabbed = "if True:\n\tif True:\n\t\tprint(2)\n\tprint(3)\n"
        app.source.set(tabbed)
        root.update()
        app.source.text.focus_force()
        app.source.text.event_generate("<Control-Return>")
        wait(root, app)
        cpp = app.target.value()
        assert app.source.value() == tabbed
        assert "cout << (2LL)" in cpp and "cout << (3LL)" in cpp
        app.copy_button.invoke()
        assert root.clipboard_get() == cpp
        assert len(app.source.gutter.find_all()) >= 4

        root.geometry("740x525+65+60")
        conflicting = "if True:\n\tprint(1)\n        print(2)\n"
        app.source.set(conflicting)
        app.translate_button.invoke()
        wait(root, app)
        assert app.source.value() == conflicting
        assert "error de sangría (línea 3)" in app.status.cget("text"), app.status.cget("text")
        assert str(app.source.text.tag_ranges("error_line")[0]) == "3.0"
        assert not app.target.value() and app.copy_button.cget("state") == "disabled"
        assert app.source.text.winfo_height() > 260 and app.target.text.winfo_height() > 260
        if args.screenshots:
            screenshot(root, args.screenshots, "diagnostico_tabs.png")

        app.source.set("if True:\n\tprint(1)\n")
        root.update()
        app.source.text.mark_set("insert", "3.0")
        app.source.text.focus_force()
        app.source.text.event_generate("<Tab>")
        root.update()
        assert app.source.value().endswith("\n\t")
        app.clear()
        assert not app.source.value() and not app.target.value()
        app.load_example()
        app.translate_button.invoke()
        wait(root, app)
        assert "return 0;" in app.target.value()
        print("Ventana verificada: ambos paneles, tabs, botón, atajo, copia, resaltado y recuperación.")
    finally:
        root.destroy()


if __name__ == "__main__":
    main()
