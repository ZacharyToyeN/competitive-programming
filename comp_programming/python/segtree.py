
# # https://dmoj.ca/problem/segtree

# # Can square root decompostion work? aka 1 layer segment tree
# # Segment tree to find min value
# import sys
# import math
# # all_data = sys.stdin.read().split('\n')[:-1] # Uncomment this for the solution
# all_data = ['8 10','35232','390942','649675','224475','18709','100000009','100000009','100000009','Q 1 3','M 4 475689','Q 2 3','Q 1 3','Q 1 2','Q 3 3','Q 2 3','M 2 645514','M 2 680746','Q 0 4', ''][:-1]

# numbers = list(map(int, all_data[0].split())) # Important data
# arr_len = numbers[0] # Number of element in the array
# operations = numbers[1] # Number of operations to preform

# segtree = [0 for i in range(arr_len * 2)] # This is my segment tree
# # Adding original elements
# for i in range(arr_len):
#     segtree[arr_len + i] = int(all_data[i + 1]) # n + i so that the back half of the array is the original array and i + 1 because data starts at 1
# # Addings the parents in
# """ arr_len = 4
# Start:  [0,0,0,0,1,2,3,4]
# First:  [0,0,0,7,1,2,3,4] # i = 3, i * 2 = index 6 and 7    (3 + 4)
# Sec:    [0,0,3,7,1,2,3,4] # i = 2, i * 2 = index 4 and 5    (1 + 2)
# Third:  [0,10,3,7,1,2,3,4] # i = 1, i * 2 = index 2 and 3   (3 + 7)
# Fourth: [10,10,3,7,1,2,3,4] # i = 0, i * 2 = index 0 and 1  (0 + 10) # un-needed
# """

# for i in range(arr_len - 1, 0, -1):
#     segtree[i] = min(segtree[2 * i], segtree[2 * i + 1])
# # Done setting up input and segment tree


# def update(index, value):
#     global segtree
#     segtree[index + arr_len] = value
#     index += (arr_len - 1)

#     # print(value)
#     while index > 1:
#         # print(index, segtree)
#         # print(segtree)
#         # problem when index = 3 then index//2 == 1, and it looks at 3,4
#         # if index = 5 then index//2 == 2, and it looks at 5,6
#         if index % 2 == 1:
#             segtree[index // 2] = min(segtree[index - 1], segtree[index])
#         else:
#             segtree[index // 2] = min(segtree[index + 0], segtree[index + 1])
#         # print(index, index + 1)
#         index = index // 2
#     # print(segtree)


# # Stolen code
# # l, r is the query range, segL, segR are is the search range and i is the position i think
# def query(i, segL, segR, l, r):
#     # print(i, segL, segR, l, r)
#     if l <= segL and r >= segR:
#         # print(i,segtree)
#         return segtree[i]

#     if r <= segL or l >= segR:
#         return int(10e10)



#     mid = segL + (segR - segL) // 2
#     # print(mid)
#     # Takes the index parents, and the left segment and right segments, i believe
#     left  = query(i * 2 + 1, segL, mid, l, r)
#     right = query(i * 2 + 2, mid + 1, segR, l, r)
#     return min(left, right)

# # Wrapper function for my queries
# def use_query(l, r):
#     return query(0, 0, len(segtree) - 1, l, r)

# # Driver
# for task in all_data[arr_len + 1:]:
#     task = task.split()
#     task[1], task[2] = int(task[1]), int(task[2]) # Int, can't use map
#     if task[0] == 'M':
#         # print("Before update", segtree, task[1:])
#         update(task[1],task[2])
#         print("After update", segtree, task[1:])
#     elif task[0] == 'Q':
#         #print(query(0,0,len(segtree),1,3))
#         print(use_query(task[1], task[2]))
# """
# Ideal ->
#                      0
#                      1
#               2             3
#          4       5       6       7
#       8    9   10 11   12 13   14 15
# =========================================================================================

# [0, 35232, 35232, 390942, 224475, 35232, 390942, 649675, 224475, 475689] is a segment tree
# THAT LOOKS LIKE THIS
# I f***ing hate this WHY must you hurt me like this.  . . . update no longer breaks
#                 *0*
#                 *1*
#         /------35232,
# *2* 35232,_______|__________
#     /            |          \
#    /         390942,      224475,
#   /         / *3* \       / *4* \
# 35232, 390942, 649675, 224475, 475689]
#  *5*    *6*     *7*     *8*      *9*

# """




