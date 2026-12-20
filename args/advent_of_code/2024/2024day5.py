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
