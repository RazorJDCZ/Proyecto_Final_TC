import os
import queue
import re
import subprocess
import threading
import tkinter as tk
import tkinter.font as tkfont
from dataclasses import dataclass
from pathlib import Path


@dataclass(frozen=True)
class Profile:
    directory: Path
    binary: str
    source: str
    target: str
    example: str


BACKGROUND = "#F1F5F4"
SURFACE = "#FFFFFF"
INK = "#142E2D"
MUTED = "#46605E"
ACCENT = "#095B52"
BUTTON = "#E3EDEB"
BORDER = "#B8CDCA"
ERROR = "#8C2B23"
FONT = "Segoe UI" if os.name == "nt" else "TkDefaultFont"
MONO = "Consolas" if os.name == "nt" else "TkFixedFont"


def run_translator(profile, source):
    executable = profile.directory / profile.binary
    flags = 0
    if os.name == "nt":
        executable = profile.directory / "build" / "windows" / f"{profile.binary}.exe"
        flags = subprocess.CREATE_NO_WINDOW
    try:
        result = subprocess.run(
            [str(executable)], input=source, encoding="utf-8",
            capture_output=True, timeout=10, creationflags=flags,
        )
    except FileNotFoundError:
        return False, f"Falta el ejecutable {profile.binary}. Consulta el README."
    except subprocess.TimeoutExpired:
        return False, "La traducción tardó más de 10 segundos."
    except (OSError, UnicodeError):
        return False, "No se pudo iniciar el traductor o leer su respuesta."

    if result.returncode == 0 and result.stdout:
        return True, result.stdout
    message = result.stdout.strip() if result.returncode == 1 else result.stderr.strip()
    return False, message or "El traductor terminó sin producir una respuesta."


class Editor:
    def __init__(self, parent, title, editable=False, python_input=False):
        self.redraw_id = None
        self.editable = editable
        self.python_input = python_input
        self.frame = tk.Frame(parent, bg=SURFACE, highlightbackground=BORDER, highlightthickness=1)
        self.frame.grid_columnconfigure(1, weight=1)
        self.frame.grid_rowconfigure(1, weight=1)
        tk.Label(
            self.frame, text=title, bg=SURFACE, fg=INK, font=(FONT, 12, "bold"),
            anchor="w", padx=12, pady=9,
        ).grid(row=0, column=0, columnspan=3, sticky="ew")

        self.gutter = tk.Canvas(self.frame, width=43, bg=BACKGROUND, highlightthickness=0)
        self.gutter.grid(row=1, column=0, sticky="ns")
        self.text = tk.Text(
            self.frame, width=1, height=1, font=(MONO, 12), undo=editable, wrap="none",
            relief="flat", padx=8, pady=7, bg=SURFACE, fg=INK, insertbackground=INK,
            selectbackground=ACCENT, selectforeground=SURFACE,
        )
        if python_input:
            tab_width = tkfont.Font(root=self.text, font=(MONO, 12)).measure(" " * 8)
            self.text.configure(tabs=(tab_width,))
        self.text.grid(row=1, column=1, sticky="nsew")
        self.vertical = tk.Scrollbar(self.frame, command=self.text.yview)
        self.vertical.grid(row=1, column=2, sticky="ns")
        horizontal = tk.Scrollbar(self.frame, orient="horizontal", command=self.text.xview)
        horizontal.grid(row=2, column=1, sticky="ew")
        self.text.configure(xscrollcommand=horizontal.set, yscrollcommand=self.update_vertical)
        self.text.tag_configure("error_line", background="#FAE4E1")
        self.text.bind("<Configure>", self.schedule_redraw)
        self.text.bind("<<Modified>>", self.text_modified)
        if editable:
            self.text.bind("<Tab>", self.insert_indent)
        else:
            self.text.configure(state="disabled")

    def value(self):
        return self.text.get("1.0", "end-1c")

    def set(self, content):
        self.text.configure(state="normal")
        self.text.delete("1.0", "end")
        self.text.insert("1.0", content)
        self.text.mark_set("insert", "1.0")
        self.text.see("1.0")
        if not self.editable:
            self.text.configure(state="disabled")
        self.schedule_redraw()

    def insert_indent(self, _event):
        indent = "    "
        if self.python_input:
            prefix = self.text.get("insert linestart", "insert")
            if not prefix.strip():
                if "\t" in prefix:
                    indent = "\t"
                elif not prefix:
                    for line in self.value().split("\n"):
                        leading = line[:len(line) - len(line.lstrip(" \t"))]
                        if leading and line.strip() and not line.lstrip().startswith("#"):
                            indent = "\t" if "\t" in leading else "    "
                            break
        self.text.insert("insert", indent)
        return "break"

    def text_modified(self, _event):
        if self.text.edit_modified():
            self.text.edit_modified(False)
            self.text.tag_remove("error_line", "1.0", "end")
            self.schedule_redraw()

    def update_vertical(self, first, last):
        self.vertical.set(first, last)
        self.schedule_redraw()

    def schedule_redraw(self, _event=None):
        if self.redraw_id is None:
            self.redraw_id = self.text.after_idle(self.redraw_numbers)

    def redraw_numbers(self):
        self.redraw_id = None
        self.gutter.delete("all")
        cursor = self.text.index("@0,0 linestart")
        while True:
            visible = self.text.dlineinfo(cursor)
            if visible is None:
                break
            _, y, _, height, _ = visible
            self.gutter.create_text(
                34, y + height // 2, anchor="e", fill=MUTED, font=(MONO, 10),
                text=cursor.split(".")[0],
            )
            if self.text.compare(cursor, ">=", "end-1c linestart"):
                break
            cursor = self.text.index(f"{cursor} + 1 line")

    def mark_line(self, line):
        start = f"{line}.0"
        self.text.tag_add("error_line", start, f"{start} + 1 line")
        self.text.mark_set("insert", start)
        self.text.see(start)
        self.text.focus_set()


