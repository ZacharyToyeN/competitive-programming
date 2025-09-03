# Ask Adwait why it works slammed head against keyboard, stole some code and now it works. . .

import time
import random
list_of_numbers = list(random.randint(0, 100) for i in range(10))
failure = [91, 33, 61, 38, 71, 62, 66, 32, 33, 5]

def insertion_sort2(numbers):
    for count, number in enumerate(numbers):
        temp = number
        place = binary_search2(numbers, number, 0, count)
        print(numbers,place,number)
        numbers.pop(count)
        numbers.insert(place,number)

    return numbers

def binary_search2(list_num, target, low, high):
    if low > high:
        return low
    #print(list_num[low:high])
    mid = (low+high)//2
    #mid = (list_num[0] + list_num[-1])//2
    if target == list_num[mid]:
        return mid
    elif target > list_num[mid]:
        return binary_search2(list_num, target, mid+1,high)
    else:
        return binary_search2(list_num, target, low, mid-1)

print(f"UNSORTED LIST: {list_of_numbers}")
start_time = time.time()
print(f'Sorted List: \t{insertion_sort2(list_of_numbers)}')
stop_time = time.time()
print("--- %s seconds --- Binary Insertion Sort" % (stop_time - start_time))