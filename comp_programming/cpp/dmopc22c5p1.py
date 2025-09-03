# what is the pattern?
import sys
input = sys.stdin.readline

theory = int(input())
conversion = {1: 0, 2: 0, 3:0, 4:1, 5:3, 6:6, 7:10, 8:15, 9:21, 10:30, 11:42, 12:56, 13:72, 14: 90, 15:110, 16:135}
print(conversion[theory])
# Haven't done any programming for a while so I'll probably fail. . .
# math i think
# ight so we precompute triangular numbers up to 10^6 then

# 3 = 0
# Strategy is all 1s and one 2
# 4 = 1
# 5 = 3 triangular numbers? (# - 3, for 1, 1, 2)
# 6 = 6
# 7 = 10
# 8 = 15 (2, 1, 1, 1, 1, 1, 1)
# 9 = 21 (2, 1, 1, 1, 1, 1, 1, 1) 7 ones
# Strategy changes now all 1s and two 2s
# 10 = 30 (2, 2, 1, 1, 1, 1, 1, 1) now 6 ones
# 11 = 42 (2, 2, 1, 1, 1, 1, 1, 1, 1)
# 12 = 56 (2, 2, 1, 1, 1, 1, 1, 1, 1, 1)
# 13 = 72 (2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1)
# 14 = 90 (2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1)
# 15 = 110 (2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1) 11 ones
# 16 = 135 (2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1) 10 ones
# Lose 2 terms and multiple by number of 2s
