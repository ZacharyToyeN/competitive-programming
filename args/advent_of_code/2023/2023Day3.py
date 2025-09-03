# export AOC_SESSION=53616c7465645f5f0a1d06caeddd55a2b8fdc2da0396b8858eb9ede85a7d18059854ec8c273438205e876b2236b475e858a95b5d1d4e7af4a9e2d0088875a5ce
from aocd import get_data
text = get_data(day=3, year=2023).split("\n")
# text = [
# '467..114..',
# '...*......',
# '..35..633.',
# '......#...',
# '617*......',
# '.....+.58.',
# '..592.....',
# '......755.',
# '...$.*....',
# '.664.598..',
# ]
graph = [[char for char in line] for line in text]
added = [[False for i in range(len(graph[i]))] for i in range(len(graph))]
tot = 0
tot2 = 0
MOVES = [[0,1],[0,-1],[1,0],[-1,0],[1,1],[-1,1],[1,-1],[-1,-1]]
for i in range(len(graph)):
    for j in range(len(graph[i])):
        if not graph[i][j].isnumeric() and not (graph[i][j] == '.'):
            numOfNums = 0
            toAdd = 1
            for move in MOVES:
                x = i + move[0]
                y = j + move[1]
                if (x < 0 or x >= len(graph) or y < 0 or y > len(graph[i])): continue
                if added[x][y]: continue
                if not graph[x][y].isnumeric(): continue

                # it's a symbol
                # Scan left and right for number
                lp = y
                rp = y
                while(lp >= 0):
                    if not graph[x][lp].isnumeric(): break
                    added[x][lp] = True
                    lp -= 1

                while(rp < len(graph[x])):
                    if not graph[x][rp].isnumeric(): break
                    added[x][rp] = True
                    rp += 1
                    
                tot += int(text[x][lp + 1: rp])
                toAdd *= int(text[x][lp + 1: rp])
                numOfNums += 1
            if numOfNums == 2: tot2 += toAdd


print("The answer the part 1 is", tot)
print("The answer to part 2 is",tot2)

