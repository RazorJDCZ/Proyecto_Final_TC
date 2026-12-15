#include <iostream>
#include "factorial.h"
using namespace std;

int main() {
    int n = 0;
    while (n < 5) {
        if (n < 3)
            if (n == 1)
                cout << "uno" << endl;
            else
                cout << "menor que 3, no es uno" << endl;
        n = n + 1;
    }
    if (n > 100)
        if (n > 0) cout << "nunca" << endl;
        else cout << "tampoco" << endl;
    cout << n << endl;
    return 0;
}
