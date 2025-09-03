# https://dmoj.ca/problem/ccc07s4

# DP + graph theory
import sys
# Same thing as ccc00s4 golf I assume
# How many ways are there to get to the ith place working from the end to the staert
# all_data = sys.stdin.read().split('\n')[:-1]
all_data = ['4', '1 2', '1 4', '2 3', '2 4', '3 4', '0 0', ''][:-1]
N = int(all_data[0])
adj = [[] for _ in range(N + 1)]
for i in all_data[1:]:
    x, y = tuple(map(int, i.split())) # x < y
    if x == y: continue
    adj[y].append(x)
dp = [0 for _ in range(N + 1)]
dp[1] = 1
for i in range(N + 1):
    for j in adj[i]:
        dp[i] += dp[j]
print(dp[N])

# (1,2,3,4) (1,2,4) (1,4)
# DP state = dp[i]
#