import sys
input = sys.stdin.readline

N, M = map(int, input().split())
graph = [list(input()) for _ in range(N)]


#           L     U     D      R
tests = ((-1,0),(0,-1),(0,1),(1,0))
for i in range(N):
    for j in range(M):
        if graph[i][j] != 'W': continue
        places = 2222 # LRUD bitmask? idk
        if j == 0:
            places -= 1000
        if i == 0:
            places -= 100
        if j == M-1:
            places -= 1
        if i == N-1:
            places -= 10
        places = list(str(places))
        for c, l in enumerate(places):
            if l == '2':
                y, x = tests[c]
                x, y = int(x), int(y)
                if graph[i+x][j+y] == '.':
                    graph[i+x][j+y] = 'C'

for i in graph:
    for j in i:
        print(j,end='')



"""
5 6
.W....
......
..WW..
...W..
......
"""