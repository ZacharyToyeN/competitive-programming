# https://dmoj.ca/problem/ccc00s4
# Praticing DP part 1
# Method, work backwards
"""
so i have a array with all of the previous club distances
then just check all
# Goal is O(N*M)
"""
# WORKS
import sys
#all_data = sys.stdin.read().split('\n')
all_data = ['101', '3', '50', '21', '20', '']
distance = int(all_data[0])
num_of_clubs = int(all_data[1])
clubs = [int(x) for x in all_data[2:-1]]
print(clubs)

distance_array = [0] # Base case
for dist in range(distance): # N
    pos_clubs = [] # Possible clubs that could be used
    for club in clubs: # M
        if club <= len(distance_array):
            prev_dist = distance_array[len(distance_array) - club] # The distance that the club came from
            if prev_dist != float('inf'):
                pos_clubs.append(prev_dist + 1)

    if pos_clubs:
        distance_array.append(min(pos_clubs))
        pos_clubs = []
    else:
        distance_array.append(float('inf'))

if distance_array[-1] == float('inf'):
    print("Roberta acknowledges defeat.")
else:
    print(f"Roberta wins in {distance_array[-1]} strokes.")
#print(distance_array)


"""
# The try to fix it but it was already working. . .
import sys
#all_data = sys.stdin.read().split('\n')
all_data = ['101', '3', '50', '21', '20', '']
distance = int(all_data[0])
num_of_clubs = int(all_data[1])
clubs = sorted([int(x) for x in all_data[2:-1]])



distance_array = [float('inf') for _ in range(distance + 1)]
distance_array[0] = 0 # Base case
for dist in range(distance + 1): # 1 - 101 3
    next_dist = []
    for club in clubs: # 3, 50, 21, 20
        if club + dist <= distance:
            if distance_array[dist - club] == 0:
                    distance_array[dist] = 1
                # prev_dist = distance_array[dist - club] # find how far the club came from and
                # next_dist.append
                # if prev_dist != float('inf'):
                #     next_dist.append((prev_dist + 1, club))
            else:
                #print(distance_array[dist] + 1, distance_array[dist + club])
                if distance_array[dist] + 1 > distance_array[dist - club]: # This line must be different
                    prev_dist = distance_array[dist - club] # find how far the club came from and
                    if distance_array[dist] + 1 < distance_array[dist - club]: print("Debug",dist,club, prev_dist)
                    if prev_dist != float('inf'):
                        next_dist.append((prev_dist + 1, club))
    if next_dist:
        print(next_dist)
        distance_array[dist] = (min(x[0] for x in next_dist))
        next_dist = []


if distance_array[distance] >= float('inf'):
    print("Roberta acknowledges defeat.")
else:
    print(f"Roberta wins in {distance_array[-1]} strokes.")
print(distance_array)





# Not mine
distance = input()
clubs = [input() for x in range(input())]
least = [5281 for x in range(distance + 1)]
least[0] = 0
for i in range(distance + 1):
  for j in range(len(clubs)):
    if i + clubs[j] <= distance: #If it doesn't go past
      if least[i] + 1 < least[i + clubs[j]]:
        least[i + clubs[j]] = least[i] + 1
if least[distance] < 5281:
  print "Roberta wins in " + str(least[distance]) + " strokes."
else:
  print "Roberta acknowledges defeat."
"""