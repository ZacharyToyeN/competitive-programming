# AHHHh dp my worst enemy
# I still don't understand well
# 2 inputs so no need for sys.stdin.readline

s1 = input()
s2 = input()

# assuming it's some 2d dp with finding the longest substring of s1 and s1 with a len of i, j
# So dp[i][j] = ???
# If s1[i - 1] == s2[j - 1] then the longest is dp[i-1][j-1] + 1
# else it's the longest between the previous 2 states where i was shorter by 1 and j was shorter by 1
# dp[0][i] is always 0
# dp[j][0] is always 0 because len of the string is 0 in both cases
dp = [[0 for _ in range(len(s2)+1)] for i in range(len(s1)+1)]
dps = [['' for _ in range(len(s2)+1)] for i in range(len(s1)+1)] # The dp string, keeps the substring I hope
# Base casee of 0
for i in range(1, len(s1)+1):
    for j in range(1, len(s2) + 1): # def no by trial and error. . .
        dp[i][j] = max(dp[i-1][j], dp[i][j-1]) # max(dp[i-1][j-1], dp[i-1][j], dp[i][j-1])

        # No way, wierd string tracker works
        if dp[i-1][j] > dp[i][j-1]: # same thing as dp array, keep it the same because the letters don't match
            dps[i][j] = dps[i-1][j]
        else: # Not sure if I need this but yea
            dps[i][j] = dps[i][j-1]

        if s1[i-1] == s2[j-1]:
            dp[i][j] = max(dp[i][j], dp[i-1][j-1] + 1)

            if dp[i-1][j-1] + 1 >= dp[i][j]: # If a new character is added then have the prev + new char = dps[i][j]
                dps[i][j] = dps[i-1][j-1] + s1[i-1] # String stuff

# It doesn't know what the substring is though so like uhhhhhhhhhhhhh might be a problem
# Big problem


# for i in dp: print(i)
# for i in dps: print(i)
print(dps[len(s1)][len(s2)])


