total = 0
count = 0
while True:
    x = float(input("Enter mark: "))
    if x == -1:
        break
    else:
        total += x
        count += 1
print("The average is",round(total/count, 2))