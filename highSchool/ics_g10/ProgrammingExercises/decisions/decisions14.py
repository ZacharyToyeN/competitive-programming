x = int(input("Enter x: "))
y = int(input("Enter y: "))
if x == 0 or y == 0:
    print("The point (" + str(x) + "," + str(y) + ") is not in a quadrant")
else:
    if x > 0:
        if y > 0:
            quadrant = '1'
        else:
            quadrant = '4'
    if x < 0:
        if y > 0:
            quadrant = '2'
        if y < 0:
            quadrant = '3'
    print("The point (", x, ",", y, ") is in quadrant", quadrant, sep="")