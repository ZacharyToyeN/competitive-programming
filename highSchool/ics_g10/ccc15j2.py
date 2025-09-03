string = input("Enter a string ")
sad = string.count(":-(")
happy = string.count(":-)")
if sad > happy:
    print("Sad")
elif happy > sad:
    print("Happy")
elif happy == sad:
    print("Unsure")
else:
    print("None")