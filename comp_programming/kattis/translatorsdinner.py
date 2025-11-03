# Not my solution
import sys
sys.setrecursionlimit(1 << 25)

N, M = map(int, input().split())
adj = [[] for _ in range(N)]
for tid in range(M):
    a, b = map(int, input().split())
    adj[a].append((b, tid))
    adj[b].append((a, tid))

if M % 2 == 1:
    print("impossible")
    exit()

visited_edge = [False] * M
pairs = []

def dfs(u: int, parent_eid: int) -> int:
    pending = -1
    for v, eid in adj[u]:
        if visited_edge[eid]:
            continue
        visited_edge[eid] = True
        child = dfs(v, eid)
        if child != -1:
            if pending == -1:
                pending = child
            else:
                pairs.append((pending, child))
                pending = -1

    if parent_eid == -1:
        return pending
    if pending == -1:
        return parent_eid
    pairs.append((pending, parent_eid))
    return -1

for u in range(N):
    if any(not visited_edge[eid] for _, eid in adj[u]):
        if dfs(u, -1) != -1:
            print("impossible")
            exit()

if len(pairs) != M // 2:
    print("impossible")
    exit()

for a, b in pairs:
    print(a, b)