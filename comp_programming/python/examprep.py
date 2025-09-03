# https://dmoj.ca/problem/examprep
# DSU +
import sys
input = sys.stdin.readline
# N is the number of people, Q is the number of queries.
N, Q = tuple(map(int, input().split()))
forest = [-1 for _ in range(N + 1)] # Indexing at 1
forest[0] = 0
res = [0] + list(map(int, input().split())) #  resourcefulness of classmate's friend list.

def find(place):
    if forest[place] < 0: # because negative means size
        return place # Top of a tree
    forest[place] = find(forest[place]) # Make it point to the top of the tree
    return forest[place] # Return


def merge(a, b):
    a, b = find(a), find(b) # Find the top of each tree
    if a == b:
        return # Already connected
    # Merge the smaller one into the bigger one
    if forest[a] > forest[b]: # sizes are negative so if a > b then the size of a is less than b
        forest[b] += forest[a]
        forest[a] = b
        res[b] += res[a]
        res[a] = res[b]
    else:
        forest[a] += forest[b]
        forest[b] = a
        res[a] += res[b]
        res[b] = res[a]

for i in range(Q):
    q= tuple(map(int, input().split()))
    if len(q) == 3:
            merge(q[1], q[2])
    query, x = q[0], q[1]
    if query == 2:
        print(forest[find(x)]*-1)
    if query == 3: # only updates the tops
        print(res[find(x)])

print(forest)
print(res)
"""
4 5
1 2 1 0
1 1 2
1 1 3
2 1
2 3
3 3

"""