dmg = [0]*12
res = [0]*12
N,S,R = map(int, input().split())
for a in list(map(int, input().split())):
    dmg[a] = 1
for a in list(map(int, input().split())):
    if(dmg[a] == 1):
        dmg[a] = 0
    else:
        res[a] = 1

t = 0
for i in range(1, N + 1):
    if(dmg[i] == 1):
        if(res[i-1]):
            res[i-1] = 0
        elif(res[i+1]):
            res[i+1] = 0
        else:
            t += 1
print(t)