# https://dmoj.ca/problem/ds2 
# Spanning tree + DSU template

import sys
# N = nodes, M = edges
N, M = tuple(map(int, input().split()))
dsu = [-1 for _ in range(N + 1)] # DSU

# Path compression
def find(place):
    if dsu[place] < 0:
        return place # This is going to be the final return val
    dsu[place] = find(dsu[place])
    return dsu[place]

# Merge by size
def merge(a, b):
    a = find(a)
    b = find(b)
    if a == b: # connection
        return
    if dsu[a] > dsu[b]: # if a is smaller than b
        a, b = b, a
    dsu[a] += dsu[b] # Merge the smaller one into the bigger one for less depth increase overall
    dsu[b] = a

edges = []
for i in range(M):
    edges.append(tuple(map(int, input().split()))) # Fill edges
# I probably should have though of this
# It's not even complex
output = []
br = False
edge, counter = 0, 0 # Edge is the number of edges used so far, and the counter is how many edges it's seen
while edge < (N - 1): # N - 1 is the total number of edges in any spanning tree
    if counter >= M: # Len of edges
        print(i,M)
        br = True
        break

    x, y = edges[counter]
    x, y = find(x), find(y)
    counter += 1

    if x == y:
        continue
    output.append(counter)
    merge(x, y)
    edge += 1

if br == True:
    print("Disconnected Graph")
else:
    for x in output:
        print(x)
"""
4 4
1 2
1 3
2 3
3 4
"""