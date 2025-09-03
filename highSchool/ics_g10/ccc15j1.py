month = int(input("Enter a month "))
day = int(input("Enter a day "))
if month < 2 or day < 18:
    print("Before")
elif month > 2 or day > 18:
    print("After")
else:
    print("Special")