# _ga=GA1.2.1724915183.1670129036; _gid=GA1.2.1357544761.1670129036; ru=53616c7465645f5f40227643dbb1f6d135bb62f760180d717c8a30739ab3d149; session=53616c7465645f5fd352d64003c81dbb4e8a7d532937a35251eba65fe767f22985ae2c84ddd08ce5f13a3777a9c80acc04b9ab4fa8b214ca903705fe52eb5afe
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