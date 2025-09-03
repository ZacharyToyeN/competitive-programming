# Solved, but this isn't the solution
# https://dmoj.ca/problem/vmss7wc15c4p3
# Dijkstra's algo to the farthest, then to a point
# Add both togethter
# Start at 0
"""
import sys
import heapq
#all_data = sys.stdin.read().split('\n') # gets all the input
all_data = ['5 5','0 1 5','1 2 4','0 3 8','2 3 2','4 2 3','']
number_data = all_data[0].split()
N = int(number_data[0]) # Number of cities that there are
M = int(number_data[1]) # Number of highways in the place

cities = [i.split() for i in all_data[1:-1]]
cities_connections = [[int(cities[i][j]) for j in range(3)] for i in range(len(cities)) ] # City x, city y, COST

adj_arr = [[] for i in range(N)] # adjaceny array
dist_arr = [float("inf") for i in range(N)] # Distance array
dist_arr2 = [float("inf") for i in range(N)] # Distance array
dist_arr[0] = 0
dist_arr2[N-1] = 0

prio_queue = []
heapq.heappush(prio_queue,[0, 0])
prio_queue2 = []
heapq.heappush(prio_queue2,[0, N - 1])
for connection in cities_connections:
    adj_arr[connection[0]].append([connection[1], connection[2]])
    adj_arr[connection[1]].append([connection[0], connection[2]])

while prio_queue:
    time, node = heapq.heappop(prio_queue)
    print(node)
    if dist_arr[node] < time:
        continue
    for connection in adj_arr[node]:
        city_con = connection[0]
        time_con = connection[1]
        total_time = time_con + dist_arr[node]
        if dist_arr[city_con] <= total_time:
            continue
        dist_arr[city_con] = total_time
        print(city_con, time_con, total_time)
        heapq.heappush(prio_queue,[total_time, city_con])
print("Done", dist_arr)
while prio_queue2:
    print("prio",prio_queue2)
    time, node = heapq.heappop(prio_queue2)
    print(node)
    if dist_arr2[node] < time:
        continue
    for connection in adj_arr[node]:
        city_con = connection[0]
        time_con = connection[1]
        total_time = time_con + dist_arr2[node]
        if dist_arr2[city_con] <= total_time:
            continue
        dist_arr2[city_con] = total_time
        print(city_con, time_con, total_time)
        heapq.heappush(prio_queue2,[total_time, city_con])
print(dist_arr,dist_arr2)
for arr in [dist_arr, dist_arr2]:
    for count, i in enumerate(arr):
        if i == float('inf'):
            arr.pop(count)
print(dist_arr,dist_arr2)
ans = 0
for i in range(N):
    if dist_arr[i] + dist_arr2[i] > ans:
        ans = dist_arr[i] + dist_arr2[i]
print(N,M,cities,adj_arr)
print(ans)
"""
# Dijkstra's algo to the farthest, then to a point
# pls work

# Add both togethter
# Start at 0
# create 2 dist arrs from the starting point and end point
# Then iterate through and add the arrs together, max is the longest time

import sys
import heapq
#all_data = sys.stdin.read().split('\n') # gets all the input
all_data = ['5 5','0 1 5','1 2 4','0 3 8','2 3 2','4 2 3','']

number_data = all_data[0].split()
N = int(number_data[0]) # Number of cities that there are
M = int(number_data[1]) # Number of highways in the place

cities = [i.split() for i in all_data[1:-1]]
cities_connections = [[int(cities[i][j]) for j in range(3)] for i in range(len(cities)) ] # City x, city y, COST

adj_arr = [[] for i in range(N)] # adjaceny array
dist_arr = [float("inf") for i in range(N)] # Distance array
dist_arr2 = [float("inf") for i in range(N)] # Distance array
dist_arr[0] = 0
dist_arr2[N - 1] = 0

prio_queue = []
heapq.heappush(prio_queue,[0, 0])

for connection in cities_connections:
    adj_arr[connection[0]].append([connection[1], connection[2]])
    adj_arr[connection[1]].append([connection[0], connection[2]])

while prio_queue:
    time, node = heapq.heappop(prio_queue)
    if dist_arr[node] < time:
        continue
    for connection in adj_arr[node]:
        city_con = connection[0]
        time_con = connection[1]
        total_time = time_con + dist_arr[node]
        if dist_arr[city_con] <= total_time:
            continue
        dist_arr[city_con] = total_time
        heapq.heappush(prio_queue,[total_time, city_con])

heapq.heappush(prio_queue,[0, N - 1])
while prio_queue:
    time, node = heapq.heappop(prio_queue)
    if dist_arr2[node] < time:
        continue
    for connection in adj_arr[node]:
        city_con = connection[0]
        time_con = connection[1]
        total_time = time_con + dist_arr2[node]
        if dist_arr2[city_con] <= total_time:
            continue
        dist_arr2[city_con] = total_time
        heapq.heappush(prio_queue,[total_time, city_con])

ans = 0
for i in range(N):
    if dist_arr[i] + dist_arr2[i] > ans:
        ans = dist_arr[i] + dist_arr2[i]
print(ans)