import time
import random
list_of_numbers = list(random.randint(0,1000001) for i in range(5))

#print(list_of_numbers)
def merge_sort(L):
    if len(L) == 1:
        return L

    mid = len(L)//2
    left = merge_sort(L[:mid])
    right = merge_sort(L[mid:])

    # Both lists are sorted

    ret_list = []
    while left and right:
        if left[0] < right[0]:
            ret_list.append(left[0])
            left.pop(0)
        elif left[0] > right[0]:
            ret_list.append(right[0])
            right.pop(0)
        else:
            ret_list.append(right[0])
            ret_list.append(left[0])
            right.pop(0)
            left.pop(0)

    if left:
        ret_list.extend(left)
    if right:
        ret_list.extend(right)

    return ret_list

start_time = time.time()
merge_sort(list_of_numbers)
stop_time = time.time()
print("--- %s seconds Merge---" % (stop_time - start_time))
list_of_numbers = list(random.randint(0, 10000) for i in range(10000))



def quick_sort(sequence):
    if len(sequence) <= 1:
        return sequence
    pivot = sequence.pop()

    greater_numbers = []
    lesser_numbers = []
    for number in sequence:
        if number > pivot:
            greater_numbers.append(number)
        else:
            lesser_numbers.append(number)
    return quick_sort(lesser_numbers) + [pivot] + quick_sort(greater_numbers)

start_time = time.time()
quick_sort(list_of_numbers)
stop_time = time.time()
print("--- %s seconds Quick---" % (stop_time - start_time))







def insertion_sort2(numbers):
    for count, number in enumerate(numbers):
        temp = number
        place = binary_search2(numbers, number, 0, count)
        numbers.pop(count)
        numbers.insert(place,number)

    return numbers

def binary_search2(list_num, target, low, high):
    if low > high:
        return low
    mid = (low+high)//2
    #mid = (list_num[0] + list_num[-1])//2
    if target == list_num[mid]:
        return mid
    elif target > list_num[mid]:
        return binary_search2(list_num, target, mid+1,high)
    else:
        return binary_search2(list_num, target, low, mid-1)

start_time = time.time()
insertion_sort2(list_of_numbers)
stop_time = time.time()
print("--- %s seconds Binary Insertion Sort ---" % (stop_time - start_time))



def insertion_sort(numbers):
    for count, number in enumerate(numbers):
        for element in numbers[:count]:
            #print(number,element)
            if number <= element:
                temp = number
                numbers.pop(count)
                numbers.insert( numbers.index(element) ,number)
                break

    return numbers

start_time = time.time()
insertion_sort(list_of_numbers)
stop_time = time.time()
print("--- %s seconds Insertion---" % (stop_time - start_time))


def selection_sort(numbers):
    for count, i in enumerate(numbers):
        smallest, index_of_number = numbers[-1], 0
        #print(numbers[count:], smallest)
        for counter, j in enumerate(numbers[count:]):
            if j <= smallest:
                smallest = j
                index_of_number = counter + count
        to_add = smallest
        #print(smallest)
        numbers.pop(index_of_number)
        numbers.insert(count, to_add)
    return numbers

start_time = time.time()
selection_sort(list_of_numbers)
stop_time = time.time()
print("--- %s seconds Seperation---" % (stop_time - start_time))


def bubble_sort(numbers):
    for i in range(len(numbers)):
        for j in range(len(numbers)-1):
            #ok ok
            if numbers[i] < numbers[j]:
                #holding = numbers[i]
                #numbers[i] = numbers[j]
                #numbers[j] = holding
                numbers[i],numbers[j] = numbers[j],numbers[i] # works!

    return numbers

start_time = time.time()
bubble_sort(list_of_numbers)
stop_time = time.time()
print("--- %s seconds Bubble---" % (stop_time - start_time))