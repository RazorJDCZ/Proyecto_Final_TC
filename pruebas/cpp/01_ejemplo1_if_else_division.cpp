#include <iostream>
#include "factorial.h"
using namespace std;

int main() {
    int a = 17;
    int b = 5;
    int q = a / b;
    double r = a / 2.0;
    if (q > 2) {
        if (a - q * b == 2) {
            cout << "resto 2" << endl;
        } else {
            cout << "otro resto" << endl;
        }
    } else {
        cout << "cociente pequeño" << endl;
    }
    cout << q << endl;
    cout << r << endl;
    return 0;
}
