# WORKS
# https://dmoj.ca/problem/vmss7wc16c3p2
# BFS Maping stuff
# 'Shahir was already taped shut in the box when it occurred to him that he didn't know if it was possible to get from his house to his prom date's. ' - WTF
# Easy enough after Balint's lecture/ explaination i think
# Stupid there are no edge cases
import sys
#all_data = sys.stdin.read().split('\n')
all_data = ['6 7 1 6',"1 2","2 3","2 5","5 1","3 4","4 5","4 6",""]
letters = list(map(int, all_data[0].split()))
NH = letters[0] # Number of houses
NR = letters[1] # Number of roads
SP = letters[2] # Starting point
EP = letters[3] # End point
#roads = list(int(y) for y in [x.split() for x in all_data[1:]])
roads = [x.split() for x in all_data[1:-1]]
for i in range(len(roads)):
    for j in range(2):
        roads[i][j] = int(roads[i][j])
# roads1 = [int(j) for i in [x.split() for x in all_data[1:]] for j in i] # AHHHH I can't get the 1 liner for splitting and making all the connections integers.
# roads2 = [list(map(int,roads[i][j])) for i in range(len(roads)) for j in range(2)]

adj_arr = [[] for i in range(NH + 1)] # My adjacency array, starts at 1 hence the 0 is empty
queue, visited = [SP], [False for i in range(NH + 1)]

for connection in roads:
    adj_arr[connection[0]].append(connection[1])
    adj_arr[connection[1]].append(connection[0])
# print(adj_arr)

while queue:
    # print(queue)
    for adj_house in adj_arr[queue[0]]:
        if visited[adj_house] == False:
            visited[adj_house] = True
            queue.append(adj_house)
    queue.pop(0)
if visited[EP] == True or NH == 1:
    print("GO SHAHIR!")
else:
    print("NO SHAHIR!")

