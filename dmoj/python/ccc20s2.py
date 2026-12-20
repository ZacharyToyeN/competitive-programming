# 2D BFS with a twist
# https://dmoj.ca/problem/ccc20ss
# What about I don't call factors() a lot of times
import sys
import math
from collections import deque
input = sys.stdin.readline

def factors(num, rows_threshold, columns_threshold):
    output = []
    for i in range(1, int(math.sqrt(num) + 1)):
        if num % i == 0:
            if i <= rows_threshold and int(num/i) <= columns_threshold:
                output.append((i, int(num/i)))
            if i <= columns_threshold and int(num/i) <= rows_threshold:
                output.append((int(num/i), i))
    return output

M = int(input())
N = int(input())
graph = [tuple(map(int, input().split())) for _ in range(M)] # The graph
adj = [[[] for i in range(N)] for i in range(M)] # Ugh, 2d bfs means a 3d array :(
visited = [[False for i in range(N)] for j in range(M)] # start indexing at 0

# Set up the adjacency array
for i in range(len(graph)):
    for j in range(len(graph)):
        adj[i][j] = factors(graph[i][j], M, N)


qu = deque([(0, 0)])
output = 'no'
while len(qu) > 0:
    x, y = qu.pop()
    if x == M-1 and y == N-1:
        output = 'yes'
        break

    for i in adj[x][y]:
        j, k = map(lambda x: x-1, i)
        if not visited[j][k]: # Factors, but indexing starts at 0 so subtract 1
            visited[j][k] = True
            qu.append((j, k))

print(output)

# """
# 3
# 4
# 3 10 8 14
# 1 11 12 12
# 6 2 3 9

# """


