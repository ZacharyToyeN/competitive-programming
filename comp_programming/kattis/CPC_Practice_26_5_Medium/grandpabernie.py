# https://open.kattis.com/contests/cxybgo/problems/grandpabernie

n = int(input())
a = [input().split() for i in range(n)]
d = {}
for c, y in a:
    y = int(y)
    if(c not in d):
        d[c] = [y]
    else:
        d[c].append(y)

for k in d:
    d[k].sort()

q = int(input())
for i in range(q):
    c, k = input().split()
    print(d[c][int(k)-1])
# print(d)
'''
7
a 100000
b 2
b 3
c 4
a 9
a 1
a 1
5
a 1
b 1
b 2
c 1
a 3


'''