import random
while True:
    userInput = input("\nYou\n")
    print("\nddb\n" + "quack "*random.randint(1,3))
    if userInput  == "exit":
        exit("Exiting. . .")