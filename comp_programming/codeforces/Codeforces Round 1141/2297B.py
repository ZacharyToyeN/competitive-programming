# https://codeforces.com/contest/2297/problem/B

def fact(n):
    f = []
    i=1
    while i*i <= n:
        if(n%i==0):
            f.append(i)
            if(i*i != n): f.append(n//i)
        i+=1
    f.sort()
    return f

for _ in range(int(input())):
    a,b =list(map(int, input().split()))
    fa = fact(a)
    fb = fact(b)
    fa += fb
    fa.sort()
    # print(fa)
    ans=-1
    if(len(fa)%2==1):fa.append(-1)
    for i in range(0,len(fa)-1,2):
        if(fa[i] != fa[i+1]):
            ans=fa[i]
            break
    print(ans)