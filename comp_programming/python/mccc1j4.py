"""
https://dmoj.ca/problem/mccc1j4
WORKS

koosaga lives on a street with  houses, all equally spaced apart. Each house either has the lights on or off. koosaga rates a house with a score equal to the minimum distance, in house units, that he must travel to be at a house that has its lights on.
koosaga wants to compute the sum of the ratings of all the houses on his street.

Constraints
1 < 10^6
At least one house will always have its lights on.

Input Specification
The first line contains a single positive integer, .
The next line contains a binary string. If the th character of the string is 1, then the th house has its lights on. Otherwise, the th character of the string is 0 and that house has its lights off.

11000001
1 bit = 0 points
2 bit = 0 points
3 bit = 1 point
4 bit = 2 points
5 bit = 3 points
6 bit = 2 points
7 bit = 1 point
8 bit = 0 points

This can probably be done in O(N)
Go throught it linearly then if you find a 0 start a counter, once a 1 is found call a function to count points, at the end of the
"""
import sys
#all_data = sys.stdin.read().split('\n') # Uncomment this for the solution
all_data = [7,'0001'] # Test Case
houses = str(all_data[1])
off_streak = 0
points_total = 0
edge = True
def points(num_of_off): # Takes in the number of off houses in a row
    total = 0
    for i in range(1, num_of_off // 2 + 1):
        total += i * 2
    if num_of_off % 2 == 1: # for odd amounts
        total += num_of_off // 2 + 1
    return total

def edge_points(num_of_off):
    total = 0
    for i in range(num_of_off + 1):
        total += i
    return total

for house in range(len(houses)):
    if houses[house] == '0':
        off_streak += 1
    else: # It's a 1
        if edge == True:
            points_total += edge_points(off_streak)
        else:
            points_total += points(off_streak)
        edge = False
        off_streak = 0

points_total += edge_points(off_streak)
print(points_total)






