# Back to it
from aocd import get_data
text = [i.split("   ") for i in get_data(day=1, year=2024).split("\n")]
l1 = sorted([int(i[0]) for i in text])
print(l1)
l2 = sorted([int(i[1]) for i in text])
t = 0
print(sum([abs(l2[i]-l1[i]) for i in range(len(l2))]))

s2 = [0 for i in range(int(1e6))]
for i in l2:
    s2[i] += 1
t = 0
for i in range(len(l1)):
    t += l1[i] * s2[l1[i]]
print("Answer part 2:", t)