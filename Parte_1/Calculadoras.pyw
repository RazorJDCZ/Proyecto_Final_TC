import os
import queue
import subprocess
import threading
import tkinter as tk
from pathlib import Path


HERE = Path(__file__).resolve().parent
MODES = {
    "Binaria": ("calc_bin", "Dígitos 0 y 1", "((101+10)*11)-111", "01"),
    "Romana": ("calc_rom", "Numerales de I a MMMCMXCIX", "II + III!", "IVXLCDM"),
}

BACKGROUND = "#F1F5F4"
SURFACE = "#FFFFFF"
INK = "#142E2D"
MUTED = "#435E5C"
ACCENT = "#095B52"
PRESSED = "#074740"
KEY = "#E9F1F0"
BORDER = "#C1D3D0"
ERROR = "#8C2B23"
FONT = "Segoe UI" if os.name == "nt" else "TkDefaultFont"
MONO = "Consolas" if os.name == "nt" else "TkFixedFont"


def run_calculator(mode, expression):
    executable_name = MODES[mode][0]
    executable = HERE / executable_name
    flags = 0
    if os.name == "nt":
        executable = HERE / "build" / "windows" / f"{executable_name}.exe"
        flags = subprocess.CREATE_NO_WINDOW

    try:
        result = subprocess.run(
            [str(executable)], input=f"{expression}\n", encoding="utf-8",
            capture_output=True, timeout=6, creationflags=flags,
        )
    except FileNotFoundError:
        return "Falta el ejecutable. Consulta la sección de compilación del README.", True
    except subprocess.TimeoutExpired:
        return "El cálculo superó los 6 segundos. Prueba con una expresión más pequeña.", True
    except (OSError, UnicodeError):
        return "No se pudo leer la respuesta de la calculadora.", True

    lines = result.stdout.splitlines()
    if result.returncode != 0 or len(lines) != 1:
        return "La calculadora terminó sin un resultado válido.", True
    return lines[0], lines[0].startswith("error ")


