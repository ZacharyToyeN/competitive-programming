print("x\n----")
for i in range(12):
    print(i+1)

print("x ** 2\n----")
for i in range(12):
    x = ((i+1)**2)
    # trying to algin it to the left but it doesnt work
    print("{:<10}".format(x))

print("x ** 3\n----")
for i in range(12):
    print((i+1)**3)
