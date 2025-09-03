# export AOC_SESSION=53616c7465645f5fd352d64003c81dbb4e8a7d532937a35251eba65fe767f22985ae2c84ddd08ce5f13a3777a9c80acc04b9ab4fa8b214ca903705fe52eb5afe
from aocd import get_data
text = get_data(day=11, year=2022).split('\n')
monkeys = [] # 0 position = False
for i in range(8): # num of monkeys
    monkey_num = i
    lines = [text[j].split() for j in range(6)]
    start_items = lines[1][2:]
    operation = lines[2][4:]
    test_div = lines[3][-1] # or [4][4]
    if_true = lines[4][-1]
    if_false = lines[5][-1]
    print([start_items,operation,test_div,if_true,if_false])
    monkeys.append([start_items,operation,test_div,if_true,if_false])
    text = text[7:]
# Done setting up input
items_touched = [0 for i in range(8)] # Each index is a monkey

for i in range(20): # Num of rounds
    for count, monkey in enumerate(monkeys[1:]):
        for i in monkey[0]: # Items the monkey has
            items_touched[count] += 1 # Touched
            

print(monkeys)