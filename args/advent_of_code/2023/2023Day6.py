# export AOC_SESSION=53616c7465645f5f0a1d06caeddd55a2b8fdc2da0396b8858eb9ede85a7d18059854ec8c273438205e876b2236b475e858a95b5d1d4e7af4a9e2d0088875a5ce
from aocd import get_data
import re # We learn a little regex
text = get_data(day=6, year=2023).split("\n")
times = [int(i) for i in re.sub("\s+"," ",text[0][5:].strip()).split(" ")]
dists = [int(i) for i in re.sub("\s+"," ",text[1][9:].strip()).split(" ")]
print(times)
print(dists)

tot = 1
for race in range(len(times)):
    for i in range(1, times[race]):
        if i * (times[race] - i) > dists[race]:
                # highest time, - lowest time, (then make it inclusive)
            tot *= ((times[race] - i) - i + 1)
            break
print("The answer to p1 is",tot)

time = int(re.sub("\s+","",text[0][5:]))
dist = int(re.sub("\s+","",text[1][9:]))
for i in range(1, time):
    if i * (time - i) > dist:
        # highest time, - lowest time, (then make it inclusive)
        print("The answer to p2 is",((time- i) - i + 1))
        break


