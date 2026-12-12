import sys
import tkinter as tk
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))
from interfaz_traductores import Profile, TranslatorWindow as SharedWindow


EXAMPLE = '''#include <iostream>
#include "factorial.h"
using namespace std;

int main() {
    int n = 1;
    int total = 0;
    while (n <= 5) {
        total = total + factorial(n);
        n = n + 1;
    }
    cout << total << endl;
    return 0;
}
'''
PROFILE = Profile(HERE, "cpp2py", "C++", "Python", EXAMPLE)


class TranslatorWindow(SharedWindow):
    def __init__(self, root):
        super().__init__(root, PROFILE)


if __name__ == "__main__":
    root = tk.Tk()
    TranslatorWindow(root)
    root.mainloop()
