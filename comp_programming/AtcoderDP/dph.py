# dp pratice but 2D easy
"""
5 5
..#..
.....
#...#
.....
..#..
            i
       L ----> R
 T    1  1 -1  0  0
 |    1  2  2  2  2
j|   -1  2  4  6 -1
 v    0  2  6 12 12
 B    0  2 -1 12 24
                  Answer
DP[i][j] = DP[i-1][j] + DP[i][j-1]
"""
import sys
input = sys.stdin.readline

N, M = tuple(map(int, input().split()))
# N, M = (5, 5)
graph  = []
# graph = [list('..#..'), list('.....'), list('#...#'), list('.....'), list('..#..'),]
for i in range(N):
      graph.append(list(input()[:-1])) # Take in graph
graph[0][0] = 1
for i in range(N):
      for j in range(M):
            if graph[i][j] == '#': # Blocked
                  graph[i][j] = 0
                  continue
            graph[i][j] = 0
            if i == 0 and j == 0:
                  graph[0][0] = 1 # Starting square

            if i > 0:
                  graph[i][j] += graph[i - 1][j] # Number of ways to get to the Square above
            if j > 0:
                  graph[i][j] += graph[i][j - 1] # Number of ways to get to the Square to the right

print(graph[N - 1][M - 1])