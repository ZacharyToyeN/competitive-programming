import sys
from math import sqrt
input = sys.stdin.readline

fibs = [1, 1]
# fibs = [1, 1, 2, 3, 5, 8, 13, 21, 34, 55, 89, 144, 233, 377, 610, 987, 1597, 2584, 4181, 6765, 10946, 17711, 28657, 46368, 75025, 121393]
while fibs[-1] < int(1e5 + 1):
    fibs.append(fibs[-2] + fibs[-1])
new_fibs = []

for i in fibs: # composite numbers only
    for j in range(2, int(sqrt(i)+1)):
        if i%j == 0:
            new_fibs.append(i)
            break


for i in range(int(input())):
    n = int(input())
    if n in new_fibs:
        print("YES")
    else:
        print("NO")

