largest = -1000000000
for i in range(10):
    x = int(input("Enter a number "))
    if x > largest:
        largest = x
print(largest)