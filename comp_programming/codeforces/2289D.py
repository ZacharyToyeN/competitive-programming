for _ in range(int(input())):
    n = int(input())
    t = list(map(int, input().split()))
    steps=0
    summed = 0
    f=False
    psa = [0]*(n)
    spsa = []
    for i in range(n):
        psa[i] = t[i]
        if(i): psa[i]+=psa[i-1]
        spsa.append([psa[i], i])
        summed += t[i]
        if(summed < 0): f=True; break
    if(f):
        print("-1")
    else:
        tot = 0
        spsa.sort()
        print(psa)
        print(spsa)
        for i in range(len(spsa)):
            tot += abs(i-spsa[i][1])
        print(tot//2)

'''
for _ in range(int(input())):
    n = int(input())
    t = list(map(int, input().split()))
    steps=0
    summed = 0
    f=False
    for i in range(n):
        summed += t[i]
        if(summed < 0): f=True; break
    if(f):
        print("-1")
    else:
        while True:
            g=True
            for i in range(1,n):
                if(t[i]<0):
                    t[i-1] += t[i]
                    if(i != n-1): t[i+1] += t[i]
                    t[i] *= -1
                    steps+=1
                    g=False
            if(g and t[0]>=0):
                # print("steps",steps,"works",t)
                print(steps)
                break
'''