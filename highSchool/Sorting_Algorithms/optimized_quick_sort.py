# no it doesn't work

from random import randint
from time import time
from statistics import median

random_int = list(randint(0,1001) for i in range(5))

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


start_time = time()
print(f'Sorted List: \t{quick_sort(random_int)}')
print("--- %s seconds ---" % (time() - start_time))





"""# Python3 implementation of QuickSort
from random import randint
from time import time

# Function to find the partition position
def partition(array, low, high):

  # Choose the rightmost element as pivot
  pivot = array[high]

  # Pointer for greater element
  i = low - 1

  # Traverse through all elements compare each element with pivot
  for j in range(low, high):
    if array[j] <= pivot:
      # If element smaller than pivot is found swap it with the greater element pointed by i
      i = i + 1

      # Swapping element at i with element at j
      (array[i], array[j]) = (array[j], array[i])

  # Swap the pivot element with the greater element specified by i
  (array[i + 1], array[high]) = (array[high], array[i + 1])

  # Return the position from where partition is done
  return i + 1

# Function to perform quicksort
def quick_sort(array, low, high):
  if low < high:

    # Find pivot element such that
    # element smaller than pivot are on the left
    # element greater than pivot are on the right
    pi = partition(array, low, high)

    # Recursive call on the left of pivot
    quick_sort(array, low, pi - 1)

    # Recursive call on the right of pivot
    quick_sort(array, pi + 1, high)



# Driver code
random_int = list(randint(0,1000001) for i in range(10000))

start_time = time()
quick_sort(random_int, 0, len(random_int) - 1)
print(f'Sorted array: {random_int}')
print("--- %s seconds ---" % (time() - start_time))










# How to find a better pivot or how to start Papers Please(3kyu codewars)
from random import randint
from time import time
from statistics import median

random_int = list(randint(0,1001) for i in range(50))

def quick_sort(sequence):
    if len(sequence) <= 1:
        return sequence
    #items = [sequence[0], sequence[round(len(sequence)/2)], sequence[len(sequence)-1]]
    pivot = sequence.pop()
    lesser = []
    greater = [number if number <= pivot else lesser.append(number) for number in sequence]
    print(lesser + [pivot] + greater)
    return quick_sort(lesser + [pivot] + greater)
    #return quick_sort([number for number in sequence if number <= pivot]) + [pivot] + quick_sort([number for number in sequence if number > pivot])

start_time = time()
print(f'Sorted List: \t{quick_sort(random_int)}')
print("--- %s seconds ---" % (time() - start_time))
"""