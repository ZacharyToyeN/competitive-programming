# export AOC_SESSION=53616c7465645f5f2beabbf8d42f9feeead0eccca177bfcd62f88688a8c35bad5960c8be33962b5e6d30b00f6008d1eda284f46c50b96abb2f2f731b5f975510
from aocd import get_data
text = get_data(day=9, year=2024)
# text= "2333133121414131402"
l = []
check = 0
for i in range(len(text)):
    if i % 2 == 0:
        l = l + [i/2]*int(text[i])
        check += int(text[i])
    else:
        l = l + [None]*int(text[i])

end = len(l)-1
for i in range(len(l)):
    if i == end:
        if l[i] == None:
            end -= 1
        break
    if l[i] == None:
        while l[end] == None and i < end:
            end -= 1
        l[i] = l[end]
        end -= 1

t = 0
for i in range(check):
    t += i*int(l[i])
print(t)


l = []
check = 0
for i in range(len(text)):
    if text[i] == 0: continue
    if i % 2 == 0:
        l = l + [[int(i/2),int(text[i])]]
        check += int(text[i])
    else:
        l = l + [[None,int(text[i])]]
# print(l)

i = len(l)-1
while i != 0:
    if l[i][0] == None:
        i -= 1
        continue
    # print(l[i])
    for j in range(0,i+1,1):
        # print(l[j])
        if l[j][0] == None and l[j][1] >= l[i][1]:
            empty = [None, l[j][1] - l[i][1]]
            inser = (l[j][1] != l[i][1])
            l[j] = l[i]
            l[i] = [None, l[i][1]]
            if inser:
                l.insert(j+1,empty)
                i += 1
                # print("good")
            # if i == len(l)-1: print(l)
            break

    i -= 1
# print(l)
counter = 0
t = 0
for a in range(len(l)):
    if l[a][0] == None:
        counter += l[a][1]
        continue
    for j in range(l[a][1]):
        t += l[a][0] * counter
        counter += 1
print(t)