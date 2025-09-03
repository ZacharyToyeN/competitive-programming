"""
Questions and notes
- Next language after python? C++, Java, Carbon? Brainfuck
    - Java -> C++
- Difference between the Cs (C++ (speeeed), C# (obj, unity), C (Objective C - No classes, Seq))
- Binary Tree shenanigans unless way to complex <- When would I use a binary tree <-- (Binary Heap Search, Trie Search?)
- Why are there so many trees? Are all of them (advanced) data structures?

- Numpy Matrix arrays (uses of matrixs) + complex number arrays
    - fast
- Disjoint Set Data

- Speed of using count() vs for loops and a dict for word frequency.

"""

# Head empty when using == instead of =
# https://www.geeksforgeeks.org/advanced-data-structures/

from chess_pieces import *
from chess_functions import *
from chess_moves import *
from king_attack import *
from chess_moves2 import true_movement

import sys
sys.path.insert(1,'/workspaces/104638755/chess_bots')
from chess_random import *
from chess_algorithm import *
from chess_first_depth import *
from chess_one_point_five_depth import *
from chess_one_point_fast import *

current_turn = 'white'

if __name__ == '__main__':
    print("Welcome to Chess, it's 100% not scuffed and there are no bugs only features.")
    play_bot = input("Would you like to play a bot? ").lower()[0]
    bots = {
            '1':random_chess_move,
            '2':chess_first_depth,
            '3':chess_one_point_five_depth,
            '4':chess_one_point_fast,
            }
    if play_bot == 'y':
        bot_name = bots[input("Which bot would you like to play? \n1 - Random\n2 - First Steps\n3 - Slow as f***\n4 - Slow // 2\n")]
        bot_colour = input("Should the bot play black or white? ")
        while bot_colour != 'white' and bot_colour != 'black':
            print("ERROR: Enter white or black")
            bot_colour = input("Should the bot play black or white? ")


    while True:
        legal = king_attack_check(check_legal_moves(current_turn), current_turn)
        #legal = king_attack_check(legal, current_turn)


        # Lets you play a bot
        if play_bot == 'y':
            if current_turn == 'black':
                move = bot_name(chessBoard, current_turn)
                #print(move)
                #move = str(chessBoard[move[0]]) + reverse_notation_conversion(move[0]) + reverse_notation_conversion(move[1])
                print(move)
                true_movement(move, current_turn, chessBoard)
                #print(printBoard(chessBoard))

                # IDK why I need this here. . .
                if current_turn == 'white':
                    current_turn = 'black'
                    for i in chessBoard:
                        if isinstance(i, pawn):
                            i.passant = False
                else:
                    current_turn = 'white'
                #move = input("Enter your move: ")
                #continue

        # Prints the legal moves, board and all that good stuff
        #print(f"{current_turn}'s possible moves are {legal}")
        #print(f"({current_turn}'s moves after king attack {king_attack_check(legal,current_turn)}")
        print(f"It's {current_turn}'s move")
        print(f"Current Evaluation {evaluation(chessBoard)}")
        print(printBoard(chessBoard))

        # Makes sure that the play has moved
        moved = False
        move = input("Enter your move: ")
        moved = true_movement(move, current_turn, chessBoard)
        while not moved:
            print("Move Invaild, Enter a valid move!")
            move = input("Enter your move: ")
            moved = true_movement(move, current_turn, chessBoard)

        # Checks if there should be a pawn promotion
        if current_turn == 'black' and play_bot == 'y':
            promotion_bot = True
        else:
            promotion_bot = False
        promotion_check(current_turn, chessBoard, promotion_bot)

        # Switchs the turn
        if current_turn == 'white':
            current_turn = 'black'
            for i in chessBoard:
                if isinstance(i, pawn):
                    i.passant = False
        else:
            current_turn = 'white'


