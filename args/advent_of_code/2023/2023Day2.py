# export AOC_SESSION=53616c7465645f5f0a1d06caeddd55a2b8fdc2da0396b8858eb9ede85a7d18059854ec8c273438205e876b2236b475e858a95b5d1d4e7af4a9e2d0088875a5ce
from aocd import get_data
text = get_data(day=2, year=2023).split("\n")

colors = ['red', 'green', 'blue']
tot = 0
counter = 1
for line in text:
    game = int(line.split(":")[0][5:])
    line = line.split(":")[1][1:]
    pulls = line.split(";")
    impos = False
    # print("Line ", pulls)
    for pulled in pulls:
        drawed = pulled.split(", ")

        for i in range(len(drawed)):
            if drawed[i][0] == " ":
                drawed[i] = drawed[i][1:] # lstrip not working
        for i in range(len(drawed)):
            for color in range(len(colors)):
                if(drawed[i][len(drawed[i]) - len(colors[color]):] == colors[color]):
                    if(int(drawed[i][:len(drawed[i]) - len(colors[color]) - 1]) > color + 12):
                        impos = True
                        break
            if impos:
                break
    if not impos:
        print(counter)
        tot += counter
    counter += 1

print("Answer is ", tot)


# p2
tot = 0
counter = 1
for line in text:
    game = int(line.split(":")[0][5:])
    line = line.split(":")[1][1:]
    pulls = line.split(";")
    impos = False
    low = [0, 0, 0]
    for pulled in pulls:
        drawed = pulled.split(", ")

        for i in range(len(drawed)):
            if drawed[i][0] == " ":
                drawed[i] = drawed[i][1:] # lstrip not working

        for i in range(len(drawed)):
            for color in range(len(colors)):
                if(drawed[i][len(drawed[i]) - len(colors[color]):] == colors[color]):
                    if(int(drawed[i][:len(drawed[i]) - len(colors[color]) - 1]) > low[color]):
                        low[color] = int(drawed[i][:len(drawed[i]) - len(colors[color]) - 1])

    print(low)
    tot += low[0] * low[1] * low[2]
    counter += 1

print("Answer is ", tot)