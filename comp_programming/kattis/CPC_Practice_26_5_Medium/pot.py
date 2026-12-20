# https://open.kattis.com/contests/cxybgo/problems/pot

n = int(input())
arr = [input() for i in range(n)]
t=0
for i in arr:
    t += int(i[:-1]) ** int(i[-1])
print(t)
