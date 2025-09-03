# https://dmoj.ca/problem/ccc17s2

N = int(input())
arr = sorted(list(map(int, input().split())))
if N % 2 == 0:
    low  = arr[:N // 2]
    high = arr[N // 2:]
else:
    low  = arr[:N // 2 + 1]
    high = arr[N // 2 + 1:]

for i in range(len(arr)):
    if low:
        print(low[-1], end=" ")
        low.pop(-1)
    if high:
        print(high[0], end=" ")
        high.pop(0)


"""
8
10 50 40 7 3 110 90 2
"""