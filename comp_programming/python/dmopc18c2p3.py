# https://dmoj.ca/problem/dmopc18c2p3
# Last problem before CCC23 senior :)

# lmao I didn't do well on CCC
# why was I using bfs instead of dijkstra's ???
# Why does it pass so many cases?
# Heapq is forgien to me now. . . . ahhhhhh

import sys
from collections import deque
import heapq as hq
input = sys.stdin.readline

N, M, K, A, B = map(int, input().split())
gifts = list(map(int, input().split()))
is_gift = [False for i in range(N + 1)]
for i in gifts: is_gift[i] = True
adj = [[] for i in range(N + 1)]
for i in range(M):
    x, y = map(int, input().split())
    adj[x].append(y)
    adj[y].append(x)

def bfs(start):
    dist = [float('inf') for i in range(N + 1)] # Indexing at 1
    qu = deque([start])
    dist[start] = 0
    while qu:
        node = qu.pop()
        for next_node in adj[node]:
            if dist[next_node] != float('inf'): continue
            dist[next_node] = dist[node] + 1 # increase distance
            qu.append(next_node)
    return dist

def dijkstra(start):
    dist =[float('inf') for i in range(N + 1)]
    pq = list()
    hq.heappush(pq,[0, start])
    dist[start] = 0
    while pq:
        dis,node = hq.heappop(pq)
        if (dis > dist[node]): continue
        for nextNode in adj[node]:
            if (dist[nextNode] <= dis+1): continue
            dist[nextNode] = dist[node]+1
            hq.heappush(pq, [dis+1,nextNode])
    return dist

from_B = dijkstra(B)
from_A = dijkstra(A)
tot_distance = float('inf')
for i in range(N + 1):
    if is_gift[i] == True and from_B[i] + from_A[i] < tot_distance:
        tot_distance = from_B[i] + from_A[i]
print(tot_distance)
# You need to just AC more (this is now free motivation)