# This is easier than Shop and Ship which is 10p
# Must be under a time complexity or equal to O(N^2)
# ====================================================
# Time complexity is O(N^2) because
#
# Let V = the number of nodes and E be the number of edges in the graph
# Heapq takes O(log N) time to push or pop a element.
# The number of edges (E) is about the number of nodes square (E = V*(V-1))
# So there are a total of E edges that the algorithm must look through in the worst case O(E)
# And for all of those edges it will push or pop every time, and there can be a total of  V*(V-1) edges in the queue at max so O(E*log(V^2))
# O(E * log(V^2)) == O(2 * E * log(V)) == O(V^2 * log(V))
# Then remove all constants and lower order terms
# Final time complexity is O(V^2).
# V is the number of cities so that makes this program valid.
# ====================================================


# https://docs.google.com/presentation/d/18oBwteUosLXDFuFfErcER0kqsFrL-aXmFcM1gZKismc/edit?usp=sharing 

# Changable, hardcoded table, None means that there is no route between the 2 cities
citiesX =           ["Boston", "Paris", "Tokyo", "London", "New York", "Toronto", "Moscow", "Bejing", "Manila"]
citiesY = [["Boston",  0,        225,     575,     200,      70,         85,        340,      675,      975    ],
           ["Paris",   225,      0,       225,     50,       125,        220,       120,      435,      550    ],
           ["Tokyo",   575,      225,     0,       510,      650,        675,       735,      225,      200    ],
           ["London",  200,      50,      510,     None,     None,       None,      None,     None,     None   ],
           ["New York",70,       125,     650,     None,     None,       None,      None,     None,     None   ],
           ["Toronto", 85,       220,     675,     None,     None,       None,      None,     None,     None   ],
           ["Moscow",  340,      120,     735,     None,     None,       None,      None,     None,     None   ],
           ["Bejing",  675,      435,     225,     None,     None,       None,      None,     None,     None   ],
           ["Manila",  975,      550,     200,     None,     None,       None,      None,     None,     None   ],
]



# Index Structure starts at 0

# Program starts here
import heapq # Let's me use a efficent priority queue




# Reading the input
# THIS ASSUMES, that it's a perfect square n x n missing the top left corner
citiesX = [i.lower() for i in citiesX]
N = len(citiesX) # Total number of cities

# A bucket for each city. to find the adjacency cities to CITY it's, adj_arr[city_to_num[CITY]] and for i in that (CITY, COST)
# Tuples take up less memory
adj_arr = [[] for _ in range(N)] # Adjacency List
# Can be optimized to have the time halfed but it doesn't matter since 1/2 is a constant (when reading a city, add both directions | for i in range(N): for j in range(i,N+1))
# CityY moves vertically, CityX moves horizontally
for cityY in range(N): # For all of the input (for every city)
    for cityX in range(1, N + 1): # There are n costs, start at 1 because I don't want to include the city name
        if citiesY[cityY][cityX] == None or cityY == cityX - 1: # If there is no route or it's the path between cities
            continue # Don't add it to the adj_arr
        adj_arr[cityY].append((cityX - 1, citiesY[cityY][cityX])) # add it

num_to_city = {i: city for i, city in enumerate(citiesX)} # Numbers are easier to work with, sets each city to a unique number
city_to_num = {city: i for i, city in enumerate(citiesX)} # A reverse function
prio_queue = [] # A priority queue, with the help of heapq
total_cost = [float('inf') for i in range(N)] # Total trip cost to get to each location
# Input set up


start = input("Where are you starting from? ").lower()
while start not in citiesX:
    print(f"Please choose from {citiesX}")
    start = input("Where are you starting from? ")
start = city_to_num[start]

end = input("Where is your destination? ").lower()
while end not in citiesX:
    print(f"Please choose from {citiesX}")
    end = input("Where is your destination? ")
end = city_to_num[end]

total_cost[start] = 0
heapq.heappush(prio_queue, (start, total_cost[start])) # Push to first node
while prio_queue:
    city, cost = heapq.heappop(prio_queue) # Take the top element
    if total_cost[city] < cost: # If there is a cheaper way to get there don't look at this one
        continue
    for next_city, connection_cost in adj_arr[city]: # Add all the cities it connects to
        next_cost = total_cost[city] + connection_cost
        if next_cost >= total_cost[next_city]:
            continue
        total_cost[next_city] = next_cost
        heapq.heappush(prio_queue,(next_city, next_cost))

        pass
print(f"The lowest cost possible would be {total_cost[end]}")
