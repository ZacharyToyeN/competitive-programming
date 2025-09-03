# https://dmoj.ca/problem/dmopc14ce1p4
# Indexing starting at 1
# still being lazy
import sys
import heapq as hq
input = sys.stdin.readline

V = int(input())
E = int(input())
adj = [[] for i in range(V + 1)]
for i in range(E):
    m, n, d, s = map(int, input().split())
    distance = d/s*60 # Physics then convert to minutes
    adj[m].append((n, distance))
    adj[n].append((m, distance))

dist = [float('inf') for i in range(V + 1)]
ballon = [0 for i in range(V + 1)]
pq = [(0, 1)] # dist, node

# Dijkstra's
while pq:
    distance, node = hq.heappop(pq)
    if dist[node] < distance: continue
    for node2, distance2 in adj[node]:
        if distance2 + distance >= dist[node2]: continue
        dist[node2] = distance2 + distance
        ballon[node2] = ballon[node] + 1 # Number of edges taken
        hq.heappush(pq, (dist[node2], node2))

print(ballon[V])
print(round((dist[V]/0.75)*0.25)) # Math ? It seems works so I don't question it