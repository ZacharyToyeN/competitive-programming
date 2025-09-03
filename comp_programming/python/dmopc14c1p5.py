# https://dmoj.ca/problem/dmopc14c1p5
# indexing starting at 0???

# run bfs
import sys
import heapq as hq

R, C = map(int, input().split())
startX, startY = map(int, input().split())
endX, endY = map(int, input().split())
graph = [list(input()) for i in range(R)] # Graph
T = int(input())
teles = [tuple(map(int, input().split())) for i in range(T)] # Teleports

tele_time = float('inf') # teleporter time
non_tele_time = float('inf') # Not using teleports
pq = [(0, (startX, startY))]
visited = [[False for i in range(C)] for i in range(R)]
visited[startX][startY] = True
while pq:
    # print(pq)
    dist, node = hq.heappop(pq)
    x, y = node
    if tele_time == float('inf'): # Not found yet
        # print("TELEPORT", node, teles,node in teles,node == teles[0])
        if node in teles:
            tele_time = dist # found
            print(tele_time)
    # print(x,endX, "next", y, endY)
    if x == endX and y == endY: # End was found
        non_tele_time = dist
        if dist < tele_time:
            tele_time = dist
        break
    # Avoiding going out, yes this looks bad, but no idea how to do it another way
    # print("tEST", x, y, R, C)
    if x > 0:
        if visited[x-1][y] == False and graph[x-1][y] != 'X':
            visited[x-1][y] = True
            hq.heappush(pq,(dist + 1, (x - 1, y)))
    if y > 0:
        if visited[x][y-1] == False and graph[x][y-1] != 'X':
            visited[x][y-1] = True
            hq.heappush(pq,(dist + 1, (x, y - 1)))
    if x < R-1:
        if visited[x+1][y] == False and graph[x+1][y] != 'X':
            visited[x+1][y] = True
            hq.heappush(pq,(dist + 1, (x + 1, y)))
    if y < C-1:
        if visited[x][y+1] == False and graph[x][y+1] != 'X':
            visited[x][y+1] = True
            hq.heappush(pq,(dist + 1, (x, y + 1)))

# print(tele_time, non_tele_time)
print(non_tele_time - tele_time)


