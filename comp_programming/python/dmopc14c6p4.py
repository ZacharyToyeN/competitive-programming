# https://dmoj.ca/problem/dmopc14c6p4
# Becoming greedy
# I need to stop failing 10p problems
import sys
from math import ceil
input = sys.stdin.readline
N, M, H = map(int, input().split())
arr = [int(input()) for i in range(N)]
# Work backwards incrementing the bus to make sure it's within H
tot = 0
for i in range(N - 2, -1, -1): # Why N - 2, to -1 not sure. . . but i comes out as 0. . .
    if abs(arr[i + 1] - arr[i]) > H:
        tot_time = ceil(abs(arr[i + 1] - arr[i]-H) / M)
        tot += tot_time
        arr[i] += tot_time * M
print(tot)