s = input()
ones = 0
twos = 0
zeros = 0
tot = 0
for i in s:
    if (int(i) % 3 == 0): zeros += 1
    if (int(i) % 3 == 1): ones += 1
    if (int(i) % 3 == 2): twos += 1
    tot += int(i)
if(tot % 3 == 0):
    print(0)
elif(tot % 3 == 1):
    if(ones >= 1):
        print(1)
    else:
        print(2)
else:
    if(twos >= 1):
        print(1)
    else: print(2)