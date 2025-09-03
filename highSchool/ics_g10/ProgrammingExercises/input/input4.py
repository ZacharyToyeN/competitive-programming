origin = input("Origin:  ")
destination = input("Destination: ")
distance = int(input("Distance between " + origin + " and " + destination + ": "))
# 3 lines into 1
#distance = int(input("Distance between " + input("Origin:  ") + " and " + input("Destination: ") + ": "))
print("If you drive at 80km/h the trip will take ", round(distance/80, 2), " hours.")
print("If you fly at 600km/h the trip will take ", round(distance/600, 2), " hours.")