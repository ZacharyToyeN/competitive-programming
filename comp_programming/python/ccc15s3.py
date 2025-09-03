# Only get 6/15 on ccc grader for some reason
# https://dmoj.ca/problem/ccc15s3
# dsu??
import sys
sys.setrecursionlimit(int(1e5)+5)
input = sys.stdin.readline
G = int(input()) # Number of Gates
P = int(input()) # number of planes
gates = [_ for _ in range(G + 1)] # dsu

# Path comp
def find(a):
    if gates[a] == a:
        return a
    gates[a] = find(gates[a])
    return gates[a]

# def merge(a, b):
#     a, b = find(a), find(b)
#     if a != b: gates[a] = b

landed = 0
for plane in range(P):
    maxg = int(input()) # Max gate
    if gates[maxg] == maxg: # Adds a node to the dsu
        gates[maxg] -= 1
        landed += 1
    else:
        min = find(maxg)
        if min <= 0:
            break
        landed += 1
        gates[min] -= 1

print(landed)




"""
# Navie approch
import sys
input = sys.stdin.readline
G = int(input()) # Number of Gates
P = int(input()) # number of planes
gates = [False for _ in range(G + 1)]
landed = 0
br = False
for plane in range(P):
    maxg = int(input()) # Max gate
    while gates[maxg] == True and maxg >= 0:
        maxg -= 1
        if maxg <= 0:
            br = True
            break
    if br == True:
        break
    gates[maxg] = True
    landed += 1

print(landed)

# TEST CASE:
# 4
# 3
# 4
# 1
# 1
# OUTPUT: 2
"""
