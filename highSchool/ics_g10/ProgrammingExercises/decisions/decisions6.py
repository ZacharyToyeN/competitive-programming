name_1 = input("Enter first name: ")
name_2 = input("Enter second name: ")
if name_1[0].upper() > name_2[0].upper():
    print(name_2 + "\n" + name_1)
else:
    print(name_1 + "\n" + name_2)