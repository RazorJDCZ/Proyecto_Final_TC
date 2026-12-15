// ERROR: semántico 8
#include <iostream>
#include "factorial.h"
using namespace std;
int main() {
    int a = 1;
    if (a > 0) {
        double a = 2.5;
    }
    return 0;
}
