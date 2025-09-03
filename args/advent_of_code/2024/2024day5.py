# export AOC_SESSION=53616c7465645f5f2beabbf8d42f9feeead0eccca177bfcd62f88688a8c35bad5960c8be33962b5e6d30b00f6008d1eda284f46c50b96abb2f2f731b5f975510
from aocd import get_data
text = get_data(day=5, year=2024).split('\n')
order = [[0 for j in range(100)] for i in range(100)]

i = 0
while text[i]:
    way = text[i].split('|')
    order[way[0]][way[1]] = 1
    i+=1

while i < len(text):
    l = text[i].split(',')
    built = []
    for i in l:
        placement = len(l)
        while placement:
            if

    i += 1
