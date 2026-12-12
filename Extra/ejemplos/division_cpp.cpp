#include <iostream>
using namespace std;

int main() {
    long long a = -7;
    long long d = 2;
    cout << a / d << endl;
    cout << 7 / -d << endl;
    cout << a / -d << endl;
    cout << -8 / d << endl;
    cout << -1 / d << endl;
    cout << 0 / -d << endl;
    cout << ((a / d) / -3) << endl;

    long long cero = 0;
    cout << (false && (a / cero > 0)) << endl;
    while (a / d < 0) {
        cout << a / d << endl;
        a = a + 3;
    }
    cout << a << endl;
    return 0;
}
