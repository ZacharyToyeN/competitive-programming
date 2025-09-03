# Explained by Balint but like do I understand? No
# More comments means less understanding
# 2D dp with floating point precision, I think that python can do that. . . 0.1 + 0.2 = 3.000000000004 oh
import sys
input = sys.stdin.readline

N = int(input())
# dp[i][j], i = the number of head, j = having up to the jth coin, and dp[i][j] = proabablilty of geting i heads with having up the the jth coin
dp = [[0 for i in range(N + 1)] for i in range(N + 1)] # ( ・⌓・｀)
# With 0 coins, it's 0 probability of any number of heads because like . . . yea no coins = no heads
coins = list(map(float, input().split()))

# Chance of getting 0 heads
dp[0][0] = 1
for i in range(1, N+1):
    dp[0][i] = dp[0][i-1] * (1 - coins[i-1])
# Set up bottom row first because it has something to do with dp[i-1][j] and dp[i][j-1] ???
for i in dp:print(i)

for i in range(1, N+1): # For every row
    for j in range(i, N+1): # for every column in that row
        dp[i][j] = dp[i][j - 1] * (1 - coins[j-1]) + dp[i-1][j - 1] * coins[j-1] # coins indexing from 0, while dp indexing from 1, why did I do this to myself?

        # Not sure how to use the row above yet, using row above for tails? not sure
        # Top

# If you have less coins than head then it's 0% chance cause well duh
# So
 
# chance of getting 0 heads
#0\numbers
#00\numbers
#000\numbers

"""
i, up to the ith coin
j, j heads
        coins
h   0   0   0   0
e   0   0   0   0
a   0   0   0   0
d   0   0   0   0
s
"""

for i in dp:
    for j in i:
        print(f'{round(j,4)}\t',end='')
    print() # Hm ah yes I love a 566% of getting 2 heads

total = 0
for i in range(N, N // 2, -1): # more than N heads
    total += dp[i][N] # Final percentage to get Heads, uhhh doesn't seem right
print(total)

"""
1       0.0     0.0     0.0     0.0     0.0
0.58    0.42    0.0     0.0     0.0     0.0
0.5742  0.4216  0.0042  0.0     0.0     0.0
0.333   0.4857  0.1795  0.0018  0.0     0.0
0.0033  0.3346  0.4826  0.1777  0.0017  0.0
0.0019  0.1954  0.4204  0.3058  0.0757  0.0007

"""