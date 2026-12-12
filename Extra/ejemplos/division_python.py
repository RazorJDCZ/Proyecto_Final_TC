a = -7
d = 2
print(a // d)
print(7 // -d)
print(a // -d)
print(-8 // d)
print(-1 // d)
print(0 // -d)
print((a // d) // -3)

cero = 0
print(False and (a // cero > 0))
while a // d < 0:
    print(a // d)
    a = a + 3
print(a)
