"""
Can't get chess_algorithm to work cause I have a skill issue so
this is my attempt to just look at the best move it can make in the current
moment and not looking into the future
This is 100% Not optimal


Post code writing:
Well it works. . . ig def not buggy Trust me :) (Dont trust yourself you are a liar FIX IT LATER or call it a feature)
"""

# Blah blah blah importing everything (def bad practice)
import random
import copy
import sys
sys.path.insert(1,'/workspaces/104638755/chess')
from chess_functions import *
from chess_moves import *
from chess_pieces import *
from chess_algorithm import *
from chess_moves2 import *

# Takes in the board and colour
def chess_first_depth (board, colour):
    # colour_multiplier is because it was the evaulation to be negative if its playing black
    if colour == 'white':
        colour_multiplier = 1
    else:
        colour_multiplier = -1

    legal_moves = check_legal_moves(colour) # All of the computer's legal moves
    # Maybe make line 31 = king_attack_check(check_legal_moves(colour), colour) to not check redundant things
    best_moves = []
    best_move_value = float('-inf') * colour_multiplier
    #  print(best_move_value, 'best_move_value')
    for move in legal_moves:
        tempBoard = copy.deepcopy(board) # A temp board to test moves
        tempMove = str(board[move[0]]) + reverse_notation_conversion(move[0]) + reverse_notation_conversion(move[1]) # Creates move notation
        true_movement(tempMove, colour, tempBoard)
        #  print(printBoard(tempBoard))
        cur_evaulation = evaluation(tempBoard) # Current evaulation of tempBoard
        #  print(evaluation(tempBoard) )
        if colour == 'white':
            if cur_evaulation >= best_move_value: # if the eval of the new board is equal to the current best move add it to a list of best moves
                if cur_evaulation != best_move_value: # if its more than the current best move value than clear the list
                    best_moves = []
                best_moves.append([tempMove, evaluation])
                best_move_value = cur_evaulation
        elif colour == 'black':
            #  print (cur_evaulation <= best_move_value, cur_evaulation, best_move_value)
            if cur_evaulation <= best_move_value: # if the eval of the new board is equal to the current best move add it to a list of best moves
                if cur_evaulation != best_move_value: # if its more than the current best move value than clear the list
                    best_moves = []
                best_moves.append([tempMove, evaluation])
                best_move_value = cur_evaulation

    # Does a random move so it won't draw that easily
    chosen_move = random.choice(best_moves)
    chosen_move = chosen_move[0] # Random.choice makes (choice, gen object) so yea idk why
    return chosen_move

# Testing, doesn't do anything
if __name__ == "__main__":
    testBoard = [
                    rook('white'),knight('white'),bishop('white'),queen('white'),king('white'),bishop('white'),knight('white'),rook('white'),
                    pawn('white'),pawn('white'),pawn('white'),pawn('white'),pawn('white'),pawn('white'),pawn('white'),pawn('white'),
                    empty(),empty(),empty(),empty(),empty(),empty(),empty(),empty(),
                    empty(),empty(),empty(),empty(),empty(),empty(),empty(),empty(),
                    empty(),empty(),empty(),empty(),empty(),empty(),empty(),empty(),
                    empty(),empty(),empty(),empty(),empty(),empty(),empty(),empty(),
                    pawn('black'),pawn('black'),pawn('black'),pawn('black'),pawn('black'),pawn('black'),pawn('black'),pawn('black'),
                    rook('black'),knight('black'),bishop('black'),queen('black'),king('black'),bishop('black'),knight('black'),rook('black')
                    ]
    #  print(chess_first_depth(testBoard, 'black'))