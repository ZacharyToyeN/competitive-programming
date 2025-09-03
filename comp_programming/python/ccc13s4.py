# https://dmoj.ca/problem/ccc13s4
# Graph BFS 1 way
# N = ppl in class, M = comp
# It seems im very stupid but the memory limit is so fricking high so it doesn't matter
# why are you printing mutliple times after breaking. I'm scared
# Time:  O(2(N + M)) M = edges N = nodes
# Mem :  O(2N*M+2M*N)

# Adjacency matrix might solve it wait that's only memeory

from collections import deque
import sys
input = sys.stdin.readline
N, M = tuple(map(int, input().split()))
# adj arr, where at the ith index it contains all people taller than i
# Eg. adj[2] contains all people taller than 2.
adj = [[False for _ in range(N + 1)] for _ in range(N + 1)]
rev_adj = [[False for _ in range(N + 1)] for _ in range(N + 1)] # The opposite directed edge of adj arr
# There should be a way to do this better
for i in range(M):
    # x is taller than y
    x, y = tuple(map(int, input().split())) # 1 way directed edges,
    adj[y][x] = True # sets the adjacency matrix
    rev_adj[x][y] = True

answer = "" # A break point value, stop running if br == true
# The problem, check if x > y
x, y = tuple(map(int, input().split())) # take input, unpacking
qu = deque([y]) # Create a queue, This is for the BFS

# Basic BFS
while qu:
    student = qu.pop() # Pop
    if adj[student][x] == True: # If y found x then x > y because it's finding the taller ppl
        answer = "yes" # Basically stop
        break
    for c, i in enumerate(adj[student]): # c = count, i is if there is a connection there
        if i == True:
            qu.append(c) # add the node to search

# BFS but on reverse adjacency array to find out if q > p
if not answer:
    qu = deque([y])
    while qu:
        student = qu.pop()
        if adj[student][x] == True: # If y found x then x < y
            answer = "no"
            break
    for c, i in enumerate(rev_adj[student]): # c = count, i is if there is a connection there
        if i == True:
            qu.append(c) # add the node to search
# Else unknown
if not answer:
    answer = "unknown"

print(answer)


# Test Case
# 10 3
# 8 4
# 3 8
# 4 2
# 3 2





"""
from collections import deque
import sys
input = sys.stdin.readline
N, M = tuple(map(int, input().split()))
# adj arr, where at the ith index it contains all people taller than i
# Eg. adj[2] contains all people taller than 2.
adj = [[] for _ in range(N + 1)]
rev_adj = [[] for _ in range(N + 1)] # The opposite directed edge of adj arr
# There should be a way to do this better
for i in range(M):
    # x is taller than y
    x, y = tuple(map(int, input().split())) # 1 way directed edges,
    adj[y].append(x) # adds to the adjacency array
    rev_adj[x].append(y)

answer = "" # A break point value, stop running if br == true
# The problem, check if x > y
x, y = tuple(map(int, input().split())) # take input, unpacking
qu = deque([y]) # Create a queue, This is for the BFS

# Basic BFS
while qu:
    student = qu.pop() # Pop
    for i in adj[student]: # Add all nodes
        if i == x: # If y found x then x > y because it's finding the taller ppl
            answer = "yes" # Basically stop
            break
        qu.append(i) # add the node to search

# BFS but on reverse adjacency array to find out if q > p
if not answer:
    qu = deque([y])
    while qu:
        student = qu.pop()
        for i in rev_adj[student]:
            if i == x: # If y found x then x < y
                answer = "no"
                break
            qu.append(i)
# Else unknown
if not answer:
    answer = "unknown"

print(answer)


# Test Case
# 10 3
# 8 4
# 3 8
# 4 2
# 3 2
"""
