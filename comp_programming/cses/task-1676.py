import sys
sys.setrecursionlimit(int(1e5)+5)
input = sys.stdin.readline
# N is cities, M is roads
N, M = map(int, input().split())
components = N
dsu = [-1 for _ in range(N + 1)]
print(len(dsu))
def find(a):
    if dsu[a] < 0:
        return a
    dsu[a] = find(dsu[a])
    return dsu[a]

def merge(a, b, max):
    a, b  = find(a), find(b)
    if a == b:
        return None
    if dsu[a] > dsu[b]: a, b = b, a
    dsu[a] += dsu[b]
    if dsu[a] * - 1 > max:
        max = dsu[a] * -1
    dsu[b] = a
    return max
max = 0
for i in range(M):
    a, b = map(int, input().split())
    t = merge(a, b, max)
    if t:
        max = t
        components -= 1
    print(components, max)

"""
10 9
8 9
7 8
2 3
9 10
1 2
4 5
3 4
5 6
6 7
"""