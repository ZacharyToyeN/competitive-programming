lastName = input("Enter your last name: ")
if 65 <= ord(lastName[0].upper()) <= 76:
    print("Your vice-principal is Ms. Stadnyk")
elif 77 <= ord(lastName[0].upper()) <= 90:
    print("Your vice-principal is Mr. Pollice")
else:
    print("ERROR")