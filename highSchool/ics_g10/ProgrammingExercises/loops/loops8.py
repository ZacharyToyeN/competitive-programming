greatest = "z"
while True:
    name = input("Enter a name: ")
    if name == 'quit':
        break
    elif name.upper() < greatest:
        greatest = name
print("The name with the lowest alphabetical value is",greatest)