"""
import sys
from math import ceil,log2;
# all_data = sys.stdin.read().split('\n')[:-1] # Uncomment this for the solution
all_data = ['8 10','35232','390942','649675','224475','18709','100000009','100000009','100000009','Q 1 3','M 4 475689','Q 2 3','Q 1 3','Q 1 2','Q 3 3','Q 2 3','M 2 645514','M 2 680746','Q 0 4', ''][:-1]
all_data = ['5 10','35232','390942','649675','224475','18709','Q 1 3','M 4 475689','Q 2 3','Q 1 3','Q 1 2','Q 3 3','Q 2 3','M 2 645514','M 2 680746','Q 0 4', ''][:-1]
numbers = list(map(int, all_data[0].split())) # Important data
arr_len = numbers[0] # Number of element in the array
operations = numbers[1] # Number of operations to preform
arr = [0 for i in range(arr_len)]
for i in range(arr_len):
    arr[i] = int(all_data[i + 1])






#  A recursive function to get the
# minimum value in a given range
# of array indexes. The following
# are parameters for this function.

#     segTree --> Pointer to segment tree
#     index --> Index of current node in the
#         segment tree. Initially 0 is
#         passed as root is always at index 0
#     segment_start & segment_end --> Starting and ending indexes
#                 of the segment represented
#                 by current node, i.e., segTree[index]
#     query_left & query_right --> Starting and ending indexes of query range
def query(segTree, segment_start, segment_end, query_left, query_right, index) :
    # If segment of this node is outside the given range
    if (segment_end <= query_left or segment_start >= query_right) :
        return float('inf')
    # If segment of this node is a part of given range, then return the min of the segment
    if (query_left <= segment_start and query_right >= segment_end) :
        return segTree[index]


    # If a part of this segment overlaps with the given range
    mid = (segment_start + segment_end) // 2
    return min(query(segTree, segment_start, mid, query_left, query_right, 2 * index), query(segTree, mid + 1, segment_end, query_left, query_right, 2 * index + 1))


def _query(i, segL, segR, l, r):
    if r <= segL or l >= segR:
        return float('inf')
    if l <= segL and r >= segR:
        #print(i, segL, segR, l, r)
        return segTree[i]
    mid = (segL+segR)//2
    return min(query(i*2, segL, mid, l, r), query(i * 2 + 1, mid, segR, l, r))

def build_seg_tree(arr, segment_start, segment_end, segTree, index) :
    if (segment_start == segment_end) :
        segTree[index] = arr[segment_start]
        return arr[segment_start]

    mid = (segment_start + segment_end) // 2
    segTree[index] = min(build_seg_tree(arr, segment_start, mid, segTree, index * 2), build_seg_tree(arr, mid + 1, segment_end, segTree, index * 2 + 1))
    return segTree[index]




new_arr_len = ceil(log2(arr_len))
max_size = 2 * 2**new_arr_len
segTree = [float('inf') for _ in range(max_size)] # pads with extra 0s
new_arr_len = 2**new_arr_len
for i in range(arr_len):
    # print(int(all_data[i + 1]), i)
    segTree[new_arr_len + i] = int(all_data[i + 1]) # n + i so that the back half of the array is the original array and i + 1 because data starts at 1
for i in range(new_arr_len - 1, 0, -1):
    segTree[i] = min(segTree[2 * i], segTree[2 * i + 1])
#build_seg_tree(arr, 0, arr_len - 1, segTree, 0)
print(segTree)


# arr = [1, 3, 2, 7, 9, 11]
# function to update a tree node
def updateTreeNode(p, value, tree):
    # print("UPDATING,",p,value)
    tree[p + new_arr_len] = value
    p = p + new_arr_len
    i = p

    while i > 1 :
        # print(i, i//2, tree[i // 2], tree[i], tree[i ^ 1])
        tree[i // 2] = min(tree[i], tree[i ^ 1]) # ^ is a XOR, for the last bit of the number in base 2
        i = i // 2

# Build segment tree from given array


query_left = 0; # Starting index of query range
query_right = 4; # Ending index of query range

for task in all_data[arr_len + 1:]:
    task = task.split()
    task[1], task[2] = int(task[1]), int(task[2]) # Int, can't use map
    if task[0] == 'M':
        # print("Before update", segtree, task[1:])
        updateTreeNode(task[1], task[2], segTree)
        #print("After update", segTree, task[1:])
    elif task[0] == 'Q':
        print(_query(0, 0, len(segTree) - 1,task[1], task[2]))
        #print(query(segTree, 1, new_arr_len - 1, task[1], task[2], 1))

        #print("Minimum of values in range [", task[1], ",",task[2], "]", "is =", RMQ(segTree, arr_len, task[1], task[2]))
# Print minimum value in arr[query_left..query_right]
# print("Minimum of values in range [", query_left,",", query_right, "]", "is =", RMQ(segTree, arr_len, query_left, query_right))
print(segTree)
"""

