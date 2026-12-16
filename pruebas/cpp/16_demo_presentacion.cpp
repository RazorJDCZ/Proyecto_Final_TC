#include <iostream>
#include "factorial.h"
using namespace std;

// Programa de la demo: if-else anidados, while y factorial.
int main() {
    int n = 1;
    int suma = 0;
    double promedio;
    while (n <= 5) {
        if (n == 2 || n == 4) {
            if (factorial(n) > 10) {
                cout << "par grande" << endl;
            } else {
                cout << "par" << endl;
            }
        } else {
            cout << "impar" << endl;
        }
        suma = suma + factorial(n);
        n = n + 1;
    }
    promedio = suma / 5.0;
    cout << suma << endl;
    cout << promedio << endl;
    return 0;
}
