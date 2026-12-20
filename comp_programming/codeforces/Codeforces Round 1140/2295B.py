for _ in range(int(input())):
    n = int(input())
    a = list(map(int, input().split()))
    a = [(a[i],i) for i in range(n)]
    a.sort(reverse=True)
    t=a[0][1]
    for i in range(1,n):
        t += abs(a[i][1] - a[i-1][1])
    print(t)
    # print(a)