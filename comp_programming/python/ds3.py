# https://github.com/Kevinwen1999/PEG-DMOJ-Solutions/blob/master/segment%20tree%20test.cpp

# https://dmoj.ca/problem/ds3
# Too lazy to restart this and rewrite it in c++
# Please don't be lazy

# Segment tree BUT I need 3 segment trees
# 1 to store min of all elements
# 1 to store GCF (greatest common factor)
# INDEXING STRUCTURE: element 1 is at index 1, index 1 contains the block that stores the value for the whole tree.
#                     i*2 and i*2+1 are the childern of i
import sys
from math import ceil, log2, gcd
input = sys.stdin.readline
# def gcf(x, y): # Faster than checking every value between max(x,y) and 0
#     if x == -1 and y == -1:
#         return -1
#     if x == -1:
#         return y
#     if y == -1:
#         return x
#     while(y):
#        x, y = y, x % y
#     return abs(x)

# all_data = sys.stdin.read().split('\n')[:-1] # Uncomment this for the solution
# all_data = ['5 5', '1 1 4 2 8','C 2 1 6','M 2 4','G 2 3','C 2 1','Q 1 5' ''][:-1]
arr_len, operations = map(int, input().split()) # Important data
# Number of element in the array
# Number of operations to preform
# arr = [0 for _ in range(arr_len)] # Preallocation of memory is suppose to be faster
arr = list(map(int, input().split()))
TSZ = ceil(log2(arr_len)) # The height of the segment tree
new_len = 2 ** TSZ # The total size of the segment tree array
min_segtree = [float('inf') for _ in range(new_len)] + arr + [float('inf') for _ in range(new_len - len(arr))] # Fill the back half of the segment tree
gcf_segtree = [1 for _ in range(new_len)] + arr + [-1 for _ in range(new_len - len(arr))] # Everything has to have a GCF of 1 or -1
# Starts at 1 goes up to
equal_gcf_segtree = [0 for _ in range(new_len)] + [1 for _ in range(len(arr))] + [0 for _ in range(new_len - len(arr))] # Q l r query, let G = G l r query. how many times does G appear in Q l r?
# Memory of min_segtree is 2 * 2 ** ceil(log2(n)), where n is the len of the array (I can't math this good)
for i in range(new_len - 1, 0, -1): # Build up the min segment tree
    min_segtree[i] = min(min_segtree[i * 2], min_segtree[i * 2 + 1]) # Basic stuff I still understand
    gcf_segtree[i] = gcd(gcf_segtree[i * 2], gcf_segtree[i * 2 + 1]) # Same thing !

    if gcf_segtree[i] == gcf_segtree[i * 2]:
        equal_gcf_segtree[i] += equal_gcf_segtree[i * 2] # Left side is the same
    if gcf_segtree[i] == gcf_segtree[i * 2 + 1]:
        equal_gcf_segtree[i] += equal_gcf_segtree[i * 2 + 1] # Right side is the same
    # Dont be dumb
    print(gcf_segtree[i] == gcf_segtree[i * 2],equal_gcf_segtree[i * 2], gcf_segtree[i] == gcf_segtree[i * 2 + 1], equal_gcf_segtree[i * 2+1], equal_gcf_segtree[i] == 0, equal_gcf_segtree[i])


# Right. time for functions
# This updates and it's indexing starts at 1
def update(index, value):
    # Min segtree
    index += new_len# Shift it to the original values
    min_segtree[index] = value # Update
    gcf_segtree[index] = value
    while index > 1: # Update parents
        min_segtree[index // 2] = min(min_segtree[index], min_segtree[index ^ 1]) # XOR add 1 if even, subtracts 1 if odd (who even knew this was a thing)
        gcf_segtree[index // 2] = gcd(gcf_segtree[index], gcf_segtree[index ^ 1])
        equal_gcf_segtree[index//2] = 0
        if gcf_segtree[index//2] == gcf_segtree[index]:
            equal_gcf_segtree[index//2] += equal_gcf_segtree[index] # Left side is the same
        if gcf_segtree[index//2] == gcf_segtree[index ^ 1]:
            equal_gcf_segtree[index//2] += equal_gcf_segtree[index ^ 1] # Right side is the same
        # Stop being dumb no need for a default of 1, its default 0
        # Update euqal_gcf_segtree here
        index //= 2


# Min query, from DM::OJ min_segtree
def min_query(index, segment_start, segment_end, left, right):
    if left <= segment_start and segment_end <= right: # The segment is contained
        return min_segtree[index]
    if right <= segment_start or left >= segment_end:
        return float('inf')
    middle = (segment_start + segment_end) // 2
    l = min_query(index * 2, segment_start, middle, left, right)
    r = min_query(index * 2 + 1, middle, segment_end, left, right)
    return min(l, r)

def gcf_query(index, seg_left, seg_right, left, right):
    if left <= seg_left and right >= seg_right:
        return gcf_segtree[index]
    if right <= seg_left or left >= seg_right:
        return -1 # gcf of 1 and N is always N 
    mid = (seg_left + seg_right) // 2
    l = gcf_query(index * 2, seg_left, mid, left, right)
    r = gcf_query(index * 2 + 1, mid, seg_right, left, right)
    if l == -1: # There is no l
        return r
    if r == -1: # There is no r
        return l
    if l == -1 and r == -1: # No gcfs
        return 1
    return gcd(l, r)

# Not sure
def equal_gcf_query(i, sl, sr, left, right, val):
    if right <= sl or left >= sr:
        return -1
    if left <= sl and right >= sr:
        if gcf_segtree[i] == val: # The gcf is equal to the gcf at i, so add all
            print("cur at",gcf_segtree[i], i)
            return equal_gcf_segtree[i]
        return 0 # can't be in lower values because gcf only goes down
    l = equal_gcf_query(i * 2, sl, (sl + sr) // 2, left, right, val)
    r = equal_gcf_query(i * 2 + 1, (sl + sr) // 2, sr, left, right, val)
    print("Finally equal gcf", l, r)
    if l == -1 and r == -1: # No gcfs
        return 0
    if l == -1: # There is no l
        return r
    if r == -1: # There is no r
        return l
    print("Returing ", l + r, l ,r)
    return l + r


    """
    5 2                 base arr
       equal_gcf      1 1 2 2 2 0 0 0
    s 3 2 1 2 2 1 0 | 1 1 1 1 1 1 1 1
    ----------------------------------
seg   1 2 3 4 5 6 7 | 8 9 a b c d e f

    Q 1 4 -> segment 2
    Q 3 5 -> segments a, b, c <-- if the gcf changed between these segments how to do??
    Q 2 5 -> segments 4, 5 Needs to store the gcf, then if the gcf changes, so store the GCF value of the query
             val = GCF of the query,
    """

for task in range(operations):
    print("Min", min_segtree)
    print("Gcf", gcf_segtree)
    print("Num", equal_gcf_segtree)
    task = input().split()
    task[1], task[2] = int(task[1]), int(task[2]) # Int, can't use map
    if task[0] == 'C':
        update(task[1]-1, task[2])
    elif task[0] == 'M':
        print(min_query(1, 0, new_len, task[1] - 1, task[2]))
    elif task[0] == 'G':
        print(gcf_query(1, 0, new_len, task[1] -1, task[2] ))
    elif task[0] == 'Q':
        temp = gcf_query(1, 0, new_len, task[1]-1, task[2])
        print("temp is", temp)
        print(equal_gcf_query(1, 0, new_len, task[1] - 1, task[2], temp))




"""
5 5
1 1 4 2 8
C 2 16
M 2 4
G 2 3
C 2 1
Q 1 5

"""