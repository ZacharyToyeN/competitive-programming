# Cord compression + prefix array
from aocd import get_data
text = [i.split("\n") for i in get_data(session="53616c7465645f5f2bce1af682117c0ac1625ea687dd1e8225309ed67d0fd9a8aa2761414afa1b5819b2830b49e42d948ced9f2d9c805bc8c61eebaa64911991", day=5, year=2025).split("\n")]
text = [text[i][0] for i in range(len(text))]

# text = ["5-8","0-2","7-7","","0","1","2","3","4","5","6","7","8","9","10"]

compress = []
last = 0
for i in range(len(text)):
    # print(i)
    last =i
    if(text[i] == ''):
        break
    [a, b] = text[i].split("-")
    if (int(a) not in compress): compress.append(int(a))
    if (int(b) not in compress): compress.append(int(b))
    if (int(b)+1 not in compress): compress.append(int(b)+1)
compress.append(1e16)

compress.sort()
map = {}
for i in range(len(compress)):
    map[compress[i]] = i

prefix = [0]*len(compress)
for i in range(last):
    # print(text[i])
    [a, b] = text[i].split("-")
    prefix[map[int(a)]] += 1
    prefix[map[int(b)]+1] -= 1

for i in range(1, len(prefix)):
    prefix[i] += prefix[i-1]

t=0
for i in range(last+1, len(text)):
    # binary search the prefix
    h = 0
    l = len(compress)-1
    m = (h+l)//2
    val = int(text[i])
    while(h <= l):
        m = (h+l)//2
        if(compress[m] < val):
            h = m+1
        else:
            l = m-1
    if(compress[l+1] <= val):
        l = l+1
    # print("VAL:", val, "H:", h, "L:", l, "M:", m)
    if (prefix[l] != 0):
        # print(text[i], "YES")
        t+=1
    else:
        # print(text[i], "NO")
        pass

print(t)

t=0
for i in range(len(prefix)-1):
    if(prefix[i] != 0):
        t += compress[i+1]-compress[i]
print(t)
print(len(compress))
# print(prefix)