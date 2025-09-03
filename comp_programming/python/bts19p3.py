# https://dmoj.ca/problem/bts19p3
# Binary search ish, idk
# Create a logM(n) function?
import sys
import math
input = sys.stdin.readline
n = int(input())
m = int(input()) # Useless?
cnt = 1
while 1:
    print(pow(m, cnt))
    if pow(m, cnt) >= n:
        break
    cnt += 1
print(cnt)