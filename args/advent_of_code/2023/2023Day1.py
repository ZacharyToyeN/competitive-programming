# Back to python
#_ga=GA1.2.929000708.1701446550; _gid=GA1.2.1683729077.1701446550; session=53616c7465645f5f0a1d06caeddd55a2b8fdc2da0396b8858eb9ede85a7d18059854ec8c273438205e876b2236b475e858a95b5d1d4e7af4a9e2d0088875a5ce; _ga_MHSNPJKWC7=GS1.2.1701446551.1.1.1701446765.0.0.0
# export AOC_SESSION=53616c7465645f5f0a1d06caeddd55a2b8fdc2da0396b8858eb9ede85a7d18059854ec8c273438205e876b2236b475e858a95b5d1d4e7af4a9e2d0088875a5ce
from aocd import get_data
text = get_data(day=1, year=2023).split("\n")
translate = ['one', 'two','three','four','five', 'six', 'seven','eight', 'nine']
tot = 0
for line in text:
    for i in range(len(line)):
        if line[i].isnumeric():
            tot += int(line[i])*10
            break

    for i in range(len(line)-1, -1, -1):
        if line[i].isnumeric():
            tot += int(line[i])
            break
print("Answer for p1 is: ", tot)


tot2 = 0
for line in text:
    for i in range(len(line)):
        finished = False
        for j in range(len(translate)):
            # if (i + len(translate[j]) >= len(line)): continue
            if(line[i: i+len(translate[j])] == translate[j]):
                tot2 += (j+1)*10
                finished = True
                break
        if(finished): break

        if line[i].isnumeric():
            tot2 += int(line[i])*10
            break


    for i in range(len(line)-1, -1, -1):
        finished = False
        for j in range(len(translate)):
            # if (i + len(translate[j]) >= len(line)): continue
            if(line[i: i+len(translate[j])] == translate[j]):
                tot2 += (j+1)
                finished = True
                break
        if(finished): break

        if line[i].isnumeric():
            tot2 += int(line[i])
            break

print("The answer for p2 is", tot2)