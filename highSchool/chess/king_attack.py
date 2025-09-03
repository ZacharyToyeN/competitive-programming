from chess_pieces import *
from chess_functions import reverse_notation_conversion, check_legal_moves, printBoard
from chess_moves import movement
import copy





# Finds the king's square in 1d plane
def find_king(colour, board):
    for square, place in enumerate(board):
        if isinstance(place, king) and place.colour == colour:
            return square


"""
Use sets and .difference
for loops through a list + removing | doesn't work
"""
# Both checks and pins in the same function
# Legal_moves is a list of tuples of all the legal moves of the variable turn
def king_attack_check(legal_moves, turn):

    # Global let's me use other vars in a function and change them
    global chessBoard
    current_legal_moves = set(legal_moves)
    banned_legal_moves = set()
    # DEGBUG    print("The len of current_legal_moves is",len(current_legal_moves))
    testBoard = copy.deepcopy(chessBoard)
    if turn == 'white':
        flipped_colour = 'black'
    else:
        flipped_colour = 'white'
    # Finds the king's position | Not needed here
    # king_pos = find_king(turn, testBoard)
    for count, move in enumerate(current_legal_moves):
        # DEGBUG    print(count)
        # DEGBUG    print("The NEW len of current_legal_moves is",len(current_legal_moves))
        # Creates a test board
        testBoard = copy.deepcopy(chessBoard)
        move_notation = str(testBoard[move[0]]) + reverse_notation_conversion(move[0]) + reverse_notation_conversion(move[1])
        movement(move_notation, turn, testBoard)
        king_pos = find_king(turn, testBoard)

        # Only goes through ever other move
        # DEGBUG    print(move)
        for other_colour_move in check_legal_moves(flipped_colour, False, testBoard):
            if other_colour_move[1] == king_pos:
                #print(f" Attacking piece: {str(chessBoard[other_colour_move[0]]), other_colour_move[0], other_colour_move[1]}  King Pos {king_pos} Invaild Move: {str(chessBoard[move[0]]),move}")
                #print("\n\n\nITS WORKING!!!!\n\n\n")
                banned_legal_moves.add(move)
                break
            #else:
            #    print(f"Vaild Move: {str(chessBoard[move[0]]),move,king_pos,other_colour_move[1]}")
            # Resets chessBoard
    #print(banned_legal_moves)
    current_legal_moves = current_legal_moves.difference(banned_legal_moves)

    if len(current_legal_moves) == 0:
        print("CHECK MATE!!!")

    return list(current_legal_moves)
