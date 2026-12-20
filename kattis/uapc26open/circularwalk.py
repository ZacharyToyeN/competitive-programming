import math
a, b, c = list(map(int, input().split()))
# b+ak mod n = 0 for some a
# ak mod n = -b
# then ak / n = n-b for some a
# 
if((a-b)% math.gcd(a, c) == 0): print("YES")
else: print("NO")