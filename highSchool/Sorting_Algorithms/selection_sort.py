# Break with dupes
import random
list_of_numbers = list(random.randint(0, 100) for i in range(100))
failure = [91, 33, 61, 38, 71, 62, 66, 32, 33, 5]
def sep_sort(numbers):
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


print(list_of_numbers)
#print(sep_sort(failure))
print(sep_sort(list_of_numbers))


# 1 | 8 4 2 9
# 1 2 | 8 4 9
# 1 2 4 | 8 9
# 1 2 4 8 | 9
# 1 2 4 8 9 |





"""
import random

random_numbers = list(random.randint(1,100) for i in range(100))

def selection_sort(numbers):



def smallest(list_num):
    return for i in list_num
"""