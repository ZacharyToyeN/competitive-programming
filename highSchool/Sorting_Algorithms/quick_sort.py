import random
import time

random_int = list(random.randint(0,1001) for i in range(50))
start_time = time.time()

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
quick_sort(random_int)
stop_time = time.time()
print("--- %s seconds Quick---" % (stop_time - start_time))


print(f'Random List:\t{random_int} \nSorted List: \t{quick_sort(random_int)}')

print("--- %s seconds ---" % (time.time() - start_time))