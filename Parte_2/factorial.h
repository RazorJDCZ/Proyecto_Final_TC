#ifndef FACTORIAL_H
#define FACTORIAL_H

inline long long factorial(long long n) {
    long long r = 1;
    while (n > 1) {
        r = r * n;
        n = n - 1;
    }
    return r;
}

#endif
