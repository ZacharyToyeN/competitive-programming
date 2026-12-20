n = int(input())
coins = list(map(float, input().split()))

# dp[i][j] is chance of j heads after i coins are thrown
dp = [[0.0]*(n+1) for i in range(n+1)]

dp[0][0] = 1
for i in range(n):
    for j in range(n):
        dp[i+1][j+1] += dp[i][j]*coins[i]
        dp[i+1][j] += dp[i][j]*(1-coins[i])
for i in dp:
    for j in i:
        print(f'{round(j,4)}\t',end='')
    print()
print(sum(dp[n][i] for i in range(n//2+1, n+1)))