# dp! omg its 1k x 1k
for _ in range(int(input())):
    n = int(input())
    a = [list(map(int, input().split())) for i in range(n)]
    plot = [[0 for i in range(1002)] for j in range(1002)]
    dp = [[0 for i in range(1002)] for j in range(1002)]
    for i, j in a:
        plot[i][j] += 1

    b = 0
    for i in range(1000,-1,-1):
        for j in range(1000,-1,-1):
            dp[i][j] = max(dp[i+1][j], dp[i][j+1]) + plot[i][j]
            b = max(b,dp[i][j])
    print(b)