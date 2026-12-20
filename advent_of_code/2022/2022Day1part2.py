from aocd import get_data
text = get_data(day=1, year=2022).split("\n")

elfs_total = []
cur_count = 0
top3_total = 0
for calorie in text:
    if not calorie:
        elfs_total.append(cur_count)
        cur_count = 0
    else:
        cur_count += int(calorie)
for i in range(3):
    top = max(elfs_total)
    top3_total += top
    elfs_total.remove(top)
print(top3_total)