# https://codeforces.com/contest/2295/problem/A
for _ in range(int(input())):
    n = int(input())
    a = list(map(int, input().split()))
    a.sort()
    g = 0
    for i in a:
        if ( i % 3 == 1 or i % 3 == 0):
            print(i)
            g=1
            break
    if(not g): print(-1)
