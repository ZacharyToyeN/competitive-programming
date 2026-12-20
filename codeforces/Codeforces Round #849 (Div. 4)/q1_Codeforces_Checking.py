# https://codeforces.com/contest/1791/problem/A
import sys
input = sys.stdin.readline
for i in range(int(input())):
    if input()[0] in 'codeforces':
        print("YES")
    else:
        print("NO")