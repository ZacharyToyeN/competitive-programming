# Sovling, DONT STORE INPUT BAD IDEA it costs me 600 MB to store it. . . causing a failure


# https://dmoj.ca/problem/ccc09s4
# Ditrask's thing

# Massive problem
"""
import heapq
import sys

#all_data = sys.stdin.read().split('\n')
all_data = ['3','3','1 2 4','2 3 2','1 3 3','3','1 14','2 8','3 3','1','']
N = int(all_data[0]) # Number of cities
T = int(all_data[1]) # Number of trade routes
trade_routes = [x.split() for x in all_data[2:T + 2]] # Trade routes -> [city x, city y, cost]
for i in range(len(trade_routes)):
    for j in range(3):
        trade_routes[i][j] = int(trade_routes[i][j]) # Make them all int

K = int(all_data[T + 2]) # Cost of pencil in each city
city_cost = [x.split() for x in all_data[T + 3:-2]] # Cost of each pencil in each city
for i in range(len(city_cost)):
    for j in range(2):
        city_cost[i][j] = int(city_cost[i][j]) # Make them all int

pencil_cost_arr = [float('inf')] * (N + 1) # A array where the index is the city, and the item is the cost of the pencil in that city
for pencil in city_cost:
    pencil_cost_arr[pencil[0]] = pencil[1]

D = int(all_data[-2]) # Destination City
# Done setting up input


print(N, T, trade_routes, K, city_cost, D)
# Heapq (prio, item)
adj_arr = [[] for _ in range(N + 2)] # Adjaceny array
transport_cost = [float('inf')] * (N + 1) # the cost array (same as a distance array)
prio_queue = [] # Heapq prio queue
transport_cost[D] = 0
heapq.heappush(prio_queue, [transport_cost[D], D]) # push to destination

for trade in trade_routes: # Fill up the adjaceny array, format is (city, cost) as a tuple
    adj_arr[trade[1]].append((trade[0],trade[2]))
    adj_arr[trade[0]].append((trade[1],trade[2]))

print(adj_arr, transport_cost, prio_queue)

while prio_queue:
    cost, node = heapq.heappop(prio_queue) # pop the first element in the prio queue
    #print(prio_queue)
    #print(cost,node)
    if transport_cost[node] < cost:
        continue
    for connection in adj_arr[node]:
        city_connection = connection[0] # The city that its connected to
        connection_cost = connection[1] # The cost to transport to that city
        cost_pencil = transport_cost[node] + connection_cost # The total cost from city D to the current city
        if transport_cost[city_connection] <= cost_pencil:
            continue
        if cost_pencil < transport_cost[city_connection]: # Update the cost array
            transport_cost[city_connection] = cost_pencil

        new_node = city_connection
        heapq.heappush(prio_queue,[cost_pencil, new_node])
    print(prio_queue)

for i in range(len(transport_cost)): # Adding on the cost of the pencil
    transport_cost[i] += pencil_cost_arr[i]
print(min(transport_cost))
"""










