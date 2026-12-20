import math
mod = 1e9+7
def f(n, k):
    return (math.factorial(n)%mod)/((math.factorial(k)%mod) *(math.factorial(n-k)%mod))%mod

n,w,h = list(map(int, input().split())) # w items, n groups, max of h per group
t = f(w+n-1,n-1)
i = h+1
while w+n-1-i > 0 and w+n-1-i -(n-1) > 0:
    t -= f(w+n-1-i,n-1)
    i+=1
print(t)