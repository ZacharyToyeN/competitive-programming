from aocd import get_data
text = get_data(day=1, year=2022).split("\n")

#print(text)

highest = 0
cur_count = 0
for calorie in text:
    if not calorie:
        if cur_count > highest:
            highest = cur_count
        cur_count = 0
    else:
        cur_count += int(calorie)
print(highest)