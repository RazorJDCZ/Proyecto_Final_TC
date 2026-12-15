#include <iostream>
#include "factorial.h"
using namespace std;

int main() {
    int x = 1;
    int y = -1;
    if (x > 0)
        if (y > 0)
            cout << "caso 1" << endl;
        else
            cout << "caso 2" << endl;
    return 0;
}
