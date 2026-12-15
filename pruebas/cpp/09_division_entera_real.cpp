#include <iostream>
#include "factorial.h"
using namespace std;

int main() {
    int a = -7;
    int b = 2;
    cout << a / b << endl;
    cout << 7 / -2 << endl;
    cout << -8 / 2 << endl;
    cout << a / -b << endl;
    cout << 17 / 5 << endl;
    double x = 7;
    cout << x / 2 << endl;
    cout << a / 2.0 << endl;
    cout << (a + 1) / b * b << endl;
    double y = 1 / 3;
    cout << y << endl;
    return 0;
}
