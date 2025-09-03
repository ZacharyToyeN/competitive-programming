# Find 3 odd or 1 odd, 2 even
T = int(input())

for i in range(T):
    N = int(input()) # arr len
    arr = tuple(map(int, input().split()))
    odds = []
    evens = []
    fail = True
    for j in range(N):
        if arr[j] % 2 == 1:
            odds.append(j + 1)
        else:
            evens.append(j + 1)
        if len(odds) >= 3:
            print("YES")
            print(odds[0], odds[1], odds[2])
            fail = False
            break
        if len(evens) >= 2 and len(odds) >= 1:
            print("YES")
            print(evens[0],evens[1], odds[0])
            fail = False
            break
    if fail == True:
        print("NO")
"""
6
3
1 1 1
4
1 1 2 2
3
1 2 3
5
1 4 5 1 2
4
2 6 2 4
5
5 6 3 2 1
"""

