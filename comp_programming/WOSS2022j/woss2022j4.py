"""
# Lets try a adjancey list for this because idk
# https://dmoj.ca/problem/wossoly22j4
import sys
input = sys.stdin.readline
#all_data = sys.stdin.read().split('\n')[:-1]
all_data = ['10 4', '5 2', '6 1', '8 0','2 10', '3', '1 4', '1 3', '2 4', ''][:-1]
# N = len of the hallway, M = number of fire exits
numbers = list(map(int, input().split))
N, M = numbers[0], numbers[1]
exits = [tuple(map(int, i)) for i in [i.split() for i in all_data[1:M + 1]] ] # ???
num_querys = int(all_data[M + 1])
querys = [tuple(map(int, i)) for i in [i.split() for i in all_data[M + 2:]] ]
print(N ,M, exits, num_querys, querys)
# Done setting up input
# 0 is the closest, 1 is distance ,2 is the number of nearby exits

adj_arr = [[1 if abs(N - i) >= abs(1 - i) else N, min(abs(N - i), abs(1 - i)), 2] for i in range(N + 1)]
for exit in exits:
    for classroom in range(N):
        if exit[0] + exit[1] >= classroom and exit[0] - exit[1] <= classroom:
            if classroom <= len(adj_arr) and classroom > 0:
                adj_arr[classroom][2] += 1
                if abs(exit[0] - classroom) <= adj_arr[classroom][1]:
                    if abs(exit[0] - classroom) == adj_arr[classroom][1] and exit[0] > adj_arr[classroom][0]:
                        continue
                    adj_arr[classroom][1] = abs(exit[0] - classroom)
                    adj_arr[classroom][0] = exit[0]
# Done setting up adj array
for query in querys:
    if query[0] == 1:
        print(adj_arr[query[1]][0])
    elif query[0] == 2:
        print(adj_arr[query[1]][2] - 1)


print(adj_arr)
"""


# # I give up on query 2 wtf kind of data structure do i use?
# # Lets try a adjancey list for this because, nope
# # https://dmoj.ca/problem/wossoly22j4
# import sys
# import heapq
# input = sys.stdin.readline
# all_data = ['9 4', '5 2', '6 1', '8 0', '9 2', '3', '1 4', '1 3', '2 4', ''][:-1]
# #N, M = list(map(int, input().split())) # N = len of the hallway, M = number of fire exits
# N, M = list(map(int, all_data[0].split()))
# exit_pos = [float('-inf') for _ in range(N + 1)] # Not using the 0th index because the hallway is 1 - N
# exit_pos[1], exit_pos[-1] = float('inf'), float('inf') # There is a exit at the start and end of the hallway
# pq = [] # The prio queue i will use
# closest_exit = [float('-inf') for _ in range(N + 1)] # The closest exit to the ith classroom
# dist_closest = [float('inf') for _ in range(N + 1)] # The distance from the closest exit to the ith classroom




# for i in range(M): # Take every exit
#     exit, distance = list(map(int, all_data[i + 1].split()))
#     exit_pos[exit] = distance # Set the exit position to the distance

# # I give up on query 2 wtf kind of data structure do i use?
# # bloody hell what the frick is sweep line?
# num_exits = [0 for _ in range(N + 2)] # for query 2

# for exit, mRange in enumerate(exit_pos[1:], 1):
#     if mRange == float('inf') or mRange == float('-inf'):
#         continue
#     if exit - mRange < 0:
#         num_exits[0] += 1
#     else:
#         num_exits[exit - mRange] += 1
#     if exit + mRange + 1 > N + 1:
#         num_exits[N + 1] -= 1
#     else:
#         num_exits[exit + mRange + 1] -= 1 # to be inclusive
#     print(num_exits)
# print(exit_pos)
# print(num_exits)
# cur = 0
# for exit in range(1, N + 1):
#     cur += num_exits[exit]
#     num_exits[exit] = cur
# print(num_exits)

