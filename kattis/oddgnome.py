# https://open.kattis.com/contests/i59dq2/problems/oddgnome

for _ in range(int(input())):
    a = list(map(int, input().split()))[1:]
    for i in range(1,len(a)-1):
        if (a[i] != a[i-1]+1):
            print(i+1)
            break