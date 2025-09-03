# https://dmoj.ca/problem/dpc
# Works
"""
                 Day 0
        a         b          c      Day 1
      b   c     a   c      a   b    Day 2
     a c a b   b c a b    b c a c   Day 3
for every 2 activities in the bottom day take the max them 2 activities (eg. a, c) # Most left side
the add it to it's parent that is 1 day up (eg. if a > c then b = b + a else b = b + c) # Most left side
Then repeat ( eg. max(b + max(a, c), max(c + (max(a, b)))) ) BUT this can be done recursively


memoization = {} # Needs to add day, activity as a tuple or something to speed up
def rec_max(arr, place): # recursion assuming I'm using matrices
    place = 0
    parent = (place + 1) // 2
    left = (parent + 1) * 2 # parent + 1 because arrays start at 0
    right = (parent + 1) * 2 + 1 # parent + 1 because arrays start at 0
    parent += max(left, right)
    if left > len(arr):
        return
    max = max(left, right)


    return max(rec_max(), rec_max())

never mind all of this, i was doing it backwards
add the max of the choices (exluding in the same column) to the row below it
A1 B1 C1| current_max = a 2d array that contains the maximum the first row is [A1, B1, C1]
A2 B2 C2| The second row is [A2 + max(B1, C1), B2 + max(A1, C1), C2 + max(A1, B1)]
A3 B3 C3| The third row is [A3 + max(current_max[1][1], current_max[1][2]), B3 + max(current_max[1][0], current_max[1][2]), C3 + max(current_max[1][0], current_max[1][1])]
[dp1, dp2, dp3]
Dp array = []
10 40 70 <- [[10, 40, 70]]
20 50 80 <- [[10, 40, 70], [90, 120, 120]]
30 60 90 <- [[10, 40, 70], [90, 120, 120], [150, 180, 210]]

for i in range():
    for j in range:
        dp[i][j]= ?
"""
# IIT WORKS1!!!
import sys
#all_data = sys.stdin.read().split('\n')
all_data = ['3', '10 40 70', '20 50 80', '30 60 90']
all_data = ['1','100 10 1']
number_of_rows = int(all_data[0])
activities = [_.split() for _ in all_data[1:]] # Spliting up the numbers
# print([[int(i) for i in j] for j in activities])
activities = [[int(i) for i in j] for j in activities]
# print(activities, "\n")
#p = [[0,0,0] for x in range(number_of_rows)]
current_array = [activities[0]]
for x in range(number_of_rows - 1):
    current_array.extend([[0,0,0]])
# print(activities, "\n", current_array)
# print(current_array)
# for day in range(1, number_of_rows):
#     print("DAY", current_array[day])
#     for j in range(3):
#         print(day,"DAY",current_array[day])
for day in range(1, number_of_rows):
    # print("DAY",day, current_array[day])
    current_array[day][0] = activities[day][0] + max(current_array[day - 1][1], current_array[day - 1][2])
    current_array[day][1] = activities[day][1] + max(current_array[day - 1][0], current_array[day - 1][2])
    current_array[day][2] = activities[day][2] + max(current_array[day - 1][0], current_array[day - 1][1])
    # print(current_array[day][2], activities[day][2],current_array[day - 1][0], current_array[day - 1][1])
    # print("Activity",current_array)
print(max(current_array[-1]))



"""
import sys
all_data = sys.stdin.read().split('\n')
row = all_data[0]
points = [_.split() for _ in all_data[1:]]
binary_a, binary_b, binary_c = ["A"], ["B"], ["C"]
root = [binary_a, binary_b, binary_c]

def makeTree(length, arr):
    useable = ["A", "B", "C"]
    for i in range(length):

"""



"""a, b, c = [], [], []
for row in all_data[1:]:
    row = row.split()
    a.append(row[0]); b.append(row[1]); c.append(row[2])
"""

