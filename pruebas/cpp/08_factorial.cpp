#include <iostream>
#include "factorial.h"
using namespace std;

int main() {
    int k = 0;
    while (k <= 20) {
        cout << factorial(k) << endl;
        k = k + 5;
    }
    int n = 7;
    cout << factorial(n) / (factorial(3) * factorial(n - 3)) << endl;
    cout << factorial(factorial(3)) << endl;
    cout << -factorial(4) << endl;
    return 0;
}
