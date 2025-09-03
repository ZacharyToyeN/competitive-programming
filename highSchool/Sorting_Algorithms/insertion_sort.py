import time
import random
list_of_numbers = list(random.randint(0, 100) for i in range(10))
failure = [91, 33, 61, 38, 71, 62, 66, 32, 33, 5]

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
print(f'Sorted List: \t{insertion_sort(list_of_numbers)}')
stop_time = time.time()
print("--- %s seconds ---" % (stop_time - start_time))



# 1 12 4 2  | 5