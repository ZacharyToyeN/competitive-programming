for _ in range(int(input())):
    n, x = list(map(int, input().split()))
    a = list(map(int, input().split()))
    res = ['-']
    g=1
    for i in range(1, n):
        if(a[i] >= a[i-1]): 
            res.append('-')
            continue

        if(a[i]+x >= a[i-1]):
            if(a[i]*x >= a[i-1] and a[i]*x < a[i]+x):
                res.append('*')
                a[i] *= x
            else:
                res.append('+')
                a[i] += x
        elif (a[i]*x >= a[i-1]):
            res.append('*')
            a[i] *= x
        else:
            g=0
            break

    if(not g): print(-1)
    else: print(''.join(res))