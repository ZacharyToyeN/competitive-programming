import random



"""
#list_of_numbers = list(random.randint(0, 100) for i in range(10))
list_of_numbers = [77, 15, 8, 63, 3, 1, 100, 6, 0, 95]

def mergeSort(numbers):
    if len(numbers) == 1:
        return [numbers]
    mid = len(numbers) // 2
    left = numbers[:mid]
    right = numbers[mid:]
    
    # Recursive call on each half
    mergeSort(left)
    mergeSort(right)
    print(numbers, left,right)
    
    # Two iterators for traversing the two halves
    i = 0
    j = 0
    
    # Iterator for the main list
    k = 0
    
    while i < len(left) and j < len(right):
        if left[i] <= right[j]:
            
          # The value from the left half has been used
          numbers[k] = left[i]
          
          # Move the iterator forward
          i += 1
        else:
            numbers[k] = right[j]
            j += 1
        
        # Move to the next slot
        k += 1
        
    # For all the remaining values
    while i < len(left):
        numbers[k] = left[i]
        i += 1
        k += 1
        
    while j < len(right):
        numbers[k]=right[j]
        j += 1
        k += 1
    return numbers

print(mergeSort(list_of_numbers))
"""
list_of_numbers = [77, 15, 8, 63, 3, 1, 4, 6, 0, 95]


def merge_sort(numbers):
    if len(numbers) == 1:
        return [numbers]

    mid = len(numbers)//2
    left = numbers[:mid]
    right = numbers[mid:]
    
    left = merge_sort(left)
    right = merge_sort(right)
    new = []
    #print(left,right)
    while left and right:
        if left[0] < right[0]:
            new.append(left[0])
            left.pop(0)
        else:
            new.append(right[0])
            right.pop(0)
        print(new,left,right)
        #else:
        #   new.append(right[0])
        #   new.append(left[0])
        #   right.pop(0)
        #   left.pop(0)
    
    if left:
        new.extend(left)
    if right:
        new.extend(right)
    #print(new,left,right)
    return new

print(list_of_numbers)
print(merge_sort(list_of_numbers))

"""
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
"""