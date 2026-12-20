# https://dmoj.ca/problem/dmpg17s2
# Template DSU
# N = city, Q = query  
import sys
input = sys.stdin.readline
N, Q = tuple(map(int, input().split()))
forest = [-1 for _ in range(N + 1)] # Indexing at 1

# Path compression
def find(place):
    if forest[place] < 0: # because negative means size
        return place # Top of a tree
    forest[place] = find(forest[place]) # Make it point to the top of the tree
    return forest[place] # Return
# Not path compression
"""
def find(forest, place):
    if forest[place] == place:
        return place
    return self.find(forest, forest[place])
"""
# Merge by size
def merge(a, b):
    a, b = find(a), find(b) # Find the top of each tree
    if a == b:
        return # Already connected
    # Merge the smaller one into the bigger one
    if forest[a] > forest[b]: # sizes are negative so if a > b then the size of a is less than b
        forest[b] += forest[a]
        forest[a] = b
    else:
        forest[a] += forest[b]
        forest[b] = a

for i in range(Q):
    query, x, y  = input().split()
    x, y = int(x), int(y)
    if query == 'A':
        merge(x, y)
    if query == 'Q':
        if find(x) == find(y): # If the top is the same then return yes
            print("Y")
        else:
            print("N")

"""
5 6
A 1 2
A 2 3
Q 1 3
A 1 5
Q 5 2
Q 4 1

"""