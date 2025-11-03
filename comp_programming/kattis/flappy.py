import math
x1,y1,x2,y2=list(map(int, input().split(" ")))
n=int(input())
p=[]
p.append([x1, y1, y1])
for i in range(n):
    p.append(list(map(int, input().split(" "))))
p.append([x2,y2,y2])

def binSearch(trueL, trueR, x, y):
    l, r = trueL, trueR
    mid=math.floor((l+r)/2)
    while(l < r):
        yto = min(abs(y-p[mid][1]),abs(y-p[mid][2])) # not sure if it's optimal to take the closer one? prob should be checking both
        # print(l, r, mid, p[mid][0], x, y, yto)
        slope = (y-yto)/(p[mid][0]-x)
        const = y-slope*x
        good = True
        for i in range(trueL, mid):
            yVal = p[i][0]*slope + const
            # print("At",x,",",y,"check",p[mid],"equation: y=",slope,"x +",const, "yVal =",yVal, "pipe=",p[i])
            if(not (p[i][1] <= yVal and yVal <= p[i][2])):
                good = False
                break
        if(good): l = mid+1
        else: r = mid-1
        mid=math.floor((l+r)/2)
    
    yto = min(abs(y-p[mid][1]),abs(y-p[mid][2])) 
    slope = (y-yto)/(p[mid][0]-x)
    const = y-slope*x
    good = True
    for i in range(trueL, mid):
            yVal = p[i][0]*slope + const
            # print("At",x,",",y,"check",p[mid],"equation: y=",slope,"x +",const, "yVal =",yVal, "pipe=",p[i])
            if(not (p[i][1] <= yVal and yVal <= p[i][2])):
                good = False
                break
    if(good): return mid
    return mid-1

place = 0
y= p[place][1]
# print(p)
print(p[place][0], p[place][1])
while(place != n+1):
    place=binSearch(place+1, n+1, p[place][0], y)
    if(abs(y-p[place][1]) < abs(y-p[place][2])): y = p[place][1]
    else: y = p[place][2]
    print(p[place][0], y)
    # print(p[place])