# # This is needed for the priority queue later
# # Every time the pq is used it's * -1 because it's a max pq not a min pq
# for classroom in range(N): # Start with closest from the right side because it's easier
#     # print(pq)
#     if pq: # What if the len(pq) = N - 1, and you have to remove all the elements is it O(N^2)?
#         while classroom - pq[0] * -1 > exit_pos[pq[0] * -1]:
#             heapq.heappop(pq)
#             if not pq:
#                 break
#     if exit_pos[classroom] != float('-inf'):
#         heapq.heappush(pq, classroom * -1)
#     if pq:
#         # if abs(closest_exit[classroom])
#         closest_exit[classroom] = pq[0] *  -1
#         dist_closest[classroom] = abs(pq[0] * -1 - classroom)

# pq = []
# for classroom in range(N, 0, -1): # Start with closest from the right side because it's easier
#     # print(classroom, pq,'\n',closest_exit,'\n',exit_pos)
#     if pq:
#         while classroom - pq[0] > exit_pos[pq[0]]:
#             heapq.heappop(pq)
#             if not pq:
#                 break
#     if exit_pos[classroom] != float('-inf'):
#         heapq.heappush(pq, classroom)
#     if pq:
#         if abs(pq[0] - classroom) < dist_closest[classroom]: # Only change the value if the classroom is closer
#             closest_exit[classroom] = pq[0]



# # Query 2 is the issue
# """
# 9 3
# 5 2
# 6 1
# 8 0
# 3
# 1 4
# 1 3
# 2 4
# """

# num_queries = int(all_data[M + 1])
# for i in range(num_queries):
#     query_type, place = list(map(int, all_data[M + i + 2].split()))
#     if query_type == 1: # Closest Exit
#         print(closest_exit[place])
#     elif query_type == 2: # Number of exits - 1
#         print(num_exits[place] + 1) # -1 from the closed exit +2 from both sides
"""
num_queries = int(input())
for i in range(num_queries):
    query_type, place = list(map(int, input().split()))
    if query_type[0] == 1: # Closest Exit
        print(closest_exit[place])
    elif query_type[0] == 2: # Number of exits - 1
        print(num_exits[place] + 1)
"""
"""

    if pq:
        while classroom - pq[0] * -1 > exit_pos[pq[0] * -1]:
            heapq.heappop(pq)
            if not pq:
                break
"""





# # Lets try a adjancey list for this because idk
# # https://dmoj.ca/problem/wossoly22j4
# import sys
# import heapq
# input = sys.stdin.readline
# N, M = list(map(int, input().split())) # N = len of the hallway, M = number of fire exits
# exit_pos = [float('-inf') for _ in range(N + 1)] # Not using the 0th index because the hallway is 1 - N
# exit_pos[1], exit_pos[-1] = float('inf'), float('inf') # There is a exit at the start and end of the hallway
# pq = [] # The prio queue i will use
# closest_exit = [float('-inf') for _ in range(N + 1)] # The closest exit to the ith classroom
# dist_closest = [float('inf') for _ in range(N + 1)] # The distance from the closest exit to the ith classroom
# num_exits = [0 for _ in range(N + 1)] # for query 2
# num_exits2 = [0 for _ in range(N + 1)] # for query 2

# for i in range(M): # Take every exit
#     exit, distance = list(map(int, input().split()))
#     exit_pos[exit] = distance # Set the exit position to the distance

# # This is needed for the priority queue later
# # Every time the pq is used it's * -1 because it's a max pq not a min pq
# for classroom in range(N): # Start with closest from the right side because it's easier
#     temp = pq.copy()
#     for i in range(len(pq)): # something something can't use a while loop
#         if classroom - pq[0]  > exit_pos[pq[i]]:
#             temp.remove(pq[i])
#     pq = temp

#     if exit_pos[classroom] != float('-inf'):
#         heapq.heappush(pq, classroom * -1)
#     if pq:
#         closest_exit[classroom] = pq[0] *  -1
#         dist_closest[classroom] = abs(pq[0] * -1 - classroom)
#     num_exits[classroom] += len(pq)

# pq = []
# for classroom in range(N, 0, -1): # Start with closest from the right side because it's easier
#     temp = pq.copy()
#     for i in range(len(pq)): # something something can't use a while loop
#         if pq[i] - classroom  > exit_pos[pq[i]]:
#             temp.remove(pq[i])
#     pq = temp

#     if exit_pos[classroom] != float('-inf'):
#         heapq.heappush(pq, classroom)
#     if pq:
#         if abs(pq[0] - classroom) < dist_closest[classroom]: # Only change the value if the classroom is closer
#             closest_exit[classroom] = pq[0]
#     num_exits[classroom] += len(pq)