class TranslatorWindow:
    def __init__(self, root, profile):
        self.root = root
        self.profile = profile
        self.results = queue.SimpleQueue()
        self.busy = False
        self.translated = ""

        root.title(f"Traductor {profile.source} → {profile.target}")
        root.configure(bg=BACKGROUND)
        root.geometry("1080x675")
        root.minsize(740, 525)

        body = tk.Frame(root, bg=BACKGROUND, padx=22, pady=16)
        body.pack(fill="both", expand=True)
        tk.Label(body, text=f"{profile.source} → {profile.target}", bg=BACKGROUND, fg=INK,
                 font=(FONT, 26, "bold")).pack(anchor="w")

        toolbar = tk.Frame(body, bg=BACKGROUND)
        toolbar.pack(fill="x", pady=(11, 12))
        self.translate_button = self.button(toolbar, "Traducir", self.translate, primary=True)
        self.translate_button.pack(side="left")
        self.button(toolbar, "Usar ejemplo", self.load_example).pack(side="left", padx=(8, 0))
        self.button(toolbar, "Limpiar", self.clear).pack(side="left", padx=(8, 0))
        self.copy_button = self.button(toolbar, f"Copiar {self.profile.target}", self.copy)
        self.copy_button.pack(side="right")

        panes = tk.Frame(body, bg=BACKGROUND)
        panes.pack(fill="both", expand=True)
        panes.grid_columnconfigure(0, weight=1, uniform="editors")
        panes.grid_columnconfigure(1, weight=1, uniform="editors")
        panes.grid_rowconfigure(0, weight=1)
        self.source = Editor(panes, f"Código {profile.source}", editable=True,
                             python_input=profile.source == "Python")
        self.source.frame.grid(row=0, column=0, sticky="nsew", padx=(0, 6))
        self.target = Editor(panes, f"{profile.target} generado")
        self.target.frame.grid(row=0, column=1, sticky="nsew", padx=(6, 0))

        self.status = tk.Label(
            body, bg=BACKGROUND, fg=MUTED, font=(FONT, 11), anchor="w", justify="left",
        )
        self.status.pack(fill="x", pady=(10, 0))
        self.status.bind("<Configure>", lambda event: self.status.configure(wraplength=event.width))
        self.source.text.bind("<Control-Return>", self.translate)
        root.bind("<Control-Return>", self.translate)
        self.load_example()

    @staticmethod
    def button(parent, text, command, primary=False):
        return tk.Button(
            parent, text=text, command=command, relief="flat", borderwidth=0, padx=14, pady=6,
            bg=ACCENT if primary else BUTTON, fg=SURFACE if primary else INK,
            activebackground="#074740" if primary else BORDER,
            activeforeground=SURFACE if primary else INK, disabledforeground=MUTED,
            highlightthickness=1, highlightcolor=ACCENT, font=(FONT, 11),
        )

    def show_status(self, message, error=False):
        self.status.configure(text=message, fg=ERROR if error else MUTED)

    def show_translation(self, text=""):
        self.translated = text
        self.target.set(text)
        self.copy_button.configure(state="normal" if text else "disabled", text=f"Copiar {self.profile.target}")

    def load_example(self):
        self.source.set(self.profile.example)
        self.source.text.focus_set()
        self.show_translation()
        self.show_status("Ctrl+Enter para traducir.")

    def clear(self):
        self.source.set("")
        self.source.text.focus_set()
        self.show_translation()
        self.show_status(f"Escribe o pega un programa {self.profile.source}.")

    def copy(self):
        self.root.clipboard_clear()
        self.root.clipboard_append(self.translated)
        self.show_status(f"{self.profile.target} copiado.")

    def translate(self, _event=None):
        if self.busy:
            return "break"
        self.source.text.tag_remove("error_line", "1.0", "end")
        self.show_translation()
        source = self.source.value()
        if not source.strip():
            self.show_status(f"Escribe o pega un programa {self.profile.source}.", error=True)
            return "break"

        self.busy = True
        self.translate_button.configure(state="disabled")
        self.show_status("Traduciendo…")

        def worker():
            self.results.put(run_translator(self.profile, source))

        threading.Thread(target=worker, daemon=True).start()
        self.root.after(20, self.receive, source)
        return "break"

    def receive(self, source):
        try:
            succeeded, text = self.results.get_nowait()
        except queue.Empty:
            self.root.after(20, self.receive, source)
            return

        self.busy = False
        self.translate_button.configure(state="normal")
        if self.source.value() != source:
            self.show_status("El código cambió. Vuelve a pulsar Traducir.")
        elif succeeded:
            self.show_translation(text)
            self.show_status("Traducción completada.")
        else:
            self.show_status(text, error=True)
            if match := re.search(r"\(línea (\d+)\)", text):
                self.source.mark_line(int(match.group(1)))

