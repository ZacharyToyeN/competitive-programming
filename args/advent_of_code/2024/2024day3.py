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