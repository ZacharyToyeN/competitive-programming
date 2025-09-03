weight = int(input("Enter weight: "))
if 60 > weight:
    print("Light")
elif 80 > weight >= 60:
    print("Medium")
elif weight >= 80:
    print("Heavy")