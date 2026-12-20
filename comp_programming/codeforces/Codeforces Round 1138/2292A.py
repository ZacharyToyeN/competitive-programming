for _ in range(int(input())):
    l,a,b = list(map(int, input().split()))
    stra = [0]*l
    blue = [0]*l
    i=0
    while(not stra[i]):
        stra[i] = 1
        i = (i+a)%l
    i=0
    while(not blue[i]):
        blue[i] = 1
        i = (i+b)%l
    t=0
    for i in range(l):
        if stra[i] and blue[i]: t+=1
    print(t)
    # print(stra, blue)