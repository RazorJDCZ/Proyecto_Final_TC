from math import factorial
k = 0
while k <= 20:
    print(factorial(k))
    k = k + 5
n = 7
print(factorial(n) // (factorial(3) * factorial(n - 3)))
print(factorial(factorial(3)))
print(-factorial(4))
