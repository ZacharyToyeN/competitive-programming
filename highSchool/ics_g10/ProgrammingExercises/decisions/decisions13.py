year = int(input("Enter a year "))
month = int(input("Enter a month "))
if 1 <= month <= 12:
    if month == 2:
        if year % 4 == 0:
            if year % 100 == 0:
                print("28")
            else:
                print("29")
        else:
            print("28")
    elif month <= 7:
        if month % 2 == 0:
            print("30")
        elif month % 2 == 1:
            print("31")
    elif month > 7:
        if month % 2 == 0:
            print("31")
        elif month % 2 == 1:
            print("30")
    else:
        print("ERROR")
else:
    print("Month not in range")