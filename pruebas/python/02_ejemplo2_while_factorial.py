from math import factorial

n = 1
suma = 0
while n <= 5:
    suma = suma + factorial(n)
    n = n + 1
print(suma)
k = factorial(n) // factorial(n - 2)
print(k)
