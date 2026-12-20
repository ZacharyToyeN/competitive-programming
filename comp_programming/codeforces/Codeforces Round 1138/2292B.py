for _ in range(int(input())):
    n, k, p = list(map(int, input().split()))
    arr = list(map(int, input().split()))
    arr.sort()
    psa = [0]*(n+1)
    for i in range(0,n):
        psa[i+1] = psa[i-1+1]+arr[i]

    i = 0
    t = 0
    while(i < n):
        if(i <= n-k and psa[i+k]-psa[i] < p):
            t += p
            i += k
        else:
            # print("hello", i,n,psa)
            t += psa[n]-psa[i]
            break
    print(t)

'''
1
4 2 10
3 1 4 2

1
3 3 100
10 20 30
'''