# export AOC_SESSION=53616c7465645f5fd352d64003c81dbb4e8a7d532937a35251eba65fe767f22985ae2c84ddd08ce5f13a3777a9c80acc04b9ab4fa8b214ca903705fe52eb5afe
from aocd import get_data
text = get_data(day=10, year=2022).split('\n')

x = 1
time = 0
total_str = 0
for i in range(len(text)):
    if text[i] == 'noop':
        time += 1
        if time % 20 == 0 and time in [20,60,100,140,180,220]:
            #print("noop",total_str,x,time)
            total_str += x * time
        #print('noop')
    else:
        time += 1
        if time % 20 == 0 and time in [20,60,100,140,180,220]:
            #print("addx, mid",total_str,x,time)
            total_str += x * time
        time += 1
        if time % 20 == 0 and time in [20,60,100,140,180,220]:
            #print("addx, end",total_str,x,time)
            total_str += x * time
        split_txt = text[i].split()
        added_val = int(split_txt[1])
        x += added_val
        #print(added_val, x)

print(f"The total signal strength is {total_str}")

# Part 2
time = 0
CRT = [['.' for i in range(40)] for j in range(6)]
CRT = ['.' for i in range(40*6)]
sprite = 1
for i in range(len(text)):
    #print(sprite)
    if text[i] == 'noop':
        time += 1
        print(time, [sprite-1,sprite,sprite+1])
        if time in [sprite-1,sprite,sprite+1]:
            print(time//40,time%40)
            CRT[time] = '#'

    else:
        print(time, [sprite-1,sprite,sprite+1])
        time += 1
        if time in [sprite-1,sprite,sprite+1]:
            print(time//40,time%40)
            CRT[time] = '#'
        print(time, [sprite-1,sprite,sprite+1])
        time += 1
        if time in [sprite-1,sprite,sprite+1]:
            print(time//40,time%40)
            CRT[time] = '#'

        added_val = int(text[i].split()[1])
        sprite += added_val



for count,i in enumerate(CRT):
    print(i,end='')
    if count % 40 == 0:
        print()