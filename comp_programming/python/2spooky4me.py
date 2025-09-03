# woss 2022j4 lite
# Harder limits but half the problem is gone
# Balint said to do this one first
"""
import sys
input = sys.stdin.readline
# N is decorations, L is len of street, S is Max spooky
N, L, S = tuple(map(int,input().split()))
spooky = [0 for _ in range(L + 2)] # Not using the 0th index because the hallway is 1 - N

for i in range(N):
    a, b, s = map(int,input().split())
    # print(spooky)
    spooky[a] += s
    spooky[b + 1] -= s
cur = 0
max = 0
for exit in range(1, L + 1):
    cur += spooky[exit]
    if cur > max:
        max = cur
    spooky[exit] = cur
tot = 0
for i in spooky[1:-1]:
    if i < S:
        tot += 1
# print(spooky)
print(tot)


# 3 100 10
# 20 59 4
# 30 69 4
# 40 79 4

"""

# Ok not storing all the values
# Hope sorting on 20 000 isn't too long
import sys
input = sys.stdin.readline
# N is decorations, L is len of street, S is Max spooky
N, L, S = tuple(map(int,input().split()))
updates = []
for i in range(N): # Line sweep or smt
    a, b, s = map(int,input().split())
    updates.append((a, s))
    updates.append((b + 1, s * -1))

updates = sorted(updates, key=lambda x:x[0]) # Sort updates
tot = 0 # Total houses that can be visited
spook = 0 # spooky value of each house
place = 0 # Which house it's at
for house, update in updates: # Const time execpt for updates
    if spook < S: # This causes a problem with the end i think
        tot += house - place
    spook += update
    place = house

# From the last update to L
house, update = updates[-1]
if spook < S:
    tot += L - house # From last update to the end of the street


print(tot)

# # Ok not storing all the values
# # Hope sorting on 20 000 isn't t0o long
# import sys
# input = sys.stdin.readline
# # N is decorations, L is len of street, S is Max spooky
# N, L, S = tuple(map(int,input().split()))
# pq = []
# for i in range(N):
#     a, b, s = map(int,input().split())
#     pq.append((a, s))
#     pq.append((b + 1, s * -1))

# pq = sorted(pq, key=lambda x:x[0])
# tot = 0
# spook = 0
# cnt = 0
# for i in range(L):
#     if cnt < len(pq):
#         if i == pq[cnt][0]:
#             spook += pq[cnt][1]
#             cnt += 1
#     if spook < S:
#         tot += 1
# print(tot)