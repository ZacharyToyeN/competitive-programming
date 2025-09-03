# https://dmoj.ca/problem/ccc09s3
# techinically could go on forever
# Bfs + dyanamic connectivity (I think that means add and remove edges)
import sys
import heapq as hq
input = sys.stdin.readline
# Why not have this in the input??? Big time waster if I had to copy this copy during a ccc
adj = [[],[6],[6],[4,5,6,15],[3,5,6],[3,4,6],[1,2,3,4,5,7],[6,8],[7,9],[8,10,12],[9,11],[10,12],[9,11,13],[12,14,15],[13],[3,13],[17,18],[16,18],[16,17],[],[],[],[],[],[],[],[],[],[],[],[],[],[],[],[],[],[],[],[],[],[],[],[],[],[],[],[],[],[],[],[]] # x,y < 50
query = 0
while query != 'q':
    query = input()[:-1]
    if query == 'i': # Add
        x, y = int(input()), int(input())
        adj[x].append(y)
        adj[y].append(x)
    if query == 'd':
        x, y = int(input()), int(input())
        adj[x].remove(y)
        adj[y].remove(x)
    if query == 'n':
        x = int(input())
        print(len(adj[x]))
    if query == 'f':
        x = int(input())
        visited = [0 for i in range(50)] # Friends
        visited[x] = None
        for i in adj[x]:
            visited[i] = None
            for j in adj[i]:
                if visited[j] == 0:
                    visited[j] = 1 # All friends of friends are 1
        print(sum([k for k in visited if k != None])) # Num of friends of friends
    if query == 's':
        x, y = int(input()), int(input())
        pq =[(0, x)]
        br, ans = False, "Not connected"
        vist = [False for i in range(50)] # visited array
        while pq:
            dist, node = hq.heappop(pq)
            for i in adj[node]:
                if vist[i] == True: continue
                if i == y:
                    br = True
                    ans = dist + 1
                vist[i] = True
                hq.heappush(pq, (dist + 1, i))
        print(ans)

