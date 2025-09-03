"""
https://dmoj.ca/problem/mccc4j3
5p

the not brute force approach
O(N) time I think
"""
import sys
all_data = sys.stdin.read().split('\n') # Uncomment this for the solution
points = all_data[1].split()
points = [int(x) for x in points]

def AndrewMood(points):
    left = 0
    right = sum(points)

    for i in range(len(points)):
        left += points[i]
        right -= points[i]
        if left == right:
            return i + 1
    return "Andrew is sad."

print(AndrewMood(points))


