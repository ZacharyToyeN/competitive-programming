import random
import sys
sys.path.insert(1,'/workspaces/104638755/chess')
from chess_functions import *
# Make a random chess move 
def random_chess_move(board, colour):
    move = random.choice(check_legal_moves(colour, False, board))
    chosen_move = str(board[move[0]]) + reverse_notation_conversion(move[0]) + reverse_notation_conversion(move[1])
    return chosen_move

