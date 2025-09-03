# https://dmoj.ca/problem/dmopc14c2p3
# Practice being greedy ig and estimating time
import sys
input = sys.stdin.readline
# Assign lowest energy saw to high len log
# Takes O(NlogN)? because sorting 2NLogN + N
N = int(input())
saw = sorted(list(map(int, input().split())))
log = sorted(list(map(int, input().split())), reverse=True)
tot = 0
for i in range(N):
    tot += saw[i] * log[i]
print(tot)