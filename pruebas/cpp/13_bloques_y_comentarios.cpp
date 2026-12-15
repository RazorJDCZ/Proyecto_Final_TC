#include <iostream>
#include "factorial.h"
using namespace std;

/* comentario de
   varias líneas */
int main() {
    int x = 3; // comentario al final
    if (x > 5) {
    } else {
        cout << "vacío arriba" << endl;
    }
    while (x > 10) ;
    {
        int dentro = 2;
        cout << dentro << endl;
    }
    if (x == 1) cout << "uno" << endl;
    else if (x == 2) cout << "dos" << endl;
    else if (x == 3) cout << "tres" << endl;
    else cout << "muchos" << endl;
    ;
    return 0;
}
