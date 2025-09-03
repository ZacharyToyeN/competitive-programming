# export AOC_SESSION=53616c7465645f5f2beabbf8d42f9feeead0eccca177bfcd62f88688a8c35bad5960c8be33962b5e6d30b00f6008d1eda284f46c50b96abb2f2f731b5f975510
from aocd import get_data
text = get_data(day=8, year=2024).split('\n')
# text = ['............',
# '........0...',
# '.....0......',
# '.......0....',
# '....0.......',
# '......A.....',
# '............',
# '............',
# '........A...',
# '.........A..',
# '............',
# '............',]
anti = [[0 for j in range(len(text[i]))] for i in range(len(text))]

signals = []
for i in range(len(text)):
    for j in range(len(text[i])):
        if text[i][j] != '.' and text[i][j] not in signals:
            signals.append(text[i][j])

for s in signals:
    sigs = []
    for i in range(len(text)):
        for j in range(len(text[i])):
            if text[i][j] == s:
                sigs.append([i,j])
    # print(s, sigs)
    for i in range(len(sigs)):
        a, b = sigs[i]
        for j in range(i+1, len(sigs)):
            c, d = sigs[j]
            if 2*a-c >= 0 and 2*b-d >= 0 and 2*a-c < len(text) and 2*b-d < len(text):
                anti[2*a-c][2*b-d] = 1
                # print("allocate at ",2*a-c,",",2*b-d)
            if 2*c-a >= 0 and 2*d-b >= 0 and 2*c-a < len(text) and 2*d-b < len(text):
                anti[2*c-a][2*d-b] = 1
                # print("allocate at ",2*c-a,",",2*d-b)

t = 0
for i in range(len(text)):
    for j in range(len(text[i])):
        t += anti[i][j]
print(t)




# p2
anti = [[0 for j in range(len(text[i]))] for i in range(len(text))]

signals = []
for i in range(len(text)):
    for j in range(len(text[i])):
        if text[i][j] != '.' and text[i][j] not in signals:
            signals.append(text[i][j])

for s in signals:
    sigs = []
    for i in range(len(text)):
        for j in range(len(text[i])):
            if text[i][j] == s:
                sigs.append([i,j])
    print(s, sigs)
    for i in range(len(sigs)):
        a, b = sigs[i]
        for j in range(i+1, len(sigs)):
            c, d = sigs[j]
            xc = a-c
            x = 0
            yc = b-d
            y = 0
            while a+x >= 0 and b+y >= 0 and a+x < len(text) and b+y < len(text):
                anti[a+x][b+y] = 1
                x += xc
                y += yc
                # print("allocate at ",2*a-c,",",2*b-d)
            xc = c-a
            x = 0
            yc = d-b
            y = 0
            while c+x >= 0 and d+y >= 0 and c+x < len(text) and d+y < len(text):
                anti[c+x][d+y] = 1
                x += xc
                y += yc
                # print("allocate at ",2*c-a,",",2*d-b)

t = 0
for i in range(len(text)):
    for j in range(len(text[i])):
        t += anti[i][j]
print(t)