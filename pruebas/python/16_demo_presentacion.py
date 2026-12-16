from math import factorial

# Programa de la demo: if-else anidados, while y factorial.
n = 1
suma = 0
while n <= 5:
    if n == 2 or n == 4:
        if factorial(n) > 10:
            print("par grande")
        else:
            print("par")
    else:
        print("impar")
    suma = suma + factorial(n)
    n = n + 1
promedio = suma / 5
print(suma)
print(promedio)
