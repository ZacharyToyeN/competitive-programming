# https://codeforces.com/contest/1791/problem/F
# F. Range Update Point Query
import sys
input = sys.stdin.readline
t = int(input())

for i in range(t):
    n, q = map(int, input().split()) # q is queries
    nums = list(map(int, input().split()))
    for i in range(q):
        query = list(map(int, input().split()))
        if query[0] == 1:
            x, y = query[1]-1, query[2]-1
            summed = 0

            for i in range(x, y +1):
                summed = 0
                for j in str(nums[i]):
                    summed += int(j)
                nums[i] = summed
        else:
            print(nums[query[1]-1])

"""
3
5 8
1 420 69 1434 2023
1 2 3
2 2
2 3
2 4
1 2 5
2 1
2 3
2 5
2 3
9999 1000
1 1 2
2 1
2 2
1 1
1
2 1"""