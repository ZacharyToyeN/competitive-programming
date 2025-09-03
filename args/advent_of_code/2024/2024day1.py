# Back to it
# export AOC_SESSION=53616c7465645f5f2beabbf8d42f9feeead0eccca177bfcd62f88688a8c35bad5960c8be33962b5e6d30b00f6008d1eda284f46c50b96abb2f2f731b5f975510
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