class CalculatorWindow:
    def __init__(self, root):
        self.root = root
        self.mode = "Binaria"
        self.expression = tk.StringVar(master=root)
        self.description = tk.StringVar(master=root)
        self.answers = queue.SimpleQueue()
        self.result = ""
        self.busy = False

        root.title("Calculadoras")
        root.configure(bg=BACKGROUND)
        root.minsize(570, 575)
        root.geometry("660x615")

        body = tk.Frame(root, bg=BACKGROUND, padx=28, pady=20)
        body.pack(fill="both", expand=True)
        tk.Label(body, text="Calculadoras", bg=BACKGROUND, fg=INK,
                 font=(FONT, 26, "bold")).pack(anchor="w")

        mode_bar = tk.Frame(body, bg=BACKGROUND)
        mode_bar.pack(fill="x", pady=(12, 12))
        self.mode_buttons = {}
        for mode in MODES:
            button = self.button(mode_bar, mode, lambda name=mode: self.set_mode(name))
            button.pack(side="left", padx=(0, 6))
            self.mode_buttons[mode] = button
        tk.Label(mode_bar, textvariable=self.description, bg=BACKGROUND,
                 fg=MUTED, font=(FONT, 10)).pack(side="right")

        panel = tk.Frame(body, bg=SURFACE, padx=16, pady=12,
                         highlightthickness=1, highlightbackground=BORDER)
        panel.pack(fill="both", expand=True)
        header = tk.Frame(panel, bg=SURFACE)
        header.pack(fill="x")
        self.label(header, "Expresión").pack(side="left")
        self.button(header, "Usar ejemplo", self.use_example).pack(side="right")

        self.entry = tk.Entry(panel, textvariable=self.expression, bg=BACKGROUND, fg=INK,
                              insertbackground=INK, relief="flat", font=(MONO, 17),
                              highlightthickness=1, highlightbackground=BORDER,
                              highlightcolor=ACCENT)
        self.entry.pack(fill="x", pady=(7, 10), ipady=8)

        self.keypad = tk.Frame(panel, bg=SURFACE)
        self.keypad.pack(fill="x")
        for column in range(5):
            self.keypad.columnconfigure(column, weight=1, uniform="key")

        actions = tk.Frame(panel, bg=SURFACE)
        actions.pack(fill="x", pady=(8, 10))
        self.calculate_button = self.button(actions, "Calcular", self.calculate, primary=True)
        self.calculate_button.pack(side="left", fill="x", expand=True)
        self.button(actions, "Limpiar", self.clear).pack(side="right", padx=(8, 0))

        output_header = tk.Frame(panel, bg=SURFACE)
        output_header.pack(fill="x")
        self.label(output_header, "Resultado").pack(side="left")
        self.copy_button = self.button(output_header, "Copiar", self.copy)
        self.copy_button.pack(side="right")

        output = tk.Frame(panel, bg=BACKGROUND, highlightthickness=1,
                          highlightbackground=BORDER)
        output.pack(fill="both", expand=True, pady=(6, 0))
        self.output = tk.Text(output, bg=BACKGROUND, fg=INK, font=(MONO, 13),
                              relief="flat", height=3, width=1, wrap="char", padx=10, pady=8)
        scrollbar = tk.Scrollbar(output, command=self.output.yview)
        self.output.configure(yscrollcommand=scrollbar.set)
        scrollbar.pack(side="right", fill="y")
        self.output.pack(side="left", fill="both", expand=True)

        root.bind("<Return>", self.calculate)
        root.bind("<Escape>", self.clear)
        self.set_mode("Binaria")
        self.use_example()

    @staticmethod
    def label(parent, text):
        return tk.Label(parent, text=text, bg=SURFACE, fg=INK, font=(FONT, 11, "bold"))

    @staticmethod
    def button(parent, text, command, primary=False):
        return tk.Button(
            parent, text=text, command=command, relief="flat", borderwidth=0, padx=13, pady=5,
            bg=ACCENT if primary else KEY, fg=SURFACE if primary else INK,
            activebackground=PRESSED if primary else BORDER,
            activeforeground=SURFACE if primary else INK, disabledforeground=MUTED,
            highlightthickness=1, highlightcolor=ACCENT, font=(FONT, 11),
        )

    def set_mode(self, mode):
        if self.mode != mode:
            self.expression.set("")
        self.mode = mode
        self.description.set(MODES[mode][1])
        for name, button in self.mode_buttons.items():
            button.configure(bg=ACCENT if name == mode else KEY,
                             fg=SURFACE if name == mode else INK)
        for button in self.keypad.winfo_children():
            button.destroy()
        keys = [(character, character) for character in MODES[mode][3]]
        keys += [
            ("+", "+"), ("−", "-"), ("×", "*"), ("÷", "/"),
            ("(", "("), (")", ")"), ("!", "!"),
        ]
        for index, (label, symbol) in enumerate(keys):
            key = self.button(self.keypad, label, lambda char=symbol: self.insert(char))
            key.grid(row=index // 5, column=index % 5, sticky="ew", padx=2, pady=2)
        self.show_result()
        self.entry.focus_set()

    def insert(self, symbol):
        if self.entry.selection_present():
            self.entry.delete("sel.first", "sel.last")
        self.entry.insert("insert", symbol)
        self.entry.focus_set()

    def use_example(self):
        self.expression.set(MODES[self.mode][2])
        self.entry.icursor("end")
        self.entry.focus_set()
        self.show_result()

    def clear(self, _event=None):
        self.expression.set("")
        self.show_result()
        self.entry.focus_set()

    def show_result(self, text="", is_error=False, in_progress=False):
        self.result = text if not is_error and not in_progress else ""
        self.output.configure(state="normal", fg=ERROR if is_error else INK)
        self.output.delete("1.0", "end")
        self.output.insert("1.0", text)
        self.output.configure(state="disabled")
        self.copy_button.configure(state="normal" if self.result else "disabled", text="Copiar")

    def copy(self):
        self.root.clipboard_clear()
        self.root.clipboard_append(self.result)
        self.copy_button.configure(text="Copiado")

    def calculate(self, _event=None):
        if self.busy:
            return
        expression = self.expression.get()
        if not expression.strip() or "\n" in expression or "\r" in expression:
            self.show_result("Escribe una expresión en una sola línea.", is_error=True)
            return
        mode = self.mode
        self.busy = True
        self.calculate_button.configure(state="disabled")
        self.show_result("Calculando…", in_progress=True)

        def worker():
            self.answers.put(run_calculator(mode, expression))

        threading.Thread(target=worker, daemon=True).start()
        self.root.after(20, self.receive_result, mode, expression)

    def receive_result(self, mode, expression):
        try:
            text, is_error = self.answers.get_nowait()
        except queue.Empty:
            self.root.after(20, self.receive_result, mode, expression)
            return
        self.busy = False
        self.calculate_button.configure(state="normal")
        if self.mode == mode and self.expression.get() == expression:
            self.show_result(text, is_error)
        else:
            self.show_result()


if __name__ == "__main__":
    app = tk.Tk()
    CalculatorWindow(app)
    app.mainloop()
