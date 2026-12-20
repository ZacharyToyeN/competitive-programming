from aocd import get_data

text = [i.split("\n") for i in get_data(session="53616c7465645f5f2bce1af682117c0ac1625ea687dd1e8225309ed67d0fd9a8aa2761414afa1b5819b2830b49e42d948ced9f2d9c805bc8c61eebaa64911991", day=9, year=2025).split("\n")]
# text = [
#     "7,1",
# "11,1",
# "11,7",
# "9,7",
# "9,5",
# "2,5",
# "2,3",
# "7,3",
# ]
text = [i[0].split(",") for i in text]
print(text)
for i in range(len(text)):
    for j in range(len(text[i])):
        text[i][j] = int(text[i][j])
b = 0
p1 = []
p2 = []
for i in range(len(text)):
    for j in range(len(text)):
        if(abs(text[i][0]-text[j][0]) * abs(text[i][1]-text[j][1]) > b):
            b = (abs(text[i][0]-text[j][0])+1) * (abs(text[i][1]-text[j][1])+1)    
print(b)


# part 2 | 2d prefix sum LOL
from aocd import get_data

text = [i.split("\n") for i in get_data(session="53616c7465645f5f2bce1af682117c0ac1625ea687dd1e8225309ed67d0fd9a8aa2761414afa1b5819b2830b49e42d948ced9f2d9c805bc8c61eebaa64911991", day=9, year=2025).split("\n")]
# text = [
#     "7,1",
# "11,1",
# "11,7",
# "9,7",
# "9,5",
# "2,5",
# "2,3",
# "7,3",
# ]
text = [i[0].split(",") for i in text]
for i in range(len(text)):
    for j in range(len(text[i])):
        text[i][j] = int(text[i][j])

# text.sort()
# for i in range(len(text)):
#     pass
b = 0
a = 0
for i in range(len(text)):
    for j in range(len(text)):
        if(abs(text[i][0]-text[j][0]) * abs(text[i][1]-text[j][1]) > b):
            b = (abs(text[i][0]-text[j][0])+1) * (abs(text[i][1]-text[j][1])+1)
            a = max(a, text[i][0])
            a = max(a, text[i][1])
            a = max(a, text[j][0])
            a = max(a, text[j][0])

print(a)

# 4771394644 wrong