# for i in range(N):
#     if exit_pos[i] != float('-inf'):
#         num_exits[i] -= 1



# num_queries = int(input())
# for i in range(num_queries):
#     query_type, place = list(map(int, input().split()))
#     if query_type == 1: # Closest Exit
#         print(closest_exit[place])
#     elif query_type == 2: # Number of exits - 1
#         print(num_exits[place] - 1)
# print(closest_exit,dist_closest,num_exits,sep='\n')


# I give up on query 2 wtf kind of data structure do i use?
# Lets try a adjancey list for this because, nope
# https://dmoj.ca/problem/wossoly22j4

# Just want subtask 2 to work
import sys
import heapq
input = sys.stdin.readline
all_data = ['9 4', '5 2', '6 1', '8 0', '9 2', '3', '1 4', '1 3', '2 4', ''][:-1]
all_data = ['30 5', '5 20', '6 1', '8 0','12 3','25 6', '3', '1 4', '1 3', '2 4']
#N, M = list(map(int, input().split())) # N = len of the hallway, M = number of fire exits
N, M = list(map(int, all_data[0].split()))
exit_pos = [float('-inf') for _ in range(N + 1)] # Not using the 0th index because the hallway is 1 - N
exit_pos[1], exit_pos[-1] = float('inf'), float('inf') # There is a exit at the start and end of the hallway
pq = [] # The prio queue i will use
closest_exit = [float('-inf') for _ in range(N + 1)] # The closest exit to the ith classroom
dist_closest = [float('inf') for _ in range(N + 1)] # The distance from the closest exit to the ith classroom


for i in range(M): # Take every exit
    exit, distance = list(map(int, all_data[i + 1].split()))
    exit_pos[exit] = distance # Set the exit position to the distance


# I give up on query 2 wtf kind of data structure do i use?
# bloody hell what the frick is sweep line?
num_exits = [0 for _ in range(N + 2)] # for query 2

for exit, mRange in enumerate(exit_pos):
    if mRange == float('inf') or mRange == float('-inf'):
        continue
    if exit - mRange < 0:
        num_exits[0] += 1
    else:
        num_exits[exit - mRange] += 1
    if exit + mRange + 1 > N + 1:
        num_exits[N + 1] -= 1
    else:
        num_exits[exit + mRange + 1] -= 1 # to be inclusive
        print(num_exits)
# print(exit_pos)
# print(num_exits)
cur = 0
print(num_exits)
for exit in range(N + 1):
    cur += num_exits[exit]
    num_exits[exit] = cur

print("NUM EXITS:",num_exits)





# This is needed for the priority queue later
# Every time the pq is used it's * -1 because it's a max pq not a min pq
for classroom in range(N): # Start with closest from the right side because it's easier
    # print(pq)
    if pq: # What if the len(pq) = N - 1, and you have to remove all the elements is it O(N^2)?
        while classroom - pq[0] * -1 > exit_pos[pq[0] * -1]:
            heapq.heappop(pq)
            if not pq:
                break
    if exit_pos[classroom] != float('-inf'):
        heapq.heappush(pq, classroom * -1)
    if pq:
        # if abs(closest_exit[classroom])
        closest_exit[classroom] = pq[0] *  -1
        dist_closest[classroom] = abs(pq[0] * -1 - classroom)

pq = []
for classroom in range(N, 0, -1): # Start with closest from the right side because it's easier
    # print(classroom, pq,'\n',closest_exit,'\n',exit_pos)
    if pq:
        while pq[0] - classroom > exit_pos[pq[0]]:
            heapq.heappop(pq)
            if not pq:
                break
    if exit_pos[classroom] != float('-inf'):
        heapq.heappush(pq, classroom)
    if pq:
        if abs(pq[0] - classroom) < dist_closest[classroom]: # Only change the value if the classroom is closer
            closest_exit[classroom] = pq[0]



# Query 2 is the issue
print(closest_exit)
num_queries = int(all_data[M + 1])
for i in range(num_queries):
    query_type, place = list(map(int, all_data[M + i + 2].split()))
    if query_type == 1: # Closest Exit
        print(closest_exit[place])
    elif query_type == 2: # Number of exits - 1
        print(num_exits[place] + 1) # -1 from the closed exit +2 from both sides