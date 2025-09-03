# https://codeforces.com/contest/1791/problem/C

import sys
input = sys.stdin.readline

t = int(input())
for i in range(t):
    n = int(input())
    s = input()[:-1]
    for i in range(n>>1):
        if s[0] != s[-1]:
            s = s[1:-1]
    print(len(s))