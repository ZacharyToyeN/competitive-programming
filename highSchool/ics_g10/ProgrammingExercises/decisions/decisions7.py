largest = int(input("Enter a number: "))
for i in range(4):
    number = int(input("Enter a number: "))
    if number > largest:
        largest = number
print("The largest number is", largest)