"""
# Use a adjaceny matrix AHHHHHHHHHH
import heapq
import sys

#all_data = sys.stdin.read().split('\n')
all_data = ['3','3','1 2 4','2 3 2','1 3 3','3','1 14','2 8','3 3','1','']
N = int(all_data[0]) # Number of cities
T = int(all_data[1]) # Number of trade routes
trade_routes = [x.split() for x in all_data[2:T + 2]] # Trade routes -> [city x, city y, cost]
for i in range(len(trade_routes)):
    for j in range(3):
        trade_routes[i][j] = int(trade_routes[i][j]) # Make them all int

K = int(all_data[T + 2]) # Cost of pencil in each city
city_cost = [x.split() for x in all_data[T + 3:-2]] # Cost of each pencil in each city
for i in range(len(city_cost)):
    for j in range(2):
        city_cost[i][j] = int(city_cost[i][j]) # Make them all int

pencil_cost_arr = [float('inf') for i in range(N + 1)] # A array where the index is the city, and the item is the cost of the pencil in that city
for pencil in city_cost:
    pencil_cost_arr[pencil[0]] = pencil[1]
print("City",city_cost, pencil_cost_arr)
D = int(all_data[-2]) # Destination City
# Done setting up input


print(N, T, trade_routes, K, city_cost, D)
# Heapq (prio, item)
adj_matrix = [[[False for i in range(N + 1)] for j in range(N + 1)] for k in range(N + 1)]# Adjaceny matrix, [city][index == true means that there is a connection to city i, where i is the index]
transport_cost = [[float('inf') for i in range( N + 1)] for j in range(N + 1)]# the cost array (same as a distance array)
prio_queue = [] # Heapq prio queue
transport_cost[D] = [0 for i in transport_cost[D]]
heapq.heappush(prio_queue, [transport_cost[D][D], D]) # push to destination
# print(adj_matrix, transport_cost)
for trade in trade_routes: # Fill up the adjaceny array, format is (city, cost) as a tuple
    adj_matrix[trade[0]][trade[1]] = True

    transport_cost[trade[0]][trade[1]] = trade[2]
    adj_matrix[trade[1]][trade[0]] = True
    transport_cost[trade[1]][trade[0]] = trade[2]

# print(adj_matrix, transport_cost, prio_queue)

while prio_queue:
    # print(prio_queue)
    cost, node = heapq.heappop(prio_queue) # pop the first element in the prio queue
    # print("Cost",cost,"Node", node)
    #print(prio_queue)
    #print(cost,node)
    # print("trans node",transport_cost[node])
    for node2 in transport_cost[node]:
        # print("Cost",cost)
        if node2 < cost:
            continue
    for counter, connection in enumerate(adj_matrix[node]):
        if not connection:
            continue
        city_connection = counter # The city that its connected to
        # print(node,counter)
        connection_cost = transport_cost[node][counter] # The cost to transport to that city
        # print(city_connection, connection_cost, transport_cost[city_connection], transport_cost[city_connection][node])
        cost_pencil = transport_cost[node][counter] + connection_cost # The total cost from city D to the current city
        if transport_cost[city_connection][node] <= cost_pencil:
            continue
        if cost_pencil < transport_cost[city_connection][node]: # Update the cost array
            transport_cost[city_connection][node] = cost_pencil

        new_node = city_connection
        heapq.heappush(prio_queue,[cost_pencil, new_node])
    # print("PRIO",prio_queue)
print(transport_cost)
for i in range(1,len(transport_cost)): # Adding on the cost of the pencil
    for j in range(1,len(transport_cost)):
        # print("IJ out of range",i,j,pencil_cost_arr)
        print(transport_cost[i], pencil_cost_arr[i])
        transport_cost[i][j] += pencil_cost_arr[i]
print(transport_cost)
min = float('inf')
for i in range(1,len(transport_cost)): # Adding on the cost of the pencil
    for j in range(1, len(transport_cost)):
        # print("IJ out of range",i,j,pencil_cost_arr)
        if transport_cost[i][j] < min:
            min = transport_cost[i][j]
print(transport_cost)
print(min)

"""







