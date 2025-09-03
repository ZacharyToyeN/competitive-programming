# DP practice +
import sys
input = sys.stdin.readline
N, K = tuple(map(int, input().split()))
stones = tuple(map(int, input().split()))
dp = [float('inf') for _ in range(N)]

for i in range(K):
    if i >= N:
        break
    dp[i] = abs(stones[0] - stones[i])

for i in range(K, N):
    smallest = float('inf')
    for j in range(1, K+1):
        past = abs(stones[i] - stones[i - j]) + dp[i - j]
        if past < smallest:
            smallest = past
    dp[i] = smallest

print(dp[-1])
