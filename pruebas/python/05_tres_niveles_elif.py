a = 5
b = 12
c = -3
if a > 0:
    if b > 10:
        if c > 0:
            print("positivos")
        elif c == 0:
            print("c es cero")
        else:
            print("c negativo")
    else:
        print("b chico")
elif a == 0:
    print("a es cero")
else:
    print("a negativo")
print("fin")
