# https://codeforces.com/contest/1791/problem/B
import sys
input = sys.stdin.readline

T = int(input())
for i in range(T):
    s = int(input())
    x = 0
    y = 0
    ans = "NO"
    for i in input()[:s]:
        if i == 'U': x += 1
        if i == 'D': x -= 1
        if i == 'L': y -= 1
        if i == 'R': y += 1
        if x == 1 and y == 1:
            ans = "YES"
            break
    print(ans)
    