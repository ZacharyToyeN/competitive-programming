"""
Todo
---------
1. Create a decision tree
2. Point value for each piece | DONE
3. Heatmap for pieces (it wants it's pieces to be on better square and it's opponents pieces to be on worse squares) | DONE
4. Use Minimax
5. Basic "Alpha-Beta pruning" by only looking at the opponents best move.
"""
import sys
sys.path.insert(1,'/workspaces/104638755/chess')
from chess_pieces import *
# Everything thing is 10x points

piece_values = {
    'P': 10.0,
    'N': 30.0,
    # Bishop may be slightly higher when in pairs
    'B': 30.0,
    'R': 50.0,
    'Q': 90.0,
    'K': 200000.0,
}

# HeatMaps
white_pawn =   [0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
                5.0, 5.0, 5.0, 5.0, 5.0, 5.0, 5.0, 5.0,
                1.0, 1.0, 2.0, 3.0, 3.0, 2.0, 1.0, 1.0,
                0.5, 0.5, 1.0, 2.5, 2.5, 1.0, 0.5, 0.5,
                0.0, 0.0, 0.0, 2.0, 2.0, 0.0, 0.0, 0.0,
                0.5,-0.5,-1.0, 0.0, 0.0,-1.0,-0.5, 0.5,
                0.5, 1.0, 1.0,-2.0,-2.0, 1.0, 1.0, 0.5,
                0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0]
black_pawn = white_pawn[::-1]


white_knight = [-5.0,-4.0,-3.0,-3.0,-3.0,-3.0,-4.0,-5.0,
                -4.0,-2.0, 0.0, 0.0, 0.0, 0.0,-2.0,-4.0,
                -3.0, 0.0, 1.0, 1.5, 1.5, 1.0, 0.0,-3.0,
                -3.0, 0.5, 1.5, 2.0, 2.0, 1.5, 0.5,-3.0,
                -3.0, 0.0, 1.5, 2.0, 2.0, 1.5, 0.0,-3.0,
                -3.0, 0.5, 1.0, 1.5, 1.5, 1.0, 0.5,-3.0,
                -4.0,-2.0, 0.0, 0.5, 0.5, 0.0,-2.0,-4.0,
                -5.0,-4.0,-3.0,-3.0,-3.0,-3.0,-4.0,-5.0]
black_knight = white_knight[::-1]


white_bishop = [-2.0,-1.0,-1.0,-1.0,-1.0,-1.0,-1.0,-2.0,
                -1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,-1.0,
                -1.0, 0.0, 0.5, 1.0, 1.0, 0.5, 0.0,-1.0,
                -1.0, 0.5, 0.5, 1.0, 1.0, 0.5, 0.5,-1.0,
                -1.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0,-1.0,
                -1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0,-1.0,
                -1.0, 0.5, 0.0, 0.0, 0.0, 0.0, 0.5,-1.0,
                -2.0,-1.0,-1.0,-1.0,-1.0,-1.0,-1.0,-2.0]

black_bishop = white_bishop[::-1]


white_rook =    [0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
                0.5, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 0.5,
                -0.5, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,-0.5,
                -0.5, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,-0.5,
                -0.5, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,-0.5,
                -0.5, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,-0.5,
                -0.5, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,-0.5,
                0.0, 0.0, 0.0, 5.0, 5.0, 0.0, 0.0, 0.0]
black_rook = white_rook[::-1]


white_queen =   [-2.0,-1.0,-1.0,-0.5,-0.5,-1.0,-1.0,-2.0,
                -1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,-1.0,
                -1.0, 0.0, 0.5, 0.5, 0.5, 0.5, 0.0,-10,
                -0.5, 0.0, 0.5, 0.5, 0.5, 0.5, 0.0,-0.5,
                0.0, 0.0, 0.5, 0.5, 0.5, 0.5, 0.0,-0.5,
                -1.0, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5,-1.0,
                -1.0, 0.0, 0.5, 0.0, 0.0, 0.0, 0.0,-1.0,
                -2.0,-1.0,-1.0,-0.5,-0.5,-1.0,-1.0,-2.0]
black_queen = white_queen[::-1]


