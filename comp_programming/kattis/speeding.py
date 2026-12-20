import math
n = int(input())
res = 0
a, b = list(map(int, input().split()))
for i in range(n-1):
    a2,b2=list(map(int, input().split()))
    speed = (b2-b) / (a2 - a);
    res = max(res, speed)
    b=b2
    a=a2
print(math.floor(res))