#!/usr/bin/env python3
"""Genera informe/informe.pdf a partir de informe/informe.md.

Las líneas "@@incluir ruta@@" se reemplazan por el contenido del archivo
(salidas reales de `make test`), así el informe muestra lo que de verdad
imprimen los programas. Antes de correrlo:

    make test | tee pruebas/salidas/make_test.txt
    printf '...' | TRAZA=1 ./cpp2py 2> pruebas/salidas/traza.txt

Requiere el paquete `markdown` (pip install markdown) y Chrome o Edge.
"""
import re
import shutil
import subprocess
import sys
from pathlib import Path

import markdown

AQUI = Path(__file__).resolve().parent
RAIZ = AQUI.parent

CSS = """
@page { size: A4; margin: 2cm 1.8cm; }
body { font-family: "Segoe UI", "Helvetica Neue", Arial, sans-serif; font-size: 10.5pt;
       line-height: 1.45; color: #1a1a1a; }
h1 { font-size: 20pt; margin: .4em 0; }
h2 { font-size: 15pt; border-bottom: 2px solid #8b1a1a; padding-bottom: 3px; margin-top: 1.6em;
     page-break-after: avoid; }
h3 { font-size: 12pt; margin-top: 1.2em; page-break-after: avoid; }
code { font-family: Consolas, "DejaVu Sans Mono", monospace; font-size: 9pt;
       background: #f3f3f3; padding: 0 3px; border-radius: 3px; }
pre { background: #f6f6f6; border: 1px solid #ddd; border-radius: 4px; padding: 8px 10px;
      overflow-x: hidden; white-space: pre-wrap; page-break-inside: avoid; }
pre code { background: none; padding: 0; font-size: 8.5pt; }
table { border-collapse: collapse; width: 100%; margin: .6em 0; font-size: 9.5pt;
        page-break-inside: avoid; }
th, td { border: 1px solid #ccc; padding: 4px 7px; vertical-align: top; text-align: left; }
th { background: #f0e6e6; }
hr { border: none; page-break-after: always; }
.portada { text-align: center; margin-top: 5cm; page-break-after: always; }
.portada h1 { font-size: 26pt; margin-top: 2cm; }
.portada h2 { border: none; font-weight: normal; }
.lado { display: flex; gap: 10px; }
.lado pre { flex: 1; margin: 0; }
.terminal pre { background: #1e1e1e; color: #e6e6e6; border-color: #111; }
.terminal pre code { color: #e6e6e6; }
"""


def incluir(texto):
    def reemplazo(m):
        return (RAIZ / m.group(1)).read_text(encoding="utf-8").rstrip("\n")
    return re.sub(r"@@incluir (.+?)@@", reemplazo, texto)


def buscar_navegador():
    candidatos = [
        r"C:\Program Files\Google\Chrome\Application\chrome.exe",
        r"C:\Program Files (x86)\Microsoft\Edge\Application\msedge.exe",
        "google-chrome", "chromium", "chromium-browser",
    ]
    for c in candidatos:
        if Path(c).exists() or shutil.which(c):
            return c
    sys.exit("No se encontró Chrome ni Edge para imprimir el PDF.")


def main():
    fuente = incluir((AQUI / "informe.md").read_text(encoding="utf-8"))
    cuerpo = markdown.markdown(fuente, extensions=["tables", "fenced_code", "md_in_html"])
    html = f"<!DOCTYPE html><html lang='es'><head><meta charset='utf-8'><style>{CSS}</style></head><body>{cuerpo}</body></html>"
    pagina = AQUI / "informe.html"
    pagina.write_text(html, encoding="utf-8")
    pdf = AQUI / "informe.pdf"
    subprocess.run([buscar_navegador(), "--headless=new", "--disable-gpu", "--no-pdf-header-footer",
                    f"--print-to-pdf={pdf}", pagina.as_uri()], check=True, capture_output=True)
    pagina.unlink()
    print(f"Generado {pdf}")


if __name__ == "__main__":
    main()
