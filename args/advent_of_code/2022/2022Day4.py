# export AOC_SESSION=53616c7465645f5fd352d64003c81dbb4e8a7d532937a35251eba65fe767f22985ae2c84ddd08ce5f13a3777a9c80acc04b9ab4fa8b214ca903705fe52eb5afe
from aocd import get_data
text = get_data(day=4, year=2022).split("\n")
# tasks[which pair][which person in the pair][0 for min, 1 for max]
#print(tasks)
tasks = [[[int(k) for k in j] for j in i] for i in [[j.split('-') for j in i.split(',')] for i in text]] # Hellish list comp
#tasks = [list(map(int, j)for j in i) for i in [[j.split('-') for j in i.split(',')] for i in text]] # still dont know how to use map with list comp

#print(tasks)
output = 0
for elf_pair in tasks:
    if (elf_pair[0][0] <= elf_pair[1][0] and elf_pair[0][1] >= elf_pair[1][1]) or (elf_pair[0][0] >= elf_pair[1][0] and elf_pair[0][1] <= elf_pair[1][1]):
        output += 1

# Then elf 1's largest needs to be bigger than elf 0's and vicversa
print(f"There are {output} complete overlaps")
# PART 2
total_partial_overlap = 0
for pair in tasks:
    if (pair[0][0] <= pair[1][0] and pair[0][1] >= pair[1][0]) or (pair[1][0] <= pair[0][0] and pair[1][1] >= pair[0][0]):
        total_partial_overlap += 1
print(f"There are {total_partial_overlap} partial/complete overlaps")