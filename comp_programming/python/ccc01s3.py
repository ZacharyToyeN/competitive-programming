# Works
# https://dmoj.ca/problem/ccc01s3
# Brute force BFS
# Start at a and try to get to B
# then for every road, destroy it and test if you can't get to B from A then it's a road we should bomb
# 26*25/2 = 325 roads max for some reason according to Balint, but I think it's 351 from adding ever number less than or equal to 26

import sys
from collections import deque
from copy import copy

def cti(char): # Character to index
    return ord(char) - ord('A')


#all_data = sys.stdin.read().split('\n')
all_data = ['AC','AD','AE','CE','CF','ED','GF','BG','HB','GH','**','']
roads = [[y for y in x] for x in all_data[:-2]]
# print(roads)
for i in range(len(roads)):
    for j in range(2):
        roads[i][j] = cti(roads[i][j])

# roads1 = [int(j) for i in [x.split() for x in all_data[1:]] for j in i] # AHHHH I can't get the 1 liner for splitting and making all the connections integers.
# roads2 = [list(map(int,roads[i][j])) for i in range(len(roads)) for j in range(2)]
# Let A = 0, Z = 25
output = [] # Valid solutions

# print(adj_arr)
# print("R",roads)


for connection in roads:
    temp = copy(roads)
    # print("The con is",connection)
    temp.remove(connection)
    # print(temp)
    queue, visited = deque([0]), [False for i in range(26)] # Makes use of deque to go faster or something
    adj_arr = [[] for _ in range(26)] # My adjacency array, 26 cities max

    for connection1 in temp: # Add all roads to the adjacency array
        adj_arr[connection1[0]].append(connection1[1]) # I didn't realize I was reasigning 'connection'
        adj_arr[connection1[1]].append(connection1[0])

    while queue:
        # print(queue)
        element = queue.popleft()
        for adj_city in adj_arr[element]:
            if visited[adj_city] == False:
                visited[adj_city] = True
                queue.appendleft(adj_city)


    if visited[1] == False: # If you can't get to B from A then add the connection to the solution
        # print(visited)
            # print("connection", connection)
        output.append(chr(connection[0] + ord('A')) + chr(connection[1] + ord('A')))



for line in output:
    print(line)
print(f'There are {len(output)} disconnecting roads.')