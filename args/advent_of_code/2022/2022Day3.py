
# export AOC_SESSION=53616c7465645f5fd352d64003c81dbb4e8a7d532937a35251eba65fe767f22985ae2c84ddd08ce5f13a3777a9c80acc04b9ab4fa8b214ca903705fe52eb5afe
"""
from aocd import get_data
text = get_data(day=3, year=2022).split("\n")
# Find letter that is in both
# Each bag is half the line
total_prio = 0
for rucksack in text:
    rucksack1 = set(item for item in rucksack[:int(len(rucksack) / 2)])
    rucksack2 = set(item for item in rucksack[int(len(rucksack) / 2):])
    item_in_both = rucksack1.intersection(rucksack2)
    #print(rucksack1,rucksack2,item_in_both)
    prio = ord(list(item_in_both)[0]) # a = 1, b = 2 . .. . A = 27,B = 28
    #print(prio,prio - ord('a'),prio -ord('A'))
    if prio >= ord('a') and prio <= ord('z'):
        prio = prio - ord('a') + 1
    elif prio >= ord('A') and prio <= ord('Z'):
        prio = prio - ord('A') + 1 + 26
    total_prio += prio
print(total_prio)
"""
# Part 2

from aocd import get_data
text = get_data(day=3, year=2022).split("\n")
# Find letter that is in every 3 bags, bags are now the full line
total_prio = 0
for rucksack in range(0, len(text), 3):
    rucksack1 = set(item for item in text[rucksack])
    rucksack2 = set(item for item in text[rucksack + 1])
    rucksack3 = set(item for item in text[rucksack + 2])
    item_in_both = rucksack1.intersection(rucksack2).intersection(rucksack3)
    #print(rucksack1,rucksack2,item_in_both)
    prio = ord(list(item_in_both)[0]) # a = 1, b = 2 . .. . A = 27,B = 28
    #print(prio,prio - ord('a'),prio -ord('A'))
    if prio >= ord('a') and prio <= ord('z'):
        prio = prio - ord('a') + 1
    elif prio >= ord('A') and prio <= ord('Z'):
        prio = prio - ord('A') + 1 + 26
    total_prio += prio
print(total_prio)