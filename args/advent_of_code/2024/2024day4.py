# export AOC_SESSION=53616c7465645f5f2beabbf8d42f9feeead0eccca177bfcd62f88688a8c35bad5960c8be33962b5e6d30b00f6008d1eda284f46c50b96abb2f2f731b5f975510
from aocd import get_data
text = get_data(day=4, year=2024).split('\n')
seq = 'XMAS'
moves = [[-1,-1],[-1,0],[-1,1],[0,-1],[0,1],[1,-1],[1,0],[1,1]]
def search(x, y):
    c = 0
    for m in moves:
        good = True
        for i in range(4):
            if x+m[0]*i < 0 or y+m[1]*i < 0 or x+m[0]*i >= len(text[0]) or y+m[1]*i >= len(text):
                good = False
                break
            if text[x+m[0]*i][y+m[1]*i] != seq[i]: good = False
        if good: c += 1
    return c
t = 0
for i in range(len(text)):
    for j in range(len(text[i])):
        t += search(i,j)
print(t)


moves2 = [[-1,-1],[-1,1],[1,-1],[1,1]]
def search2(x,y):
    if text[x][y] != 'A': return 0
    mc = 0
    sc = 0
    for m in moves2:
        if x+m[0] < 0 or y+m[1] < 0 or x+m[0] >= len(text[0]) or y+m[1] >= len(text): return 0
        if text[x+m[0]][y+m[1]] == 'M': mc += 1
        if text[x+m[0]][y+m[1]] == 'S': sc += 1
    if sc != 2 or mc != 2: return 0
    if text[x-1][y-1] == text[x+1][y+1]: return 0
    return 1
t = 0
for i in range(len(text)):
    for j in range(len(text[i])):
        t += search2(i,j)
print(t)
