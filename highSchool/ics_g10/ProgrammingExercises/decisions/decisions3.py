import math
#the math.floor is a joke because i have a 98.8 in math and it was rounded down :(
mark = math.floor(float(input("Enter test mark: ")))
if mark > 100 or mark < 0:
    print("Invaild Mark")
elif 90 <= mark <= 100:
    print("A+")
elif 80 <= mark < 90:
    print("A")
elif 70 <= mark < 80:
    print("B")
elif 60 <= mark < 70:
    print("C")
elif 50 <= mark < 60:
    print("D")
elif 0 <= mark < 50:
    print("E")
"""
mark = input("Enter test mark: ")
counter = 100
markCounter = 65
if mark > 100:
    print("Invaild mark")
while counter >= 50:
    if mark >= counter:
        print(chr(markCounter))
"""