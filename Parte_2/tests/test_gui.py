import argparse
import ast
import runpy
import time
import tkinter as tk
from pathlib import Path


HERE = Path(__file__).resolve().parents[1]


def wait_for_translation(root, app):
    deadline = time.monotonic() + 12
    while app.busy and time.monotonic() < deadline:
        root.update()
        time.sleep(0.02)
    assert not app.busy, "La ventana no recibió la respuesta"
    root.update()


def screenshot(root, folder, name):
    from PIL import ImageGrab

    folder.mkdir(parents=True, exist_ok=True)
    root.attributes("-topmost", True)
    try:
        root.update()
        # Esperar a que la animación de apertura deje de mezclar el fondo.
        time.sleep(0.3)
        root.update()
        x, y = root.winfo_rootx(), root.winfo_rooty()
        bounds = (x, y, x + root.winfo_width(), y + root.winfo_height())
        ImageGrab.grab(bbox=bounds).save(folder / name)
    finally:
        root.attributes("-topmost", False)


def main():
    parser = argparse.ArgumentParser(description="Prueba la ventana con su ejecutable real.")
    parser.add_argument("--screenshots", type=Path)
    args = parser.parse_args()
    namespace = runpy.run_path(str(HERE / "Traductor.pyw"))
    root = tk.Tk()
    app = namespace["TranslatorWindow"](root)
    root.geometry("1080x675+65+60")
    root.update()
    root.lift()
    root.focus_force()
    try:
        assert app.source.value() == namespace["EXAMPLE"]
        app.translate_button.invoke()
        wait_for_translation(root, app)
        first = app.target.value()
        ast.parse(first)
        assert "from math import factorial" in first and "print(total)" in first
        assert app.target.text.cget("state") == "disabled"
        assert len(app.source.gutter.find_all()) >= 8 and len(app.target.gutter.find_all()) >= 4
        app.copy_button.invoke()
        assert root.clipboard_get() == first
        if args.screenshots:
            screenshot(root, args.screenshots, "traduccion.png")

        root.geometry("740x525+65+60")
        invalid_input = "int main() {\n    cout << dato << endl;\n    return 0;\n}\n"
        app.source.set(invalid_input)
        root.update()
        app.source.text.focus_force()
        app.source.text.event_generate("<Control-Return>")
        wait_for_translation(root, app)
        assert app.source.value() == invalid_input, "El atajo cambió el código fuente"
        assert "error semántico (línea 2)" in app.status.cget("text"), app.status.cget("text")
        assert str(app.source.text.tag_ranges("error_line")[0]) == "2.0"
        assert app.target.value() == "" and app.copy_button.cget("state") == "disabled"
        assert app.source.text.winfo_height() > 275 and app.target.text.winfo_height() > 275
        if args.screenshots:
            screenshot(root, args.screenshots, "diagnostico.png")

        app.clear()
        assert app.source.value() == "" and app.target.value() == ""
        app.translate_button.invoke()
        assert "Escribe o pega" in app.status.cget("text")
        app.load_example()
        app.translate_button.invoke()
        wait_for_translation(root, app)
        assert app.target.value() == first
        print("Ventana verificada: edición, Traducir, Ctrl+Enter, copia, diagnóstico, limpieza y recuperación.")
    finally:
        root.destroy()


if __name__ == "__main__":
    main()
