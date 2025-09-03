import random
options = ['rock', 'paper', 'scissors']
playerChoice = ''
while playerChoice not in options:
    playerChoice = input('Enter rock, paper, or scissors: ')
computerChoice = options[random.randint(0,2)]
if computerChoice == 'rock' and playerChoice == 'paper' or computerChoice == 'paper' and playerChoice == 'scissors' or computerChoice == 'scissors' and playerChoice == 'rock':
    print(f"You won, you played {playerChoice} and the computer choose {computerChoice}")
elif computerChoice == 'rock' and playerChoice == 'rock' or computerChoice == 'paper' and playerChoice == 'paper' or computerChoice == 'scissors' and playerChoice == 'scissors':
    print(f"You tied, you played {playerChoice} and the computer choose {computerChoice}")
else:
    print(f"Failure! You lost, you played {playerChoice} and the computer choose {computerChoice}")


