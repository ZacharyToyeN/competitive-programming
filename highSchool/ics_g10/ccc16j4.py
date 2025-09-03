# lets say that every 10 min is 1km TOTAL commute is 12 km
# while in traffic totalDistance += 1 and totalTime += 20min
# while not in traffic totalDistance += 1 and totalTime += 10 min
inputedTime = input("Enter the start time: ").split(":")
totalDistance = 0
totalTime = 0
hour = int(inputedTime[0])
minute = int(inputedTime[1])

while totalDistance != 12:
    # Conversion
    if minute >= 60:
        hour += 1
        minute -= 60
    if hour == 24:
        hour = 0

    if 7 <= hour < 10 and minute < 60 or 15 <= hour < 19 and minute < 60:
        totalDistance += 1
        minute += 20
    else:
        totalDistance += 1
        minute += 10

    print("Time", hour, ":", minute, sep="")

if len(str(hour)) == 1:
    hour = '0' + str(hour)
if len(str(minute)) == 1:
    minute = '0' + str(minute)

print("Arrival Time: ", hour, ":", minute, sep="")