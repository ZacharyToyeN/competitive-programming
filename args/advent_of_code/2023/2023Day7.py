# export AOC_SESSION=53616c7465645f5f0a1d06caeddd55a2b8fdc2da0396b8858eb9ede85a7d18059854ec8c273438205e876b2236b475e858a95b5d1d4e7af4a9e2d0088875a5ce
from aocd import get_data
import re # We learn a little regex
text = [i.split(" ") for i in get_data(day=7, year=2023).split("\n")]
# text = [
#     '32T3K 765',
#     'T55J5 684',
#     'KK677 28',
#     'KTJJT 220',
#     'QQQJA 483',
# ]
# text = [i.split(" ") for i in text]

# me when i have to make a custom comparator for a sort
def compare(hand1up, hand2up):
    strength = {"A":14, "K":13, "Q":12, "J":11, "T": 10, "9":9, "8":8, "7":7, "6":6, "5":5, "4":4, "3":3, "2":2, "1":1}

    hand1 = hand1up[0]
    hand2 = hand2up[0]
    hand1 = [strength[i] for i in hand1]
    hand2 = [strength[i] for i in hand2]
    hand1Sim = {} # similar
    hand2Sim = {}

    # Gets how many of each card they have
    for i in hand1:
        if i in hand1Sim:
            hand1Sim[i] += 1
        else:
            hand1Sim[i] = 1

    for i in hand2:
        if i in hand2Sim:
            hand2Sim[i] += 1
        else:
            hand2Sim[i] = 1


    # Checks parings and for full house
    same1 = 1
    fullHoused1Pair = False
    fullHoused1Trip = False
    for key in hand1Sim:
        if hand1Sim[key] > same1:
            same1 = hand1Sim[key]
        if hand1Sim[key] == 2 and fullHoused1Pair == True:
            print("Hand1 2 pair",hand1)
            same1 = 2.5
        if hand1Sim[key] == 2: fullHoused1Pair = True
        if hand1Sim[key] == 3: fullHoused1Trip = True

    if fullHoused1Pair and fullHoused1Trip and 3.5 > same1:
        same1 = 3.5

    same2 = 1
    fullHoused2Pair = False
    fullHoused2Trip = False
    for key in hand2Sim:
        if hand2Sim[key] > same2:
            same2 = hand2Sim[key]
        if hand2Sim[key] == 2 and fullHoused2Pair == True:
            print("Hand 2 pair",hand2)
            same2 = 2.5
        if hand2Sim[key] == 2: fullHoused2Pair = True
        if hand2Sim[key] == 3: fullHoused2Trip = True
    if fullHoused2Pair and fullHoused2Trip and 3.5 > same2:
        same2 = 3.5

    # high card
    if same1 == 1:
        highestSoFar = 0
        for key in hand1Sim:
            if(key > highestSoFar):
                highestSoFar = key
        same1 += highestSoFar * 0.01

    if same2 == 1:
        highestSoFar = 0
        for key in hand2Sim:
            if(key > highestSoFar):
                highestSoFar = key
        same2 += highestSoFar * 0.01

    # print(f"same1: {same1} same2: {same2}")
    if same1 > same2: # hand1 wins
        return True
    if same2 > same1: # hand2 wins
        return False
    # They are equal
    # Start checking cards in order
    for i in range(len(hand1)): # 5
        if hand1[i] > hand2[i]:
            return True
        if hand2[i] > hand1[i]:
            return False

    print("Error")
    print(f"same1: {same1} same2: {same2}")
    print(hand1Sim)
    print(hand2Sim)
    print(f"H1: {hand1} H2: {hand2}")
    return False # It's a tie


def quick_sort(sequence):
    if len(sequence) <= 1:
        return sequence
    pivot = sequence.pop()

    greater_numbers = []
    lesser_numbers = []
    for number in sequence:
        if compare(number, pivot):
            greater_numbers.append(number)
        else:
            lesser_numbers.append(number)
    return quick_sort(lesser_numbers) + [pivot] + quick_sort(greater_numbers)

# print(text[43][0], text[27][0])
# print("ans",compare(text[43][0], text[27][0]))

text = quick_sort(text)
tot = 0
for i in range(len(text)):
    tot += (i+1)*int(text[i][1])
    # print(int(text[i][1])*(i+1))
    print(text[i], i+1,int(text[i][1])*(i+1))
print("Part 1 ans",tot)

# 253903870 is too low?
# 253998185 isn't right