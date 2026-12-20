from aocd import get_data
import re # We learn a little regex
import copy
text = [[int(i) for i in line.split(" ")] for line in get_data(day=9, year=2023).split("\n")]

def rec2(a):
    go = False
    for i in a:
        if a != 0: go = True
    if not go: return 0
    new_arr = []
    for i in range(len(a)-1):
        new_arr.append(a[i+1] - a[i])
    difference = rec2(new_arr)
    return a[0] - difference
    # part 1
    # return a[-1] + difference

def rec(a):
    go = False
    for i in a:
        if a != 0: go = True
    if not go: return 0
    new_arr = []
    for i in range(len(a)-1):
        new_arr.append(a[i+1] - a[i])
    difference = rec(new_arr)
    return a[-1] + difference

tot = 0
tot2 = 0
for data in text:
    tot += rec(data)
    tot2 += rec2(data)
    
print("Part 1",tot)
print("part 2",tot2)