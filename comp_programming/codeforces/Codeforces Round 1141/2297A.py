for _ in range(int(input())):
    n, x = list(map(int , input().split()))
    a = list(map(int, input().split()))

    for i in range(n):
        b=0
        for j in range(i+2):
            t=0
            ma=0
            sn=0
            for k in range(i+2):
                # if(i==2 and j==1): print(t,ma,sn,k,a)
                if(j==k):
                    ma=max(ma,x)
                    sn=1
                elif(sn):
                    # print("go")
                    ma = max(ma,a[k-1])
                else:
                    ma = max(ma,a[k])
                # print("end ",k,"is",ma)
                t+=ma
            # print(i,"at x",j,"gives",t)
            b=max(t,b)
        print(b,end=' ')
    print()
'''

1
3 2
3 2 1
'''