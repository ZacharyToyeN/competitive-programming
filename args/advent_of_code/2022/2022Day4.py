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