#include <iostream>
#include "factorial.h"
using namespace std;

int main() {
    int a = 5;
    int b = 12;
    int c = -3;
    if (a > 0) {
        if (b > 10) {
            if (c > 0) {
                cout << "positivos" << endl;
            } else {
                cout << "c no es positivo" << endl;
            }
        } else {
            cout << "b chico" << endl;
        }
    } else if (a == 0) {
        cout << "a es cero" << endl;
    } else {
        if (b > 10) {
            cout << "a negativo, b grande" << endl;
        } else if (c < 0) {
            cout << "todos chicos" << endl;
        } else {
            cout << "otro" << endl;
        }
    }
    return 0;
}
