# export AOC_SESSION=53616c7465645f5f2beabbf8d42f9feeead0eccca177bfcd62f88688a8c35bad5960c8be33962b5e6d30b00f6008d1eda284f46c50b96abb2f2f731b5f975510
from aocd import get_data
text = [[int(j) for j in i.split(" ")] for i in get_data(day=2, year=2024).split("\n")]
ans = 0
for line in text:
    inc = 1
    if line[0] > line[1]:
        inc = -1
    if line[0] == line[1]: continue
    b = 0
    for i in range(1, len(line)):
        if (line[i] - line[i-1])*inc > 3 or (line[i] - line[i-1])*inc < 1: b = 1
    if b == 1: continue
    ans += 1
print(ans)


# p2
text = [[int(j) for j in i.split(" ")] for i in get_data(day=2, year=2024).split("\n")]
# text = [[int(i) for i in "2 4 7 9 11 14 19".split(" ")]]
ans = 0
for line in text:
    inc = 1
    bad = 0
    if line[0] > line[1]:
        inc = -1
    if line[0] == line[1]: bad = 100

    last = line[0]
    for i in range(1, len(line)):
        if (line[i] - last)*inc > 3 or (line[i] - last)*inc < 1:
            bad += 1
        else: last = line[i]
    if bad <= 1: ans += 1
    else: # remove 1
        line = line[::-1]
        inc = 1
        bad = 0
        if line[0] > line[1]:
            inc = -1
        if line[0] == line[1]: bad = 100

        last = line[0]
        for i in range(1, len(line)):
            if (line[i] - last)*inc > 3 or (line[i] - last)*inc < 1:
                bad += 1
            else: last = line[i]
        if bad <= 1: ans += 1

print(ans)
