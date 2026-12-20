from aocd import get_data
text = get_data(day=6, year=2022)
place = 0
included = []
window = text[:4] # Window len is 4
for i in window:
    included.append(i)

for i in range(len(text) - 4):
    if len(included) == len(set(included)):
        place = i
        break

    included.remove(window[0])
    window = window[1:] + text[i]
    included.append(window[-1])
print(f"The marker is detected at {place}")


included = []
window = text[:14] # Window len is 14
for i in window:
    included.append(i)

for i in range(len(text) - 14):
    if len(included) == len(set(included)):
        place = i
        break

    included.remove(window[0])
    window = window[1:] + text[i]
    included.append(window[-1])
print(f"The marker is detected at {place} when the len is 14")