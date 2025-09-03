# https://dmoj.ca/problem/noi02p1
# 16 MB is uh kinda low
# can store 6, 30 000 3 element lists MAX

# Dsu + storing number of elements between it and the head of the column
# if [0] is negative then it's size and the second number is the number of ships in the column
# Else it's the ship ahead and it's position in the column
import sys
sys.setrecursionlimit = (3e4)
dsu = [-1 for i in range(30001)]
dist = [0 for i in range(30001)]
# Path comp
def find(a):
    if dsu[a] < 0:
        return a, dist[a] # Return place, distance from node
    # print('dis',dsu[:5],'\n   ',dist[:5])
    x, y = find(dsu[a])
    dsu[a] = x
    dist[a] += y + 1 # Add 1 distance, = or += idk
    # The line above has to be something different
    # Needs to account for if a merge has already been done, then it must maintain it's value and add the previous value
    # It's adding too much
    # There's probably a for loop somewhere 
    return dsu[a], dist[a] # final return


def merge(i, j):
    i, j = find(i)[0], find(j)[0]
    if i == j: return
    dsu[i] += dsu[j] #  can't use merge by size because of rescistions
    dsu[j] = i


T = int(input())
for i in range(T):
    print(dsu[:5],'\n',dist[:5],sep='')
    q, a, b = input().split()
    a, b = int(a), int(b)
    if q == 'M':
        merge(a, b)
    if q == 'C':
        x, y = find(a)[0], find(b)[0]
        if x != y:
            print("-1")
        else:
            print(abs(dist[a] - dist[b]))
print(dsu[:5],'\n',dist[:5],sep='')
"""
4
M 2 3
C 1 2
M 2 4
C 4 2

"""

"""
5
M 2 3
M 3 4
M 1 2
C 1 4
C 3 2

"""
# should be 1 - 2 - 3 - 4
# so  3
# and 1