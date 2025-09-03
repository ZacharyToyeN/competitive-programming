# 2d dp, I really dont know anything about how to solve more complex questions like this
# Like sure split it into smaller and smaller subproblems but like ???

# N = number of items, W = max weight
N, W = map(int, input().split())
# 2d matrix, where the ith row assumes that we only have items 1 - i
# Then the jth column assumes that the bp's W is j
items = []
for _ in range(N): items.append(list(map(int, input().split()))) # Weight, Value
dp = [[0 for _ in range(W + 1)] for _ in range(N + 1)]

for i in range(1, N + 1): # item
    for j in range(1, W + 1): # max weight
        maxWithout = dp[i - 1][j] # Max  value without current item
        maxWith = 0 # Max value with current item
        curWeight = items[i - 1][0] # weight of item
        if j >= curWeight:
            maxWith = items[i - 1][1] + dp[i - 1][j - curWeight] # Make the bp full
        dp[i][j] = max(maxWith, maxWithout)



for c, i in enumerate(dp): print(items[c - 1],'\t',i)
print(dp[N][W])


"""
6 15
6 5
5 6
6 4
6 6
3 5
7 2
"""