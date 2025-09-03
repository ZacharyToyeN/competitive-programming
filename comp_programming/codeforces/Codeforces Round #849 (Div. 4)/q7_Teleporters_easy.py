#https://codeforces.com/contest/1791/problem/G1

import sys
input = sys.stdin.readline

t = int(input())
for i in range(t):
    n, c = map(int, input().split())
    tel = list(map(int, input().split()))
    for i in range(n):
        tel[i] += i + 1
    tel = sorted(tel)
    out = 0
    while out < len(tel):
        if tel[out] > c: break
        c -= tel[out]
        out += 1
    print(out)
