from random import randint
import time
import numpy
random_int = list(randint(0,1000001) for i in range(10000))

print(random_int)

start_time = time.time()
int_sorted = random_int.sort()
print(int_sorted)
print("--- %s seconds ---" % (time.time() - start_time))
