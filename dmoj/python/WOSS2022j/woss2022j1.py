total_money = int(input())
items = list(map(int, input().split()))
if items[0] + items[1] * 4 + items[2] * 7 <= total_money:
    print("Time to go shopping!")
else:
    print("You cannot afford them all.")
