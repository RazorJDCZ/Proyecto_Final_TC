import sys
import tkinter as tk
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))
from interfaz_traductores import Profile, TranslatorWindow as SharedWindow


EXAMPLE = 'from math import factorial\n\nn = 1\ntotal = 0\nwhile n <= 5:\n    total = total + factorial(n)\n    n = n + 1\n\nprint(total)\n'
PROFILE = Profile(HERE, "py2cpp", "Python", "C++", EXAMPLE)


class TranslatorWindow(SharedWindow):
    def __init__(self, root):
        super().__init__(root, PROFILE)


if __name__ == "__main__":
    root = tk.Tk()
    TranslatorWindow(root)
    root.mainloop()
