# export AOC_SESSION=53616c7465645f5f0a1d06caeddd55a2b8fdc2da0396b8858eb9ede85a7d18059854ec8c273438205e876b2236b475e858a95b5d1d4e7af4a9e2d0088875a5ce
from aocd import get_data
import re # We learn a little regex
import copy
text = get_data(day=16, year=2023).split("\n")
graph = [[0 for i in range(len(j))] for j in text]

# graph[0][0] = 1
qu = [[0, 0, 0, 1]]
while (len(qu) != 0):
    print(qu)
    x = qu[0][0]
    y = qu[0][1]
    cx = qu[0][2]
    cy = qu[0][3]
    qu = qu[1:]
    print(x,y,cx,cy,text[x][y], len(qu))

    if x < 0 or y < 0 or x >= len(text) or y >= len(text[0]): continue
    if graph[x][y] == 1: continue
    graph[x][y] = 1

    if text[x][y] == '.':
        x += cx
        y += cy
        print(x,y)
        if x < 0 or y < 0 or x >= len(text) or y >= len(text[0]): continue
        print("add,",[x,y,cx,cy])
        qu.append([x,y,cx,cy])
        print("qu is now",qu)

    elif text[x][y] == '/':
        cx *= -1
        cy *= -1
        cx, cy = cy, cx
        x += cx
        y += cy
        if x < 0 or y < 0 or x >= len(text) or y >= len(text[0]): continue
        # graph[x][y] = 1
        qu.append([x+cx,y+cy,cx,cy])

    elif text[x][y] == '\\':
        cx, cy = cy, cx
        x += cx
        y += cy
        if x < 0 or y < 0 or x >= len(text) or y >= len(text[0]): continue
        # graph[x][y] = 1
        qu.append([x,y,cx,cy])

    elif text[x][y] == '|':
        if cx != 0:
            x+=cx
            y+=cy
            if x < 0 or y < 0 or x >= len(text) or y >= len(text[0]): continue
            graph[x][y] = 0.5
            qu.append([x,y,cx,cy])

        else:
            if not (x-1 < 0 or y < 0 or x-1 >= len(text) or y >= len(text[0])):
                # graph[x-1][y] = 1
                print("e")
                qu.append([x-1,y,-1,0])
            if not (x+1 < 0 or y < 0 or x+1 >= len(text) or y >= len(text[0])):
                # graph[x+1][y] = 1
                print("adffas")
                qu.append([x+1,y,1,0])
                print("so qu",qu)

    elif text[x][y] == '-':
        if cy != 0:
            x+=cx
            y+=cy
            if x < 0 or y < 0 or x >= len(text) or y >= len(text[0]): continue
            # graph[x][y] = 1
            qu.append([x,y,cx,cy])

        else:
            if not (x < 0 or y-1 < 0 or x >= len(text) or y-1 >= len(text[0])):
                # graph[x][y-1] = 1
                qu.append([x,y-1,0,-1])
            if not (x < 0 or y+1 < 0 or x >= len(text) or y+1 >= len(text[0])):
                # graph[x][y+1] = 1
                qu.append([x,y+1,0,1])

tot = 0
for i in graph:
    for j in i:
        tot += j
        print(j,end="")
    print()

print("Ans",tot)

