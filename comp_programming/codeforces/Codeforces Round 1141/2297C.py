# https://codeforces.com/contest/2297/problem/C
for _ in range(int(input())):
    n = int(input())
    # t=0
    # for i in range(0,n+1):
    #     t ^= i
    #     if(t==0): print("{0:b}".format(i))
    #     if(not t): print(i)
        # print(i,":\t",t)
        # ok they all end in 11
        # if 
    print(min((n+1)%4,n))