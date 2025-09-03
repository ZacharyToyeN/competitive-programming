# export AOC_SESSION=53616c7465645f5fd352d64003c81dbb4e8a7d532937a35251eba65fe767f22985ae2c84ddd08ce5f13a3777a9c80acc04b9ab4fa8b214ca903705fe52eb5afe
from aocd import get_data
text = get_data(day=5, year=2022).split("\n")

# Parsing data is a PAINN for this day
# also why does it open at 12 AM ??!?/
stacks = [[]for i in range(10)]
for c,i in enumerate(text[:8]): # rows in the input
    counter = 1
    for j in range(1,10): #  because (] moment
        if text[c][counter] != ' ':
            stacks[j].append(text[c][counter])
        counter += 4
for c,stack in enumerate(stacks):
    print(f"{c}\t{stack}")
#print(amount, from_stack,to_stack)


# Making input by hand beacuse parsing it is ANNOYING AF
# stacks = [
#         [],
#         ['F','G','V','R','J','L','D'],
#         ['S','J','H','V','B','M','P','T'],
#         ['C','P','G','D','F','M','H','V'],
#         ['Q','G','N','P','D','M'],
#         ['F','N','H','L','J'],
#         ['Z','T','G','D','Q','V','F','N'],
#         ['L','B','D','F'],
#         ['N','D','V','S','B','J','M'],
#         ['D','L','G']]
count= 0
for movement in text[10:]:
    movement = movement.split()
    amount = int(movement[1])
    from_stack = int(movement[3])
    to_stack = int(movement[5])
    moving = stacks[from_stack][:amount]
    # moving = moving[::-1] # Uncomment for crate mover 9000
    stacks[from_stack] = stacks[from_stack][amount:]
    stacks[to_stack] = moving + stacks[to_stack]
    if count < 5:
        for c,stack in enumerate(stacks):
            print(f"{c}\t{stack}")
        print(amount, from_stack,to_stack)
        count += 1
output  = ''
for i in stacks[1:]:
    if i:
        output += i[0]
    else:
        output += ' '
print('\n\n')
for c,stack in enumerate(stacks):
    print(f"{c}\t{stack}")
print(amount, from_stack,to_stack)
print(f"The crates at the top of each stack are {output}")
