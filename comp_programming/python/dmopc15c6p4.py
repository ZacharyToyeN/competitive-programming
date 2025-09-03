# https://dmoj.ca/problem/dmopc15c6p4
# Dsu + mst? idk
# Where is element 119?

import sys
from math import ceil
input = sys.stdin.readline
N, K = map(int, input().split())
dsu = [-1 for i in range(N)]
def find(a):
    if dsu[a] < 0:
        return a
    dsu[a] = find(dsu[a])
    return dsu[a] # Path compression
def merge(a, b): # By size?
    a, b = find(a), find(b)
    if a == b: return
    if dsu[a] > dsu[b]: a, b = b, a # Swap if smaller
    dsu[a] += dsu[b]
    dsu[b] = a
# every K edges can be merged together
merges = 0 # Count how many merges were made for later
for i in range(K):
    for j in range(i+K, N, K): # From i to n, skip counting by k merge them
        merges += 1
        merge(i, j)
edges = []
# Enough time to use sorted I think
edges_list = tuple(map(int, input().split()))
for c, i in enumerate(edges_list): # Start indexing at 0 . . . don't forget
    edges.append((i, c, c + 1))
edges = sorted(edges, key = lambda x: x[0]) # Sort edges for krustals
e = 0
added_edges = 0
total_weight = 0
while added_edges < N - 1 - merges: # There can ony be N - 1 edges in a MST
    dist, x, y = edges[e]
    e += 1
    if find(x) == find(y): continue # Already connected
    total_weight += dist
    merge(x, y)
    added_edges += 1

print(total_weight)

"""
5 3
5 6 7 8

"""

