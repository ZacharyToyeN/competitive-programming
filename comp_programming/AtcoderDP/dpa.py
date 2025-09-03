# https://dmoj.ca/problem/dpa
# Praticing DP problems
N = int(input())
stones = tuple(map(int, input().split()))
dp = [0 for i in range(N)]
dp[1] = abs(stones[1] - stones[0])

for i in range(2, N):
    first = abs(stones[i] - stones[i - 1]) + dp[i - 1]
    second = abs(stones[i] - stones[i - 2]) + dp[i - 2]
    dp[i] = min(first, second)

print(dp[-1])