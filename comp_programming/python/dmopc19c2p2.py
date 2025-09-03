# https://dmoj.ca/problem/dmopc19c2p2
# Wow wow wow
# solving problems lets you recognize questions
# Only if I was good enough for more advanced questions :(
import sys
input = sys.stdin.readline

N, M = map(int, input().split())
arr = []
dp  = [[0 for i in range(M)] for _ in range(N)]
for i in range(N): arr.append(list(map(int,input().split())))

for i in range(N):
    for j in range(M):
        if i == 0 and j == 0:
            dp[i][j] = arr[i][j]
        if i == 0:
            dp[i][j] = arr[i][j] + dp[i][j - 1]
            continue
        if j == 0:
            dp[i][j] = arr[i][j] + dp[i - 1][j]
            continue
        dp[i][j] = arr[i][j] + min(dp[i - 1][j], dp[i][j - 1])

print(dp[N - 1][M - 1])
