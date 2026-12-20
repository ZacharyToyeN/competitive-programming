# https://open.kattis.com/contests/cxybgo/problems/getshorty

n, m = list(map(int, input().split()))
adj = [[]]*n
for i in range(m):
    a, b, v = list(map(float, input().split()))
    adj[a].append((b, v))
    adj[b].append((a, v))
    