"""
# Attempt 2

# Use a adjaceny matrix AHHHHHHHHHH
import heapq
import sys

#all_data = sys.stdin.read().split('\n')
all_data = ['3','3','1 2 4','2 3 2','1 3 3','3','1 14','2 8','3 3','1','']
N = int(all_data[0]) # Number of cities
T = int(all_data[1]) # Number of trade routes
trade_routes = [x.split() for x in all_data[2:T + 2]] # Trade routes -> [city x, city y, cost]
for i in range(len(trade_routes)):
    for j in range(3):
        trade_routes[i][j] = int(trade_routes[i][j]) # Make them all int

K = int(all_data[T + 2]) # Cost of pencil in each city
city_cost = [x.split() for x in all_data[T + 3:-2]] # Cost of each pencil in each city
for i in range(len(city_cost)):
    for j in range(2):
        city_cost[i][j] = int(city_cost[i][j]) # Make them all int

pencil_cost_arr = [float('inf') for i in range(N + 1)] # A array where the index is the city, and the item is the cost of the pencil in that city
for pencil in city_cost:
    pencil_cost_arr[pencil[0]] = pencil[1]
print("City",city_cost, pencil_cost_arr)
D = int(all_data[-2]) # Destination City
# Done setting up input


print(N, T, trade_routes, K, city_cost, D)
# Heapq (prio, item)
adj_matrix = [[False for i in range(N + 1)] for j in range(N + 1)]# Adjaceny matrix, [city][index == true means that there is a connection to city i, where i is the index]
transport_cost = [[float('inf') for i in range(N + 1)] for j in range(N + 1)]# the cost array (same as a distance array)
total_trans_cost = [[float('inf') for i in range(N + 1)] for j in range(N + 1)]
prio_queue = [] # Heapq prio queue
total_trans_cost[D][D] = 0
for i in range(1, N + 1):
    total_trans_cost[i][i] = 0
heapq.heappush(prio_queue, [total_trans_cost[D][D], D]) # push to destination
# print(adj_matrix, transport_cost)
for trade in trade_routes: # Fill up the adjaceny array, format is (city, cost) as a tuple
    adj_matrix[trade[0]][trade[1]] = True

    transport_cost[trade[0]][trade[1]] = trade[2]
    adj_matrix[trade[1]][trade[0]] = True
    transport_cost[trade[1]][trade[0]] = trade[2]
print(adj_matrix)
# print(adj_matrix, transport_cost, prio_queue)

while prio_queue:
    cost, node = heapq.heappop(prio_queue) # pop the first element in the prio queue
    print(f"cost {cost} node {node}")
    for node2 in total_trans_cost[node]:
        if node2 < cost:
            continue
    for counter, connection in enumerate(adj_matrix[node]):
        if not connection:
            continue
        print("1")
        city_connection = counter # The city that its connected to
        # TODO: FIX THE LINE BELOW THIS [node] = the current city [counter] = the city we are going to but this doesnt work
        connection_cost = transport_cost[node][counter] # The cost to transport to that city
        cost_pencil = total_trans_cost[node][counter] + connection_cost # The total cost from city D to the current city
        print("CONN",connection_cost, total_trans_cost[node][counter], node, counter, total_trans_cost)
        if total_trans_cost[city_connection][node] <= cost_pencil:
            print("Fail",total_trans_cost[city_connection][node], cost_pencil)
            continue
        if cost_pencil < total_trans_cost[city_connection][node]: # Update the cost array
            total_trans_cost[city_connection][node] = cost_pencil

        new_node = city_connection
        print("PUSHING",prio_queue,[cost_pencil, new_node])
        heapq.heappush(prio_queue,[cost_pencil, new_node])
    print("End")
    # print("PRIO",prio_queue)
print(total_trans_cost)
for i in range(1,len(total_trans_cost)): # Adding on the cost of the pencil
    for j in range(1,len(total_trans_cost)):
        # print("IJ out of range",i,j,pencil_cost_arr)
        print(total_trans_cost[i], pencil_cost_arr[i])
        total_trans_cost[i][j] += pencil_cost_arr[i]
print(transport_cost)
min = float('inf')
for i in range(1,len(total_trans_cost)): # Adding on the cost of the pencil
    for j in range(1, len(total_trans_cost)):
        # print("IJ out of range",i,j,pencil_cost_arr)
        if total_trans_cost[i][j] < min:
            min = total_trans_cost[i][j]
print(total_trans_cost)
print(min)
"""





