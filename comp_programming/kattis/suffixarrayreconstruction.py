t = int(input())
for _ in range(t):
    l, s = list(map(int, input().split()))
    arr = ['']*l
    g=True
    for sufff in range(s):
        p, suf = input().split()
        p = int(p)
        p-=1
        for i in range(l-p):
            if(suf[i] == '*'): break
            if(arr[i+p]==''): arr[i+p]=suf[i]
            elif(arr[i+p]!=suf[i]): g=False

        for i in range(l-p):
            if(suf[len(suf)-1-i] == '*'): break
            if(arr[l-1-i]==''): arr[l-1-i]=suf[len(suf)-1-i]
            elif(arr[l-i-1]!=suf[len(suf)-1-i]): g=False
    #     print(arr)
    # print(arr)
    if(g and not '' in arr): print(''.join(arr))
    else: print("IMPOSSIBLE")


"""
1
6 2
6 b
4 a*b

"""