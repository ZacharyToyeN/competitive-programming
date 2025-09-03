# 1
num = int(input("Enter a number "))
if num == 0:
    print("Zero")
elif num  > 0:
    print("Above Zero")
else:
    print("Below Zero")

# 2
secondNum = int(input("Enter a number between 0 and 999 "))
if secondNum == 0:
    print("Zero")
elif secondNum % 2 == 0:
    print("Even")
else:
    print("Odd")

# 3
thirdNum = input("Enter a number ")
operator = input("Enter a operator ")
fourthNum = input("Enter a number ")


if operator == '/' or operator == 'divide' and fourthNum == '0':
    print("ERROR: Can't divide by 0")
elif  operator != "-" or operator != "subtract" or operator != "+" or operator != "add" or operator != "plus" or operator != "*" or operator != "multply" or operator != "/" or operator != "divide" :
    print("ERROR:", operator,"Incorrect operator")
elif operator == '+' or operator == 'add':
    print(int(thirdNum) + int(fourthNum))
elif operator == '-' or operator == 'subtract':
    print(int(thirdNum) - int(fourthNum))
elif operator == '/' or operator == 'divide':
    print(int(thirdNum) / int(fourthNum))
elif operator == '*' or operator == 'multiply':
    print(int(thirdNum) * int(fourthNum))