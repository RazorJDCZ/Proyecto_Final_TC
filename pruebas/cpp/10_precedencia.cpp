#include <iostream>
#include "factorial.h"
using namespace std;

int main() {
    bool a = false;
    bool b = false;
    cout << (!a == b) << endl;
    cout << !(a == b) << endl;
    int x = 10;
    int y = 3;
    int z = 2;
    cout << x - (y - z) << endl;
    cout << x - y - z << endl;
    cout << (x + y) * z << endl;
    cout << x * (y + z) / 4 << endl;
    cout << -(-x) << endl;
    cout << (x > y == y > z) << endl;
    cout << (x > y && y > z || a) << endl;
    cout << (x > y && (y < z || !a)) << endl;
    return 0;
}
