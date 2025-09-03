# https://dmoj.ca/problem/ccc14s3
# Ad Hoc ?!?!
# I see the problem, not continuously checking the branch, becuase multiple cars may come at once
import sys
from collections import deque
T = int(input())

for i in range(T):
    N = int(input())
    branch = deque([])
    next = 1
    cars = [0 for _ in range(N)]
    for i in range(N):
        cars[i] = int(input())
    cars = cars[::-1]
    for i in range(N):
        car = cars[i]
        # print(next, car, branch)
        if branch:
            while len(branch) > 0 :
                if (branch[0] == next):
                    next += 1
                    branch.popleft()
                else: break
        if car == next:
            next += 1
            if branch:
                while len(branch) > 0:
                    if(branch[0] == next):
                        next += 1
                        branch.popleft()
                    else: break

        else:
            branch.appendleft(car)


    b = False
    for i in range(len(branch)):
        if branch[i] == next:
            next += 1
        else:
            print("N")
            b = True
            break
    if b == False:
        print("Y")

"""
2
4
2
3
1
4
4
4
1
3
2

10
1 2 10 5 4 3 9 8 7 6

10
6 1 5 2 7 3 4 10 8 9
no
5
1 3 4 2 5
no
4
4 2 3 1
no
1 2 10 5 4 3 9 8 7 6
yes
4 1 5 3 2
no
5
3 1 2 5 4
yes

10
1 2 10 5 4 3 7 6 8 9
"""

