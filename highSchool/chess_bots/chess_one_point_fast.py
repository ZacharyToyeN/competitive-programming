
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
    def __init__ (self, point_advantage, depth, move, childern = [], parent = None,):
        self.point_advantage = point_advantage
        self.depth = depth # we can use depth to calculate colour because every other move is the ai's turn Let's say even turns
        self.move = move
        self.childern = childern
        self.parent = parent



# Takes in the board and colour
def chess_one_point_fast (board, colour):
    moveTree = []
    # colour_multiplier is because it was the evaulation to be negative if its playing black
    if colour == 'white':
        colour_multiplier = 1
    else:
        colour_multiplier = -1
    flipped_colour = flip_colour(colour)
    legal_moves = king_attack_check(check_legal_moves(colour), colour) # All of the computer's legal moves

    if not legal_moves:
        print("Activating summoning circle!")
        return "Summon All Queen"
    # My recusion is breaking so shhhh I know this is bad code so I'll fix it later
    for move in legal_moves:
        tempBoard = copy.deepcopy(board) # A temp board to test moves
        tempMove = str(board[move[0]]) + reverse_notation_conversion(move[0]) + reverse_notation_conversion(move[1]) # Creates move notation
        true_movement(tempMove, colour, tempBoard) # makes the move
        cur_evaulation = evaluation(tempBoard) # Current evaulation of tempBoard

        moveTree.append(DecisionNode(cur_evaulation, 0, tempMove, [], moveTree))
        # Creates a node with a list of childern, each with the move made

        opp_legal_moves = king_attack_check(check_legal_moves(flipped_colour), flipped_colour)
        # All oppentents moves at added 1 level lower
        for opp_move in opp_legal_moves:
            colour_multiplier = colour_multiplier * -1
            o_tempBoard = copy.deepcopy(board) # A temp board to test moves
            o_tempMove = str(board[move[0]]) + reverse_notation_conversion(move[0]) + reverse_notation_conversion(move[1]) # Creates move notation
            true_movement(tempMove, colour, tempBoard) # makes the move
            # Current evaulation of tempBoard
            o_cur_evaulation = evaluation(tempBoard)
            # Def should have used recusion
            if o_cur_evaulation * colour_multiplier >= moveTree[-1].point_advantage: # Adding on the oppents best move to each of the scripts moves.
                if o_cur_evaulation * colour_multiplier != moveTree[-1].point_advantage:
                    moveTree[-1].childern = []
                moveTree[-1].childern.append(DecisionNode(o_cur_evaulation * colour_multiplier, 0, o_tempMove, [], moveTree[-1]))


    # Decision part
    best_moves = []
    best_eval = float('inf') * colour_multiplier
    for move_object in moveTree:
        for move in move_object.childern:
            if move.point_advantage * colour_multiplier >= best_eval:
                if move.point_advantage * colour_multiplier != best_eval:
                    best_moves = []
                best_moves.append(move_object.move)
                best_eval = move.point_advantage * colour_multiplier




    # Does a random move so it won't draw that easily
    chosen_move = random.choice(best_moves)
    return chosen_move