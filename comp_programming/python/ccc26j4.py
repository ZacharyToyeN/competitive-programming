# https://dmoj.ca/problem/ccc26j4
s = set()
x, y = 0, 0
s.add((0,0))
M = int(input())
t = 0
for i in range(M):
    line = input()
    direction, distance = line[0], int(line[1:])
    for j in range(distance):
        if direction=="N": x += 1
        if direction=="S": x -= 1
        if direction=="E": y += 1
        if direction=="W": y -= 1
        if((x,y) in s): t+=1
        else: s.add((x, y))
print(t)
    