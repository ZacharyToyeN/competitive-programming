"""Canadian Computing Competition: 2018 Stage 1, Junior #2
You supervise a small parking lot which has  parking spaces.
Yesterday, you recorded which parking spaces were occupied by cars and which were empty.
Today, you recorded the same information.
How many of the parking spaces were occupied both yesterday and today?

5
CC..C
.CC..
-> 1
"""
print("hi")
ans = 0
parking_lot = input("Parking Lot? ").split('\n')
print("parking_lot")
for i in range(len(parking_lot[1])):
    if parking_lot[1][i] == 'C' and parking_lot[2][i] == 'C':
        ans += 1
print(ans)