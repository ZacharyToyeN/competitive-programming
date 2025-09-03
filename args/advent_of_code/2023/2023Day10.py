# export AOC_SESSION=53616c7465645f5f0a1d06caeddd55a2b8fdc2da0396b8858eb9ede85a7d18059854ec8c273438205e876b2236b475e858a95b5d1d4e7af4a9e2d0088875a5ce
from aocd import get_data
import re # We learn a little regex
import copy
INF = -0x3f3f3f3f
text =  [[i for i in line] for line in get_data(day=10, year=2023).split("\n")]
text = [
'.F----7F7F7F7F-7....',
'.|F--7||||||||FJ....',
'.||.FJ||||||||L7....',
'FJL7L7LJLJ||LJ.L-7..',
'L--J.L7...LJS7F-7L7.',
'....F-J..F7FJ|L7L7L7',
'....L7.F7||L7|.L7L7|',
'.....|FJLJ|FJ|F7|.LJ',
'....FJL-7.||.||||...',
'....L---J.LJ.LJLJ...',
]
text = [[i for i in j] for j in text]

dist = [[-0x3f3f3f3f for i in range(len(text[j]))] for j in range(len(text))]

x = -1
y = -1
for i in range(len(text)):
    for j in range(len(text[i])):
        if text[i][j] == 'S':
            x = i
            y = j
# print(x,y)
qu = []
dist[x][y] = 0

x2 = x - 1
y2 = y
if (text[x2][y2] == '|' or text[x2][y2] == 'F' or text[x2][y2] == '7') and len(qu) == 0:
    qu.append([x2,y2])
    dist[x2][y2] = 1

x2 = x + 1
y2 = y
if (text[x2][y2] == '|' or text[x2][y2] == 'J' or text[x2][y2] == 'L') and len(qu) == 0:
    qu.append([x2,y2])
    dist[x2][y2] = 1

x2 = x
y2 = y + 1
if (text[x2][y2] == '-' or text[x2][y2] == 'J' or text[x2][y2] == '7') and len(qu) == 0:
    qu.append([x2,y2])
    dist[x2][y2] = 1

x2 = x
y2 = y - 1
if (text[x2][y2] == '-' or text[x2][y2] == 'F' or text[x2][y2] == 'L') and len(qu) == 0:
    qu.append([x2,y2])
    dist[x2][y2] = 1

while len(qu) != 0:
    # print("Elements in qu",len(qu), qu)

    x = qu[0][0]
    y = qu[0][1]
    print(x, y, text[x][y])
    qu.pop(0)

    if text[x][y] == '|' or text[x][y] == 'L' or text[x][y] == 'J':
        x2 = x - 1
        y2 = y
        if not (x2 < 0 or x2 >= len(text) or y < 0 or y2 >= len(text[x2])):
            if not (dist[x2][y2] != -0x3f3f3f3f):
                if text[x2][y2] == '|' or text[x2][y2] == 'F' or text[x2][y2] == '7':
                    qu.append([x2,y2])
                    dist[x2][y2] = dist[x][y] + 1

    if text[x][y] == '|' or text[x][y] == 'F' or text[x][y] == '7':
        x2 = x + 1
        y2 = y
        if not (x2 < 0 or x2 >= len(text) or y < 0 or y2 >= len(text[x2])):
            if not (dist[x2][y2] != -0x3f3f3f3f):
                if text[x2][y2] == '|' or text[x2][y2] == 'J' or text[x2][y2] == 'L':
                    qu.append([x2,y2])
                    dist[x2][y2] = dist[x][y] + 1

    if text[x][y] == '-' or text[x][y] == 'L' or text[x][y] == 'F':
        x2 = x
        y2 = y + 1
        if not (x2 < 0 or x2 >= len(text) or y < 0 or y2 >= len(text[x2])):
            if not (dist[x2][y2] != -0x3f3f3f3f):
                if text[x2][y2] == '-' or text[x2][y2] == 'J' or text[x2][y2] == '7':
                    qu.append([x2,y2])
                    dist[x2][y2] = dist[x][y] + 1

    if text[x][y] == '-' or text[x][y] == 'J' or text[x][y] == '7':
        x2 = x
        y2 = y - 1
        if x2 == 3 and y2 == 14:
            print(text[x2][y2],"!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!")
        if not (x2 < 0 or x2 >= len(text) or y < 0 or y2 >= len(text[x2])):
            if not (dist[x2][y2] != -0x3f3f3f3f):
                if text[x2][y2] == '-' or text[x2][y2] == 'F' or text[x2][y2] == 'L':
                    qu.append([x2,y2])
                    dist[x2][y2] = dist[x][y] + 1


highest = 0
for i in range(len(text)):
    for j in range(len(text[i])):
        if dist[i][j] > highest: highest = dist[i][j]
        if dist[i][j] == INF: print("1",end=' ')
        else: print(0,end=' ')
    print()

print((highest + 1) / 2) # Because if it's a loop then the point farthest from any point is half the loop length

# Write bfs
vis = [[False for i in range(len(j))] for j in text]
inside = [[False for i in range(len(j))] for j in text]

MOVES = [[1,0],[-1,0],[0,-1],[0,1]]
tot = 0
for i in range(len(text)):
    for j in range(len(text[i])):
        if vis[i][j] == True: continue
        if dist[i][j] != INF: continue
        print(i,j,tot)
        sizeInc = 1
        insided = True
        qu = [[i, j]]

        while len(qu) != 0:
            x, y = qu.pop()
            for move in MOVES:
                x2 = x + move[0]
                y2 = y + move[1]
                if (x2 < 0 or x2 >= len(text) or y < 0 or y2 >= len(text[x2])):
                    insided = False
                    continue
                if dist[x2][y2] != INF: continue
                if vis[x2][y2] == True: continue
                vis[x2][y2] = True
                sizeInc += 1
                qu.append([x2, y2])
        print(sizeInc, insided)
        if insided:
            tot += sizeInc
        # else:
            # qu = [[i, j]]
            # while len(qu) != 0:
            #     x, y = qu.pop()
            #     for move in MOVES:
            #         x2 = x + move[0]
            #         y2 = y + move[1]
            #         if (x2 < 0 or x2 >= len(text) or y < 0 or y2 >= len(text[x2])):
            #             continue
            #         if dist[x2][y2] != INF: continue
            #         if vis[x2][y2] == False: continue
            #         vis[x2][y2] = False
            #         qu.append([x2, y2])



# qu = [[0, 0]]
# while len(qu) != 0:
#     x, y = qu.pop()
#     for move in MOVES:
#         x2 = x + move[0]
#         y2 = y + move[1]
#         if (x2 < 0 or x2 >= len(text) or y < 0 or y2 >= len(text[x2])): continue
#         if dist[x2][y2] != INF: continue
#         if vis[x2][y2] == False: continue
#         vis[x2][y2] = False
#         tot -= 1
#         qu.append([x2, y2])

# for i in range(len(text)):
#     for j in range(len(text[i])):
#         if vis[i][j]: print(1,end='')
#         else:print(0,end='')
#     print()

print("part 2",tot)

# too low 442