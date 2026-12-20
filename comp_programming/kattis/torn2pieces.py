# https://open.kattis.com/contests/i59dq2/problems/torn2pieces
from collections import deque 

n = int(input())
a = [input().split() for i in range(n)]
s,e=input().split()
h = dict()
for i in range(n):
    if(a[i][0] not in h): h[a[i][0]] = set()
    for j in a[i][1:]:
        h[a[i][0]].add(j)
        if(j not in h): h[j] = {a[i][0]}
        else: h[j].add(a[i][0])

q = deque([s])
ptr = 0
path = dict()
path[s] = s
while(q):
    n = q.pop()
    if n in h:
        for i in h[n]:
            if(i not in path):
                path[i] = path[n] + " " + i
                q.append(i)

if(e in path): print(path[e])
else: print("no route found")
# print(h, path)

"""
6
A B D E G
B A C D E F G
C B D E F G
E B C D A F G
F B C D E G
G B C D E F A
F A


"""