"""
#Attempt 3
# https://dmoj.ca/problem/ccc09s4
# Ditrask's thing

# Massive problem
# Use a adjaceny matrix AHHHHHHHHHH

import heapq
from sys import stdin
input = stdin.readline

#all_data = sys.stdin.read().split('\n')
#all_data = ['3','3','1 2 4','2 3 2','1 3 3','3','1 14','2 8','3 3','1','']
N = int(input()) # Number of cities
T = int(input()) # Number of trade routes
trade_routes = [input().split() for x in range(T)] # Trade routes -> [city x, city y, cost]
for i in range(len(trade_routes)):
    for j in range(3):
        trade_routes[i][j] = int(trade_routes[i][j]) # Make them all int

K = int(input()) # Cost of pencil in each city
city_cost = [input().split() for x in range(K)] # Cost of each pencil in each city
for i in range(len(city_cost)):
    for j in range(2):
        city_cost[i][j] = int(city_cost[i][j]) # Make them all int

pencil_cost_arr = [float('inf')] * (N + 1) # A array where the index is the city, and the item is the cost of the pencil in that city
for pencil in city_cost:
    pencil_cost_arr[pencil[0]] = pencil[1]

D = int(input()) # Destination City
# Done setting up input


# print(N, T, trade_routes, K, city_cost, D)
# Heapq (prio, item)
adj_mat = [[float('inf') for _ in range(N + 1)] for _ in range(N + 1)] # Adjaceny matrix

transport_cost = [float('inf')] * (N + 1) # the cost array (same as a distance array)
prio_queue = [] # Heapq prio queue
transport_cost[D] = 0
heapq.heappush(prio_queue, [transport_cost[D], D]) # push to destination

for trade in trade_routes: # Fill up the adjaceny array, format is (city, cost) as a tuple
    adj_mat[trade[1]][trade[0]] = trade[2]
    adj_mat[trade[0]][trade[1]] = trade[2]

# print("ADJ MAT",adj_mat, "\nTrans/prio", transport_cost, prio_queue)

while prio_queue:
    cost, node = heapq.heappop(prio_queue) # pop the first element in the prio queue
    #print(prio_queue)
    #print(cost,node)
    if transport_cost[node] < cost:
        continue
    for city_connection, connection_cost in enumerate(adj_mat[node]):
        if city_connection == float('inf'):
            continue
        cost_pencil = transport_cost[node] + connection_cost # The total cost from city D to the current city
        if transport_cost[city_connection] <= cost_pencil:
            continue
        if cost_pencil < transport_cost[city_connection]: # Update the cost array
            transport_cost[city_connection] = cost_pencil

        new_node = city_connection
        heapq.heappush(prio_queue,(cost_pencil, new_node))
    # print(prio_queue)
# print(transport_cost)
for i in range(len(transport_cost)): # Adding on the cost of the pencil
    transport_cost[i] += pencil_cost_arr[i]
# print(transport_cost)
print(min(transport_cost))


"""










# Attempt 4
# https://dmoj.ca/problem/ccc09s4
# Dijtrask's thing

# Use a adjaceny matrix AHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH
# Now with even better input???

import heapq
from sys import stdin
input = stdin.readline



N = int(input()) # Number of cities
T = int(input()) # Number of trade routes

adj_mat = [[float('inf') for _ in range(N + 1)] for _ in range(N + 1)] # Adjaceny matrix
for i in range(T): # Set up adjancey matrix
    trade_route = [int(k) for k in input().split()]
    adj_mat[trade_route[1]][trade_route[0]] = trade_route[2]
    adj_mat[trade_route[0]][trade_route[1]] = trade_route[2]
K = int(input()[:-1]) # Cost of pencil in each city
city_cost = [input()[:-1].split() for x in range(K)] # Cost of each pencil in each city
for i in range(len(city_cost)):
    for j in range(2):
        city_cost[i][j] = int(city_cost[i][j]) # Make them all int
pencil_cost_arr = [float('inf')] * (N + 1) # A array where the index is the city, and the item is the cost of the pencil in that city
for pencil in city_cost:
    pencil_cost_arr[pencil[0]] = pencil[1]
D = int(input()[:-1]) # Destination City
# Done setting up input


# Heapq (prio, item)
transport_cost = [float('inf')] * (N + 1) # the cost array (same as a distance array)
prio_queue = [] # Heapq prio queue
transport_cost[D] = 0
heapq.heappush(prio_queue, (transport_cost[D], D)) # push to destination



while prio_queue:
    cost, node = heapq.heappop(prio_queue) # pop the first element in the prio queue

    if transport_cost[node] < cost:
        continue
    for city_connection, connection_cost in enumerate(adj_mat[node]): # for every connection that isn't more than inf check it
        if city_connection == float('inf'):
            continue
        cost_pencil = transport_cost[node] + connection_cost # The total cost from city D to the current city
        if transport_cost[city_connection] <= cost_pencil:
            continue
        transport_cost[city_connection] = cost_pencil

        new_node = city_connection
        heapq.heappush(prio_queue,(cost_pencil, new_node))

for i in range(len(transport_cost)): # Adding on the cost of the pencil
    transport_cost[i] += pencil_cost_arr[i]

print(min(transport_cost))