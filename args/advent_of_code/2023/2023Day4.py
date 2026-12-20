from aocd import get_data
text = get_data(day=4, year=2023).split("\n")
cards = [1 for _ in range(len(text))]
# 11:27
tot = 0
cnt = 0
for line in text:
    important = line.split(':')[1].lstrip()
    winning = [num for num in important.split('|')[0].split(' ') if(num != '')]
    myNums = [num for num in important.split('|')[1].split(' ') if(num != '')]
    wins = 0
    for num in myNums:
        if num in winning: wins += 1

    if wins != 0: tot += pow(2, wins - 1)
    for i in range(wins):
        if i + cnt + 1>= len(cards): continue
        cards[cnt + i + 1] += cards[cnt]

    cnt += 1

print("Answer part 1",tot)
print("Answer for part 2",sum(cards)) # 8721694997 too high