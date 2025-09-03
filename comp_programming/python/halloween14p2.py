# https://dmoj.ca/problem/halloween14p2
# Stack?
# When leaves, pop the queue
# Else the best photo contains the new one or is the old value.
import sys
from collections import deque
input = sys.stdin.readline

# W is camera width
N, W = map(int, input().split())
qu = deque([])
cats = []
for event in range(N):
    query = input() # Stop printing random 0s thanks
    if query[0] == 'A':
        nothing, p, c = query.split() # p = width, c = val
        cats.append((int(p), int(c)))
        tot = 0 # Width
        cuteness = 0 # Value/Worth
        for i in range(len(cats)-1, -1, -1): # Loop until can't fit anymore, also -1 hurts me inside
            tot += cats[i][0]
            if tot > W:
                break
            cuteness += cats[i][1]
        if qu: # Max of the previous state, and the new state
            cuteness = max(cuteness, qu[0])
        qu.append(cuteness)
        print(qu[-1]) # Print the state


    else:
        cats.pop(-1)
        qu.popleft() # Revert 1 state
"""
5 100
A 100 10000
A 14 28
A 88 166
A 75 39
A 1 1000


"""