// ERROR: semántico 9
#include <iostream>
#include "factorial.h"
using namespace std;
int main() {
    if (true) {
        int dentro = 1;
    }
    cout << dentro << endl;
    return 0;
}
