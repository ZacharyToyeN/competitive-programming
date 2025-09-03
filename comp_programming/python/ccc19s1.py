# https://dmoj.ca/problem/ccc19s1

# Brute force? nah
arr = [ [1, 2],
        [3, 4]]
s = input()
h = v = 0
for i in s:
    if i == 'V': v ^= 1 # XOR being useful
    else: h ^= 1
if h == 1: arr[0], arr[1] = arr[1], arr[0]
if v == 1: arr[0][0], arr[0][1], arr[1][0], arr[1][1] = arr[0][1], arr[0][0], arr[1][1], arr[1][0] # Don't worry about it
for i in arr:
    print(i[0], i[1])