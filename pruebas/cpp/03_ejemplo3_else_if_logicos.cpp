#include <iostream>
#include "factorial.h"
using namespace std;

int main() {
    int nota = 83;
    double bono = 1.5;
    bool aprueba = nota >= 70 && !(nota > 100);
    if (nota >= 90) {
        cout << "A" << endl;
    } else if (nota >= 80) {
        if (nota + bono >= 84.5) {
            cout << "A-" << endl;
        } else {
            cout << "B+" << endl;
        }
    } else {
        cout << "C" << endl;
    }
    if (aprueba) {
        cout << "aprobado" << endl;
    }
    return 0;
}
