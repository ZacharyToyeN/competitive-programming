# https://dmoj.ca/problem/dmopc18c2p4
# sliding window
# . . . ahhhhhhhhhhhhhhhhhhhhhhhhhhhhhh
import sys
input = sys.stdin.readline


l = r = 0 # Left and right of the sliding window
N, M = map(int, input().split())
nums = list(map(int, input().split()))
nums.append(0) # because it's non inclusive on the right side and I'm too lazy to make it inclusive
tot = 0
minimum = float('inf')
# non-Inclusive on the right side if indexing starts at 0
# [l-r)
while r < N + 1:
    print(l, r)
    if tot >= M:
        tot -= nums[l]
        l += 1
    else:
        tot += nums[r]
        r += 1

    print("TOTAL",tot)
    if tot >= M and r - l < minimum:
        minimum = r - l
if minimum == float('inf'):
   print(-1)
else:
    print(minimum)