import sys
from math import ceil,log2
# all_data = sys.stdin.read().split('\n')[:-1] # Uncomment this for the solution
all_data = ['8 10','35232','390942','649675','224475','18709','100000009','100000009','100000009','Q 1 3','M 4 475689','Q 2 3','Q 1 3','Q 1 2','Q 3 3','Q 2 3','M 2 645514','M 2 680746','Q 0 4', ''][:-1]
all_data = ['5 10','35232','390942','649675','224475','18709','Q 1 3','M 4 475689','Q 2 3','Q 1 3','Q 1 2','Q 3 3','Q 2 3','M 2 645514','M 2 680746','Q 0 4', ''][:-1]
numbers = list(map(int, all_data[0].split())) # Important data
arr_len = numbers[0] # Number of element in the array
operations = numbers[1] # Number of operations to preform
arr = [0 for _ in range(arr_len)] # Preallocation of memory is suppose to be faster, why am i even storing this
for i in range(arr_len): # Don't store values twice if MLE or TLE happens
    arr[i] = int(all_data[i + 1])

TSZ = ceil(log2(len(arr))) # The height of the segment tree
new_len = 2 ** TSZ # The total size of the segment tree array
segtree = [float('inf') for _ in range(new_len)] + arr + [float('inf') for _ in range(new_len - len(arr))] # Fill the back half of the segment tree
# Memory of segtree is 2 * 2 ** ceil(log2(n)), where n is the len of the array (I can't math this good)
for i in range(new_len - 1, 0, -1): # Build up the segment tree
    segtree[i] = min(segtree[i * 2], segtree[i * 2 + 1]) # Basic stuff I still understand

# Right. time for functions
# This updates and it's indexing starts at 1
def update(index, value, segtree):
    index += new_len # Shift it to the original values
    segtree[index] = value # Update
    while index > 1: # Update parents
        segtree[index // 2] = min(segtree[index], segtree[index ^ 1]) # XOR add 1 if even, subtracts 1 if odd (who even knew this was a thing)
        index //= 2

# Im scared
def query(index, segment_start, segment_end, left, right):
    #middle = (segment_start + segment_end) // 2
    # print(index, segtree[index])
    """
    if segment_start != middle:
        print("Range 1 = [", segment_start,":", middle,"]",min(segtree[new_len + segment_start:new_len + middle]),end='   \t')
    else:
        print("Range 1 = [", segment_start,":", middle,"]", segtree[segment_start],end='   \t')
    if segment_end != middle:
        print("Range 2 = [", middle, ':', segment_end ,  ']',min(segtree[middle + new_len: new_len + segment_end]))
    else:
        print("Range 2 = [", middle,":", segment_end ,"]", segtree[segment_start])
    """
    # print("Considering\t\t",index, segment_start, segment_end, left, right)
    if left <= segment_start and segment_end <= right: # The segment is contained
        # print("END contained\t\t",index, segment_start, segment_end, left, right,'\n')
        return segtree[index]
    # The left is past the end OR the right is past the start so it's no contained, == is done above
    if right <= segment_start or left >= segment_end:
        # print("END NOT contained\t",index, segment_start, segment_end, left, right,left <= segment_end, segment_start >= right,'\n')
        return float('inf')

    middle = (segment_start + segment_end) // 2
    # print(index, segtree[index])
    # print("Range 1 = [", segment_start,":", middle,"]",min(segtree[new_len + segment_start:new_len + middle]) ," Range 2 = [", middle, ':', segment_end,  ']',min(segtree[middle + new_len: new_len + segment_end]))
    l = query(index * 2, segment_start, middle, left, right)
    r = query(index * 2 + 1, middle, segment_end, left, right)
    # print("Partly contained\t", index, segment_start, segment_end, left, right, l, r)
    return min(l, r)
# print(segtree)
# update(4, 4000000, segtree)
# print(segtree)
# print(query(1,1,new_len - 1, 2, 4))
for task in all_data[arr_len + 1:]:
    task = task.split()
    task[1], task[2] = int(task[1]), int(task[2]) # Int, can't use map
    if task[0] == 'M':
        # print("Before update", segtree, task[1:])
        # print(task[1], task[2])
        update(task[1], task[2], segtree)
        # print("After update", segtree, task[1:])
    elif task[0] == 'Q':
        # print(task[1], task[2], arr[task[1]:task[2]])
        # print(segtree[8:])
        print(query(1, 0, new_len, task[1], task[2] + 1))
        # print(segtree,task[1], task[2] + 1)

"""
[inf, 35232, 35232, 475689, 35232, 224475, 475689, inf, 35232, 390942, 680746, 224475, 475689, inf, inf, inf]
 0     0-7    0-3    4-7     0-1    2-3      4-5   6-7    0      1       2        3       4      5    6    7
"""