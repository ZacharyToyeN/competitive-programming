# https://cses.fi/problemset/task/3359
# Fails
from collections import deque
n = int(input())
arr = [input() for _ in range(n)]
s = [["z" for _ in range(n)] for _ in range(n)]
s[0][0] = arr[0][0]
q = deque()
q.append(0)
while(len(q)):
    num = q.popleft()
    x = num // n
    y = num % n
    if (x+1 < n):
        if s[x+1][y] > s[x][y] + arr[x+1][y]:
            s[x+1][y] = s[x][y] + arr[x+1][y]
            q.append((x+1)*n+y)
    if (y+1 < n):
        if s[x][y+1] > s[x][y] + arr[x][y+1]:
            s[x][y+1] = s[x][y] + arr[x][y+1]
            q.append((x*n+y+1))
print(s[n-1][n-1])