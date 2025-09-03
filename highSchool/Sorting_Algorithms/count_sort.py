# Really fast when the max number is low and the number of numbers is high
import random
MAX_NUM = 1000
LIST_LEN = int(1e5)
count = [0 for _ in range(MAX_NUM)]
list_of_numbers = list(random.randint(0, MAX_NUM - 1 ) for i in range(LIST_LEN)) # numbers to be sorted
for i in list_of_numbers:
    count[i] += 1
# print(count) # Number of each number

# Making a list now
outlist = [0 for _ in range(LIST_LEN)]
tot = 0
for c, i in enumerate(count):
    for j in range(tot, tot + i):
        outlist[j] = c
    tot += i
# List
# print(outlist)