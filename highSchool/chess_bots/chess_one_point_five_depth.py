"""
ITS SO SLOW WTF, i mean i kinda expected this
"""
import random
import copy
import sys
sys.path.insert(1,'/workspaces/104638755/chess')
from chess_functions import *
from chess_moves import *
from chess_pieces import *
from chess_algorithm import *
from chess_moves2 import *

class DecisionNode:
    def __init__ (self, board, colour, move = None, childern = [], parent = None):
        self.board = board
        self.colour = colour
        self.move = move
        self.childern = childern
        self.parent = parent



# Takes in the board and colour
def chess_one_point_five_depth (board, colour):
    rootNode = DecisionNode(board, colour, None, [], None)
    # colour_multiplier is because it was the evaulation to be negative if its playing black
    if colour == 'white':
        colour_multiplier = 1
    else:
        colour_multiplier = -1

    legal_moves = king_attack_check(check_legal_moves(colour), colour) # All of the computer's legal moves
    best_moves = []
    # My recusion is breaking so shhhh I know this is bad code so I'll fix it later
    for move in legal_moves:
        tempBoard = copy.deepcopy(board) # A temp board to test moves
        tempMove = str(board[move[0]]) + reverse_notation_conversion(move[0]) + reverse_notation_conversion(move[1]) # Creates move notation
        true_movement(tempMove, colour, tempBoard) # makes the move
        cur_evaulation = evaluation(tempBoard) # Current evaulation of tempBoard

        rootNode.childern.append(DecisionNode(tempBoard, colour, tempMove, [], rootNode))
        # Creates a node with a list of childern, each with the move made

    # For later
    # The goal to minmize the computations, I'll only look at the oppentent "best" move on the board
    # (IMPORTANT NOTE: "best" move as in they can't see the future)

    opp_best_move = float('-inf')
    best_considering_opp, move_set = 0, [] #best_considering_opp: The best move (based on evaulation in depth 1.5)
    # All oppentents moves at added 1 level lower
    for node_board in rootNode.childern:
        flipped_colour = flip_colour(colour)
        opp_legal_moves = king_attack_check(check_legal_moves(flipped_colour), flipped_colour)
        for move in opp_legal_moves:
            tempBoard = copy.deepcopy(board) # A temp board to test moves
            tempMove = str(board[move[0]]) + reverse_notation_conversion(move[0]) + reverse_notation_conversion(move[1]) # Creates move notation
            true_movement(tempMove, colour, tempBoard) # makes the move
             # Current evaulation of tempBoard
            node_board.childern.append(DecisionNode(tempBoard, colour, tempMove, [], node_board))

        # Decision part
        cur_evaulation = evaluation(tempBoard)
        if cur_evaulation * colour_multiplier >= opp_best_move:
            if cur_evaulation * colour_multiplier != best_considering_opp:
                move_set = []
            move_set.append(node_board.move)
            best_considering_opp = cur_evaulation * colour_multiplier




    # Does a random move so it won't draw that easily
    chosen_move = random.choice(move_set)
    return chosen_move