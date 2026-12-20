# n=int(input())
# MN = 100000
# p = [True]*MN
# for i in range(2,MN,1):
#     if MN <= i*i: break
#     if(p[i]):
#         for j in range(i+i,MN,i):
#             p[j]=False
# primes = []
# for i in range(2, MN):
#     if(p[i]): primes.append(i)


# def solve(f):
#     ptr = 0
#     newfacts = []
#     while(f != 1):
#         if(ptr == len(primes)): break
#         while(f % primes[ptr] == 0):
#             newfacts.append(primes[ptr])
#             f /= primes[ptr]
#         if(f==1): break
#         ptr += 1
#     return newfacts

# facts = solve(n)
# # print(facts)
# tot = 0
# while facts:
#     newfact = []
#     for i in facts:
#         if i == 3 or i == 2: tot += i
#         else:
#             newfact.extend(solve(i-1))
#             tot += 1
#     # print(facts, tot)
#     facts = newfact
#     # print(facts)

# conTot = 0
# val = {1: 1, 2:2, 3:3, 4:4, 5:5, 6:5, 7:6, 8:6, 9:6, 0: 7}
# for i in str(n):
#     i = int(i)
#     conTot += val[i]
# print(conTot, tot)
# print(min(conTot, tot))
import math
from collections import defaultdict
n = int(input())
dp = [2**31-1] * (100000+4)
dp[1] = 1
m=defaultdict(list)
m[1].append(1)
for i in range(2, n+1):
    dp[i] = dp[i-1]+1

    for a in range(2, math.isqrt(i) + 1):
        if i % a == 0:
            dp[i] = min(dp[i], dp[a] + dp[i // a])

    s = str(i)
    for a in range(1, len(s)):
        if s[a] != '0':
            dp[i] = min(dp[i], dp[int(s[:a])] + dp[int(s[a:])])


print(dp[n])


"""
2*5 = 10
1+3*3*11


"""