# More dp with floating point (>⌓<｡)
# Yep it's more 2d dp and that means I fail, maybe 1d?
# I guess it's the average time to eat the up to and including the ith sushi
# just need to know % chance to get 0 right? but there are 1s, 2s and 3s and 0s so do I need 4d dp?
# finding probability might be find but expected value?
# Time to go learn about expected value
import sys
input = sys.stdin.readline

N = int(input())
nums = list(map(int, input().split()))
a = nums.count(1) # Have how many of each sushi exist
b = nums.count(2) # There are b plates with 2 pieces
c = nums.count(3) # there are c plates with 3 pieces
# Could be done in 1 sweep. . .
d = 0 # number of 0s

dp = [[[0 for i in range(N + 2)] for j in range(N + 2)] for k in range(N + 2)] # 3d dp and keep track of 0s using n and a + b + c
# Looked at a explaination for the problem and i'm still confused
# dp[i][j][k] = i = number of 1s, j = number of 2s, and k = number of 3s, N - (i+j+k) = number of 0s
# N = 300 with a time limit of 1s means that 3d dp is possible

# I'll do probability of ending up in a certain state first, then expected value accounting for 0s later
# 1s and 2s can increase but 3s will never increase
dp[a][b][c] = 1 # Base case, as you will always have this when you start
for k in range(N, 0, -1): # Max of c
    for j in range(N, 0, -1): # There are a max of a + b plates of 2
        for i in range(N, 0, -1): # There are a max of a + b + c plates of 1
            # dp[i][j][k] = something soemthing something
            if i: # Take one from a plate of 1 
                dp[i-1][j][k] += dp[i][j][k] * i / (i + j + k) # Should be right?
            if j: # Take one from a plate of 2
                dp[i+1][j-1][k] += dp[i][j][k] * j / (i + j + k) # probablitliy
            if k: # Take one from a plate of 3
                dp[i][j+1][k-1] += dp[i][j][k] * k / (i + j + k)
print(dp)
print(dp[0][0][0])