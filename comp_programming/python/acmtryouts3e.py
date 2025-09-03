# https://dmoj.ca/problem/acmtryouts3e
# BFS but subtract longest route
# 64 M kinda low, no memory for pypy?
# dmoj gods give me some more time pls
# Welp no passes in python >⌓<｡
from collections import deque
import sys
input = sys.stdin.readline

M = int(input())
for _ in range(M): # For ever mall
    R, C = map(int, input().split())
    graph = []
    for i in range(R): # N^2 so 10000 ops
        next_row = list(input())
        for c, thing in enumerate(next_row):
            if thing == 'C':
                car = (i, c) # Find the car
        graph.append(next_row)
    qu = deque([car])
    dist = [[float('inf') for _ in range(C+1)] for i in range(R+1)] # Distance array
    dist[car[0]][car[1]] = 0 # Set the car's distance to 0
    # Find distance to each store, double it, subtract the longest one, and multiple the number of stores by 60
    tot_dist = 0
    farthest = float('-inf')

    while qu: # BFS
        x, y = qu.pop()
        next = []
        # Remove square that can't be reached, out of bounds or a wall
        # Make sure each movement is within bounds (eg. not x = 0, y = -1)
        if y > 0: # Left is possible
            next.append((0, -1))
        if y < C - 1: # Right is possible
            next.append((0, 1))
        if x < R - 1: # Down is possible
            next.append((1, 0))
        if x > 0: # Up is possible
            next.append((-1, 0))

        # Add each square, and update distance array
        for move_x, move_y in next:
            if graph[x + move_x][y + move_y] == '#': continue # Wall
            if dist[x + move_x][y + move_y] != float('inf'): continue # Already seen, don't add to the queue AGAIN
            dist[x + move_x][y + move_y] = dist[x][y] + 1 # Set the distance to whatever the last distance was + 1
            if graph[x + move_x][y + move_y] == 'S': # Found a store
                tot_dist += (2 * (dist[x][y] + 1)) + 60 # Increase total distance, +60 for num of stores
                if dist[x][y] + 1 > farthest: # Keep track of the farthest store to subtract later
                    farthest = dist[x][y] + 1
            qu.append((x + move_x, y + move_y)) # Append the next square

    print(tot_dist - farthest)

"""
2
4 4
..S#
.##C
....
S.#S
1 5
SSCSS


"""