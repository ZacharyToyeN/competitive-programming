for _ in range(int(input())):
    n = int(input())
    a = list(map(int, input().split()))[::-1]
    b = list(map(int, input().split()))[::-1]
    t = [0]*n
    t[0] = max(a[0]-b[0],0)
    for i in range(1,n):
        t[i] = max(t[i-1]*-1,t[i-1]+a[i]-b[i])
    if(t[n-1]> 0): print("Sunny")
    elif(t[n-1] < 0): print("Aubery")
    else: print("Draw")



'''

1
4
4 3 1 4
3 5 3 3
'''