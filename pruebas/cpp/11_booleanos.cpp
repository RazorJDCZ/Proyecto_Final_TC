#include <iostream>
#include "factorial.h"
using namespace std;

int main() {
    bool listo = true;
    cout << listo << endl;
    cout << false << endl;
    int n = 5;
    bool hay = n;
    cout << hay << endl;
    cout << (n && 0) << endl;
    cout << (n || 0) << endl;
    cout << (true + 1) << endl;
    if (n) {
        cout << "n no es cero" << endl;
    }
    while (listo) {
        listo = false;
    }
    cout << listo << endl;
    return 0;
}
