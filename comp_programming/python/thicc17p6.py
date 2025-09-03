# https://dmoj.ca/problem/thicc17p6
# 2023-01-26
# 15p so that means I fail
# How did I get here? https://dmoj.ca/problem/dmopc14c4p6

# Must be polynomial because N can be 200 000, and 2^200 000 doesn't work
# the more i think about this isn't it NP?
# BFS would be n * 2^n * n(number of starts)

# Idea: Adjacency array + ok so minimum spanning tree doesn't work

# New Idea: modified dijkstra's with a bitmask to repersent all visited nodes. Doesn't work

# Perhaps there's an idea with MST + dijkstra's


# THIS=============================================================================================
# Dijkstra's that first looks for keep looking for the closest unvisited node, greedily and finds the shortest path to it
# Then moves on to the next closest node?
# This might be it, but how to determinte the closest node (that's unvisited, but that's easy)
# Keep calling dijkstra's on the closest node that's not been visited, but. . .
# it's ( V^2 * logV ) * V (num of nodes) * V (num of starts there can be)
# V^4 *logV * V^2 is uh about 1.6e21, what kind of algorithm runs under 10e7-8?
# ===============================================================================================
# After note: this works on any connected graph I believe, not just MSTs

# Ok so more optimtal solution
# Add in all missing edges eg (there is no edge from e1 to e3 but there is a edge for e1 to e2 to e3, add a edge from e1 to e3 with a dist of (e1,e2) + (e2, e3))
# Then run dijkstra's to the closest node over and over until all nodes are reached


# Floyd-Warshall algorithm to get minimum distance for every pair of nodes. then make a complete graph? not sure how to find out
# total cost because of going back through edges you can't just count the total of all edges

# for i in adj arr if len(i) == T: then it's a starting point


#2023-01-28
# It's TSP on a MST,
# It's always a minimum spanning tree because N - 1 edges (can't read)
# making things much simpler
# 2 * (len of all edges in MST) - longest path from start in tree.

#2023-02-01
# Balint R suggested a method to solve ccc16s3, passing easily with 0.438s max on 100k nodes, this method isn't neccessacy  (I think) but
# I have an idea of what to do now
# I need to not sort it because 2e5^2 is way too much time. . . It's a different algorithm

# Jan 26th 2023
# V^4 *logV * V^2 * (2 * V * LogV) attempt, run dijkstra's for every node, for every starting point (also some sorting)


# Feb 1st 2023
# 1/2 complete      dijkstra's N times + sorting
# Time Complexity is (N^2*log(N)*N) + N*log(N)
# N^3 * log(N) + N * log(N)

import sys
import heapq


input = sys.stdin.readline
# N is number of nodes, T is starting has T tunnels
all_data = ['6 3', '1 3 1', '2 3 1', '3 4 3', '4 5 2', '4 6 2']
# N, T = map(int, input().split())
N, T = map(int, all_data[0].split())
adj = [[] for _ in range(N + 1)] # at the ith index, i is connected to x for the cost of c (x, c) CONNECTION, COST
total_distance = 0
for i in range(N - 1):
    # a, b, c = map(int, input().split())
    a, b, c = map(int, all_data[i + 1].split())
    total_distance += c
    adj[a].append((b, c))
    adj[b].append((a, c))

starts = []
for i in range(len(adj) - 1):
    if len(adj[i + 1]) == T:
        starts.append(i + 1)


def dijkstra(start):
    # print("START: ", start)
    dist = [float('inf') for _ in range(N + 1)]
    dist[start] = 0
    pq = []
    heapq.heappush(pq, (start, 0))
    while pq:
        # print("PQ",pq)
        city, cost = heapq.heappop(pq)
        if dist[city] < cost: continue
        for next_city, next_cost in adj[city]:
            tot_cost = next_cost + dist[city]
            if tot_cost >= dist[next_city]: continue
            dist[next_city] = tot_cost
            # print("PUSH:", (next_city, tot_cost))
            heapq.heappush(pq, (next_city, tot_cost))

        # Normal dijkstra's
    maxVal = 0 # find the longest path
    for i in range(len(dist)):
        if dist[i] > maxVal and dist[i] != float('inf'):
            maxVal = dist[i]
    return maxVal


answers = []
# Run through all possible starts
total_distance *= 2 # 2 * total edges
# Need to run dijkstra's
for start in starts:
    answers.append((start, total_distance - dijkstra(start)))


# I believe is the speed of tim sort !!! don't let me down on the 2e5 element case
# Miracle sort it in O(-1) or something, (yes sort it while going back in time.)
answers = sorted(answers, key=lambda x: x[0])
for answer in answers:
    print(answer[0], answer[1])