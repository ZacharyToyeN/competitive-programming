c = 1
for i in range(300000):
    j = str(i**3)
    if(j[-3:] == '888'):
        print(f"{c}th prime is {i}")
        c += 1