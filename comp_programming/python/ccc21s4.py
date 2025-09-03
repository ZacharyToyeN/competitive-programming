# https://dmoj.ca/problem/ccc21s4
# Who keeps changing the subway lines?
# How can they do it every day?

# BFS with changing nodes and changing weights on certain paths?
# Dijkstra's with 1 path going straight down the subway, and also looking at all pathways. If you get on a pathway
# there is no getting on the subway again because you could have just taken the subway.

# Check all path ways that lead to it

import sys
import heapq as hq
input = sys.stdin.readline # Fast input
# N, stops | W, walkways | D, days/changes
N, W, D = map(int, input().split())
walkways = [[] for i in range(N + 1)] # Adj arr for the wayways
for i in range(W): # Walkways, directed
    a, b = map(int, input().split())
    walkways[b].append(a) # All walk ways are reversed
print("WALKWAYS", walkways)
stops = list(map(int, input().split())) # Just keep going to the next one
distance = [float('inf') for i in range(N + 1)] # How far the ith stop is from the Nth stop
distance[N] = 0
pq = [(0, N)]
# Run dijkstra's
while pq:
    print("pq", pq)
    dist1, node1 = hq.heappop(pq)
    if distance[node1] < dist1: continue # Already seen
    for node2 in walkways[node1]:
        print("n2",node2)
        if dist1 + 1 >= distance[node2]: continue
        distance[node2] = dist1 + 1
        hq.heappush(pq, (dist1 + 1, node2))
distance = [i if i!= float('inf') else 0 for i in distance]
print(distance)
# What if I make an adjaceny array that's 1 directional and check if
for i in range(D):
    x, y = map(int, input().split()) # change subway route
    stops[x-1], stops[y-1] = stops[y-1], stops[x-1]
    routes = distance.copy() # What if I just updated every time, to make it sliding windowy, no copies
    for c, i in enumerate(stops):
        if routes[i] == 0:
            routes[i] == float('inf')
        routes[i] += c

    print(min(routes[2:]))

"""
4 3 3
1 2
3 4
4 1
1 4 3 2
3 4
4 2
3 2
"""