# md stands for mid game and ed stands for end game
# Algorithm show swap king heat map to end game when
#   a) Both sides have no queens, total material value of both sides is less than a certain amount (idk yet)
#   b) If a side has a queen then it also must have no more than 1 minor piece (bishop, knight)

white_king_md = [-3.0,-4.0,-4.0,-5.0,-5.0,-4.0,-4.0,-3.0,
                -3.0,-4.0,-4.0,-5.0,-5.0,-4.0,-4.0,-3.0,
                -3.0,-4.0,-4.0,-5.0,-5.0,-4.0,-4.0,-3.0,
                -3.0,-4.0,-4.0,-5.0,-5.0,-4.0,-4.0,-3.0,
                -2.0,-3.0,-3.0,-4.0,-4.0,-3.0,-3.0,-2.0,
                -1.0,-2.0,-2.0,-2.0,-2.0,-2.0,-2.0,-1.0,
                2.0, 2.0, 0.0, 0.0, 0.0, 0.0, 2.0, 2.0,
                2.0, 3.0, 1.0, 0.0, 0.0, 1.0, 3.0, 2.0]
black_king_md = white_king_md[::-1]


white_king_ed = [
    -5.0,-4.0,-3.0,-2.0,-2.0,-3.0,-4.0,-5.0,
    -3.0,-2.0,-1.0, 0.0, 0.0,-1.0,-2.0,-3.0,
    -3.0,-1.0, 2.0, 3.0, 3.0, 2.0,-1.0,-3.0,
    -3.0,-1.0, 3.0, 4.0, 4.0, 3.0,-1.0,-3.0,
    -3.0,-1.0, 3.0, 4.0, 4.0, 3.0,-1.0,-3.0,
    -3.0,-1.0, 2.0, 3.0, 3.0, 2.0,-1.0,-3.0,
    -3.0,-3.0, 0.0, 0.0, 0.0, 0.0,-3.0,-3.0,
    -5.0,-3.0,-3.0,-3.0,-3.0,-3.0,-3.0,-5.0
]

black_king_ed = white_king_ed[::-1]

# Flipping black and white because wacky printing stuff
def evaluation(board):
    white_pieces = {'P': white_pawn, 'N': white_knight, 'B': white_bishop, 'R': white_rook, 'Q': white_queen, 'K': white_king_md}
    black_pieces = {'P': black_pawn, 'N': black_knight, 'B': black_bishop, 'R': black_rook, 'Q': black_queen, 'K': black_king_md}
    white_value, black_value = 0.0, 0.0
    white_material, black_material = 0.0, 0.0
    for square, piece in enumerate(board):
        if not isinstance(piece, empty):
            # Flip white / black
            if piece.colour == 'white':
                black_value += black_pieces[str(piece)][square]
                black_material += piece_values[str(piece)]
            # Flip black / white
            elif piece.colour == 'black':
                white_value += white_pieces[str(piece)][square]
                white_material += piece_values[str(piece)]

    # -200000 for king
    white_total = (black_value + black_material - 200000)
    black_total = (white_value + white_material - 200000) * -1
    total_evaluation = round((white_total + black_total) / 10, 2)

    return total_evaluation
    #return white_material - black_material
    #return f"White: {white_total/10}\tBlack: {black_total/10}\tTotal: {total_evaluation}\tWhite mat: {black_material-200000}\twhite_value: {black_value}"



# print(evaluation([
# rook('white'),knight('white'),bishop('white'),queen('white'),king('white'),bishop('white'),knight('white'),rook('white'),
# pawn('white'),pawn('white'),pawn('white'),pawn('white'),pawn('white'),pawn('white'),pawn('white'),pawn('white'),
# empty(),empty(),empty(),empty(),empty(),empty(),empty(),empty(),
# empty(),empty(),empty(),empty(),empty(),empty(),empty(),empty(),
# empty(),empty(),empty(),empty(),empty(),empty(),empty(),empty(),
# empty(),empty(),empty(),empty(),empty(),empty(),empty(),empty(),
# pawn('black'),pawn('black'),pawn('black'),pawn('black'),pawn('black'),pawn('black'),pawn('black'),pawn('black'),
# rook('black'),knight('black'),bishop('black'),queen('black'),king('black'),bishop('black'),knight('black'),rook('black')
# ]))