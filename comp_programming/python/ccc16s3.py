# https://dmoj.ca/problem/ccc16s3
# bfs + tree? + send help plz
# But you only need to go to some nodes, not all
# Hm so with a spanning tree to visit every node and return to the start it requires 2*n where n is the cost of all the edges
# So to get the answer it's 2 * total cost of edges in the tree - the longest path

# N = nodes, M = number of nodes that need to be visited

import sys
import heapq
from collections import deque
# Why do people use 'u' as a variable?
def bfsFar(u): # wasn't sure how to keep track of distances in bfs so yea, an abomination
    visited = [False for i in range(N)]
    distancefar = [-1 for i in range(N)]
    distancefar[u] = 0
    visited[u] = True
    queue = [(0, u)]
    while queue:
        disfar, nod = heapq.heappop(queue)
        for i in adj[nod]:
            if visited[i] == True or removed[i] == True: continue # if pruned don't visit
            if phos[i] != float('inf'):
                if distancefar[i] == -1:
                    distancefar[i] = disfar + 1
            visited[i] = True
            queue.append((disfar + 1, i))
    max = 0
    maxIdx = 0
    for i in range(N):
        if distancefar[i] > max and phos[i] != float('inf'): # It's bigger and a pho
            max = distancefar[i]
            maxIdx = i
    return maxIdx, max
def lp(s): # s for start
    node, distance = bfsFar(s) # Random node, finds the farthest away pho
    Fnode, Fdistance = bfsFar(node) # farthest pho from the farthest pho from random node
    # node is currently on the most edge of the graph it can be
    return Fdistance



# N, M = tuple(map(int, input().split()))
N, M = (8, 5)
# phos = list(map(int, input().split())) # the nodes that need to be visited
pho = [0, 6, 4, 3, 7]

# adj = [[] for i in range(N)]
# for i in range(N -1):
#     x, y = map(int, input().split())
#     adj[x].append(y)
#     adj[y].append(x)
adj = [[1, 2], [0, 6, 5], [0, 3], [2, 4, 7], [3], [1], [1], [3]]
removed = [False for i in range(N)] # Pruned nodes

phos = [float('inf') for i in range(N)] # How far each pho is from the other ones (sac memory for speed)
for ph in pho:
    phos[ph] = -1

qu = deque() # Pruning the tree for redundant nodes - Balint's idea
for c, i in enumerate(adj): # Add all leave nodes that aren't pho to the queue and removed
    if len(i) == 1 and phos[c] == float('inf'):
        removed[c] = True
        qu.append(c)
while qu: # Go up the treeeeeeeee
    node = qu.pop()
    br = False
    tracker = -1 # If another node should be added to the queue
    if phos[node] != float('inf'): continue # Don't prune the pho!
    for i in adj[node]:
        if removed[i] == False:
            if tracker != -1: # There are more than 1 connection so unremovable (pho is attached)
                tracker = -1 # Reset
                br = True
                break
            tracker = i # The connection to be added to queue

    if br == False and tracker != -1:
        removed[node] = True
        qu.append(tracker)

random_start = removed.index(False) # First not removed node
tot = -1 # N - 1 paths, :)
for i in removed:
    if i == False:
        tot += 1
print(tot * 2 - lp(random_start))
#

"""
8 5
0 6 4 3 7
0 1
0 2
2 3
4 3
6 1
1 5
7 3
"""


# DFS??? huh wat is going on ._.
# More like DFS bad
def dfs(node, prev, depth, dista=None):
    if dista == None: dista = [0 for i in range(N)]
    dista[node] = depth
    for v in adj[node]:
        if v != prev and phos[v]:
            dfs(v, node, depth + 1, dista)