# export AOC_SESSION=53616c7465645f5f0a1d06caeddd55a2b8fdc2da0396b8858eb9ede85a7d18059854ec8c273438205e876b2236b475e858a95b5d1d4e7af4a9e2d0088875a5ce
from aocd import get_data
import re # We learn a little regex
import copy
text = get_data(day=5, year=2023).split("\n")
seeds = [int(i) for i in text[0].split(":")[1].strip().split(" ")]
seeds2 = [[seeds[i], seeds[i+1]] for i in range(0, len(seeds), 2)] # Pairs
seeds2 = [seeds2[0]]
updatedSeeds = []

updated = [False for i in range(len(seeds))]
text = [line for line in text if not re.match("[a-z]",line)][1:]

counter = 0
while(1):
    # print(counter)
    if(counter > len(text) - 1): break

    if text[counter] == '':
        updated = [False for i in range(len(seeds))]
        counter += 1
        continue

    # [0, 1, 2] is destination range start, source range start, range length
    data = [int(i) for i in text[counter].split(" ")]
    for seed in range(len(seeds)):
        if updated[seed]: continue
        if data[1] <= seeds[seed] and seeds[seed] <= data[1] + data[2] - 1:
            seeds[seed] = data[0] + seeds[seed] - data[1]
            updated[seed] = True
    counter += 1


counter = 0
stillNeeds = copy.copy(seeds2)
updated2 = [False for i in range(len(seeds2))]
while(1):
    if(counter > len(text) - 1): break

    if text[counter] == '':
        for i in range(len(seeds2)):
            updatedSeeds.append(seeds2[i])
        updated2 = [False for i in range(len(seeds))]
        counter += 1
        print("Lined",counter, len(seeds2), len(stillNeeds))
        stillNeeds = copy.deepcopy(updatedSeeds)
        seeds2 = copy.deepcopy(updatedSeeds)
        print("Lined",counter, len(seeds2), len(stillNeeds))
        updatedSeeds = []
        print("Lined",counter, len(seeds2), len(stillNeeds))
        continue


    print("Line",counter, len(seeds2), len(stillNeeds))
    for seed in range(len(stillNeeds)):
        data = [int(i) for i in text[counter].split(" ")]

        low = stillNeeds[seed][0]
        high = stillNeeds[seed][1]
        rLow = data[1]
        rHigh = data[1] + data[2]
        source = data[0]

        # if rLow <= low and high <= rHigh:
        #     updatedSeeds.append(source + low - rLow, source + high - rLow)
        #     updated


        print(counter,"Data",stillNeeds[seed])
        # Fully contained
        if data[1] <= stillNeeds[seed][0] and stillNeeds[seed][1] <= data[1] + data[2] - 1:
            updatedSeeds.append([data[0] + stillNeeds[seed][0] - data[1], data[0] + stillNeeds[seed][1] - data[1]])
            continue
        # Not contained
        # if data[1] < stillNeeds[seed][1] or stillNeeds[seed][0] > data[1] + data[2] - 1:
        #     stillNeeds.append([stillNeeds[seed][0],stillNeeds[seed][1],False])
        #     continue

        # partial containment
        if data[1] >= stillNeeds[seed][0] and stillNeeds[seed][1] <= data[1] + data[2] - 1:
            # stillNeeds.append([stillNeeds[seed][0],data[1]-1])
            updatedSeeds.append([data[0] + stillNeeds[seed][0] - data[1], data[0] + stillNeeds[seed][1] - data[1]])
        # elif data[1] <= stillNeeds[seed][0] and stillNeeds[seed][1] >= data[1] + data[2] - 1:
        #     updatedSeeds.append([data[0] + stillNeeds[seed][0] - data[1], data[0] + data[1]+data[2]-1 - data[1]])
        #     stillNeeds.append([data[1]+data[2], stillNeeds[seed][1]])
        # elif data[1] >= stillNeeds[seed][0] and stillNeeds[seed][1] >= data[1] + data[2] - 1: # completly overlaps
        #     stillNeeds.append([stillNeeds[seed][0], data[1]])
        #     stillNeeds.append([data[1]+data[2], stillNeeds[seed][1]])
        #     updatedSeeds.append([data[0], data[0] + data[1] - 1])

    counter += 1
    if(counter == 6): break

lowest = 0x3f3f3f3f3f3f3f3f
for seed in seeds:
    if(seed <= lowest): lowest = seed
print("The answer to part 1 is", lowest)


lowest = 0x3f3f3f3f3f3f3f3f
for seed in seeds2:
    if(seed[0] <= lowest): lowest = seed[0]
print("The answer to part 2 is", lowest)


# left, right, array
def check(l, r, a):