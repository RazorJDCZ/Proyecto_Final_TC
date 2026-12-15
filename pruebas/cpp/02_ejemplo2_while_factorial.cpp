#include <iostream>
#include "factorial.h"
using namespace std;

int main() {
    int n = 1;
    int suma = 0;
    while (n <= 5) {
        suma = suma + factorial(n);
        n = n + 1;
    }
    cout << suma << endl;
    int k = factorial(n) / factorial(n - 2);
    cout << k << endl;
    return 0;
}
