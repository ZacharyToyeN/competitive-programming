# number 1
height = float(input("Height of the triangle: "))
base = float(input("Base of the triangle: "))
print(height, " * ", base, "/2 = ", height*base/2, sep = "")
print("The area of your triangle is", height*base/2, "cm^2")
# number 2
first_name = input("What is your first name? ")
last_name = input("what is your last name? ")
middle_initial = input("What is your middle initial? ")
print("Your full name is " + first_name + middle_initial + last_name)
print("Your rogers account email might be: " + first_name + "." + last_name + "@rogers.com")
print("Your name as it would appear in the attendance is: " + last_name + "," + first_name)
# number 3
name_1 = input("Initials of friend 1: ")
age_1 = int(input("Age of " + name_1 + ": "))
name_2 = input("Initials of friend 2: ")
age_2 = int(input("Age of " + name_2 + ": "))
name_3 = input("Initials of friend 3: ")
age_3 = int(input("Age of " + name_3 + ": "))
name_4 = input("Initials of friend 4: ")
age_4 = int(input("Age of " + name_4 + ": "))
print("Initials\tAge\n======================\n", name_1, "\t\t", age_1, "\n", name_2, "\t\t", age_2, "\n", name_3, "\t\t", age_3, "\n", name_4, "\t\t", age_4, "\n", "Average Age:\t", (age_1+age_2+age_3+age_4)/4, sep="")
# number 4
character = input("Enter a character: ")
count = 1
for i in range(5):
    if i == 4:
        print(9*character)
    else:
        print(count*character + (2*(5-count)-1)*" " + count*character)
    count += 1
"""
layers = int(input("Enter number of layers: "))
character = input("Enter a character: ")
count = 1
for i in range(int(layers)):
    print(count*character + 2*(layers-count)*" " + count*character)
    count += 1
"""