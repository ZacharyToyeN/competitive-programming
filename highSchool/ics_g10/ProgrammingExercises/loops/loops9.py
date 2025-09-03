import random
answer = random.randint(1,1000)
guessAmount = 1
guess = int(input("Enter your guess "))
while True:
    if guess == answer:
        print("You guess the number in {} tries".format(guessAmount))
        break
    if guess > answer:
        guess = int(input("Try a smaller number "))
        guessAmount += 1
    elif guess < answer:
        guess = int(input("Try a larger number "))
        guessAmount += 1