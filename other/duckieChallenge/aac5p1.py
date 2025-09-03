# Duckie Challenge
import math
a = input()
a = list(map(int, input().split()))
e = 0
o = 0
for i in a:
    e += (i%2==0)
    o += (i%2==1)
print(int(math.floor(e/2) + math.floor(o/2)))
