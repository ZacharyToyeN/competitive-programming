wins = 0
loss = 0
for num in range(6):
    if input("Enter result of game " + str(num + 1) + ": ").upper() == 'W':
        wins += 1
    else:
        loss += 1
if wins >= 5:
    print("The team qualifies for group A")
elif 4 >= wins >= 3:
    print("The team qualifies for group B")
elif 2 >= wins >= 1:
    print("The team qualifies for group C")
else:
    print("The team does not qualify for any group")

