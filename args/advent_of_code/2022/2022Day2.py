"""
from aocd import get_data
text = get_data(day=2, year=2022).split("\n")

points = 0
for round in text:
    outcome = 0
    # Rock gives 1 point, 2 for paper, and 3 for scissors
    shape = 1 if round[2] == 'X' else 2 if round[2] == 'Y' else 3
    if round[0] == 'A': # Rock
        if round[2] == 'X': # Rock
            outcome = 3
        elif round[2] == 'Y': # Paper
            outcome = 6
        # Else its a lose
    elif round[0] == 'B': # Paper
        if round[2] == 'Y': # Paper
            outcome = 3
        elif round[2] == 'Z': # Scissors
            outcome = 6
        # Else loss
    else: # == C # Scissors
        if round[2] == 'X': # Rock
            outcome = 6
        elif round[2] == 'Z': # scissors
            outcome = 3
        # Else loss
    points += shape + outcome
print(points)
"""
from aocd import get_data
text = get_data(day=2, year=2022).split("\n")

points = 0
for round in text:
    outcome = 0
    # X = lose   Y = draw   Z = win
    shape = 0
    if round[0] == 'A': # Rock
        if round[2] == 'X': # Lose
            outcome = 0
            shape = 3 # paper
        elif round[2] == 'Y': # Draw
            outcome = 3
            shape = 1
        else: # == z # You need to win
            outcome = 6
            shape = 2 # paper

    elif round[0] == 'B': # Paper
        if round[2] == 'X': # Lose
            outcome = 0
            shape = 1 # paper
        elif round[2] == 'Y': # Draw
            outcome = 3
            shape = 2
        else: # == z # You need to win
            outcome = 6
            shape = 3 # paper

    else: # == C # Scissors
        if round[2] == 'X': # Lose
            outcome = 0
            shape = 2 # paper
        elif round[2] == 'Y': # Draw
            outcome = 3
            shape = 3
        else: # == z # You need to win
            outcome = 6
            shape = 1 # paper

    points += shape + outcome
print(points)