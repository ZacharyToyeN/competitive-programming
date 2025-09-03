year = int(input("Enter a year: "))

if year % 400 == 0:
    print(year, "is leap")
elif year % 100 == 0:
    print(year, "is not leap")
elif year % 4 == 0:
    print(year, "is leap")
else:
    print(year, "is not leap")

"""
if year % 4 == 0:
    if year % 100 == 0:
        if year % 400 == 0:
            print("leap")
        else:
            print("not leap")
    else:
        print("leap")
else:
    print("not leap")
"""