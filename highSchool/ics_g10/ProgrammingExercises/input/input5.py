# 1 line solution
#print("The volume of the sphere is", round(4/3*3.1415*int(input("Radius of sphere: "))**3, 2),"cubic units.")
pi = 3.1415
radius = int(input("Radius of sphere: "))
print("The volume of the sphere is", round(4/3*pi*radius**3, 2),"cubic units.")