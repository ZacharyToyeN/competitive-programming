# https://dmoj.ca/problem/ccc13s2

import sys
input = sys.stdin.readline

max_weight = int(input())
N = int(input())
tot_weight = 0
cars = 0
trains = []
for train in range(N):
     trains.append(int(input()))

for i in range(N):
    tot_weight += trains[i]
    if i >= 4:
        tot_weight -= trains[i]
    if tot_weight > max_weight:
        print(cars)
        break
    cars += 1
else:
    print(cars)
"""
100
6
50
30
10
10
40
50
"""