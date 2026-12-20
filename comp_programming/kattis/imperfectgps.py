# https://open.kattis.com/contests/i59dq2/problems/imperfectgps

import math
n, t = list(map(int, input().split()))
points = [list(map(int, input().split())) for _ in range(n)]
gps = []
pt = 0
for i in range(0, points[-1][2],t):
    while(i >= points[pt][2] and pt!=n-1): pt+=1
    percent = (i-points[pt-1][2])/(points[pt][2]-points[pt-1][2])
    a=(points[pt][0]-points[pt-1][0])*percent+points[pt-1][0]
    b=(points[pt][1]-points[pt-1][1])*percent+points[pt-1][1]
    gps.append([a, b, i])
    # print("at",i,"pt",pt,"point",points[pt],points[pt-1],"percent",percent,(points[pt][1]+points[pt-1][1])*percent,points[pt-1][1])

gps.append(points[-1])
# print(gps)

sumN=0
sumG=0
for i in range(1,n):
    a2,b2,t2=points[i]
    a,b,t=points[i-1]
    sumN += math.sqrt((a-a2)*(a-a2)+(b-b2)*(b-b2))

for i in range(1,len(gps)):
    a2,b2,t2=gps[i]
    a,b,t=gps[i-1]
    sumG += math.sqrt((a-a2)*(a-a2)+(b-b2)*(b-b2))
# print(sumN,sumG)
print((1-sumG/sumN)*100)

'''
6 2
0 0 0
0 3 3
-2 5 5
0 7 7
2 5 9
0 3 10


'''