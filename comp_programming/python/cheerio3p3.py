# add at most 2N numbers where N is the number of items already in the array, let a be the number
# for i in the array
# It adds numbers
# i + a, i - a
# Starting with 2 is good
# 2, 3, 4 -> 1,2,3,4,5,6,7
# 2, 3, 4, 5 -> 8,9
# 2, 3, 4, 6 -> 8,9,10
# 2, 3, 4, 8 -> 10,11,12
# 2, 3, 4, 12 -> 8,9,10,14,15,16
# 2, 3, 4, 9 -> 11, 12, 13
# 2, 3, 4, 9, 12 -> 1 - 16, 21 # Solution for 16

import os
os.system('clear')
arr = [2,3,4,5,9,13,16,27]
numbers = set()
for i in range(len(arr)):
    for j in range(i+1,len(arr)):
        numbers.add(arr[i] + arr[j])
        numbers.add(arr[i] - arr[j])
        numbers.add(arr[j] - arr[i])
print([i for i in sorted(list(numbers)) if i > 0])
# There is a pattern but I can't find it