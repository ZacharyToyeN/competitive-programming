# Back to python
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