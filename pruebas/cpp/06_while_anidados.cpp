#include <iostream>
#include "factorial.h"
using namespace std;

int main() {
    int i = 1;
    int total = 0;
    while (i <= 4) {
        int j = 1;
        while (j <= i) {
            total = total + i * j;
            j = j + 1;
        }
        cout << total << endl;
        i = i + 1;
    }
    return 0;
}
