# https://dmoj.ca/problem/dmpg17b5

# Wonder if line sweep works
# Might MLE because of 10e6
import sys
input = sys.stdin.readline

N = int(input())

ls = [0 for _ in range(int(10e6 + 1))] # Not using the last index, just so for loop doesn't explode
for i in range(N):
    # p = points, m = minutes
    m, p = map(int, input().split())
    ls[m] = max(p, ls[m])
cur = 0
for i in range(len(ls)):
    ls[i] = max(cur, ls[i])
    cur = ls[i]

Q = int(input())
for _ in range(Q): print(ls[int(input())])

"""
2
180 1000
180 500
2
178
300
"""