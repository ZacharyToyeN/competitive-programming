# export AOC_SESSION=53616c7465645f5f2beabbf8d42f9feeead0eccca177bfcd62f88688a8c35bad5960c8be33962b5e6d30b00f6008d1eda284f46c50b96abb2f2f731b5f975510
from aocd import get_data
import re
text = get_data(day=3, year=2024)
print(sum([int(i[0])*int(i[1]) for i in re.findall("mul[(]([0-9]+),([0-9]+)[)]",text)]))

funcs = re.findall("mul[(]([0-9]+),([0-9]+)[)]|(do[(][)])|(don't[(][)])",text)
t = 0
on = 1
for func in funcs:
    if func[2]: on = 1
    elif func[3]: on = 0
    else: t += (int(func[0]) * int(func[1])) * on
print(t)