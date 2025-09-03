# https://codeforces.com/contest/1791/problem/D

# Sliding window !
import sys
input = sys.stdin.readline

t = int(input())
for i in range(t):
    chars1, chars2 = [0 for i in range(26)], [0 for i in range(26)]
    s = int(input())
    string = input()[:-1]
    for i in string:
        chars2[ord(i) - ord('a')] += 1
    maxi = 0
    for i in string:
        chars1[ord(i) - ord('a')] += 1
        chars2[ord(i) - ord('a')] -= 1
        tot = len([i for i in chars1 if i != 0]) + len([i for i in chars2 if i != 0])
        if maxi < tot:
            maxi = tot
    print(maxi)