num = int(input("Enter a number between 1 and 12: "))
months = ["January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"]
for number in range(12):
    if num == number:
        print(months[number-1])