import sys
sys.path.insert(1,'/workspaces/104638755/chess')
from chess_functions import *
from chess_moves import *
from chess_pieces import *
from chess_algorithm import *
from chess_moves2 import *
import copy

class decisionNode:
    def __init__ (self, move, board, turn, parent = None, childern = [], depth=0):
        self.maxDepth = 1
        self.board = board
        self.current_evaluation = evaluation(board)
        self.turn = turn
        self.eval_gain = None
        self.childern = childern
        self.move = move


class chessDecisionTree:
    def __init__ (self, root_board, root_turn, childern = [], depth=0, move=None):
        self.maxDepth = 4
        self.root_board = root_board
        self.current_evaluation = evaluation(root_board)
        self.root_turn = root_turn
        self.childern = childern
        self.depth = depth
        self.move = move

        #self.oppenent_legal_moves = None
    # Creates the tree, object is the object/ node it's looking at. turn is what color's turn it is. board is the board it's looking at
    def createTree(self, object_, turn, board):
        print("Current Depth",self.depth)
        if self.depth < self.maxDepth:
            # Base case
            if self.depth == 0:
                # For every move that is possible create a child node
                print(check_legal_moves(turn, False, board))
                for move in check_legal_moves(turn, False, board):
                    tempBoard = copy.deepcopy(board)
                    tempMove = str(board[move[0]]) + reverse_notation_conversion(move[0]) + reverse_notation_conversion(move[1])
                    print(move, tempMove)
                    movement(tempMove, self.root_turn, tempBoard)
                    self.childern.append(decisionNode(tempMove, tempBoard,flip_colour(turn), chessDecisionTree))
                    # Increase depth so no infinte recursion

            else:
                print(check_legal_moves(turn, False, board))
                for move in check_legal_moves(turn, False, board):
                    tempBoard = copy.deepcopy(board)
                    tempMove = str(board[move[0]]) + reverse_notation_conversion(move[0]) + reverse_notation_conversion(move[1])
                    movement(tempMove, turn, tempBoard)
                    print(move, tempMove)
                    object_.childern.append(decisionNode(tempMove, tempBoard,flip_colour(turn), chessDecisionTree))

            self.depth += 1
            for child in object_.childern:
                print(object_.move)

            for child in object_.childern:
                print("Recurse")
                return self.createTree(child,flip_colour(turn), child.board)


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

chessBot = chessDecisionTree(testBoard,'white')
chessBot.createTree(chessBot,'white',testBoard)

x = list(child.current_evaluation for child in chessBot.childern)
print(x)
# print(printBoard(chessBot.childern[6].childern[7].childern[2].board))
# print(printBoard(chessBot.childern[6].childern[7].childern[49].board))
print(printBoard(chessBot.childern[4].childern[0].board))
print(printBoard(chessBot.childern[4].board))


"""
print(childe.current_evaluation for childe in list(child for child in list(child for child in list(child.childern for child in list(child for child in chessBot.childern)))))
for i in list(child for child in list(child for child in list(child.childern for child in list(child for child in chessBot.childern)))):
    for j in i:
        print(j.current_evaluation, end=" ")
"""

"""

# other
        if depth < self.maxDepth:
            if depth == 0:
                for move in check_legal_moves(root_turn):
                    tempBoard = copy.deepcopy(root_board)
                    tempMove = str(root_board[move[0]]) + reverse_notation_conversion(move[0]) + reverse_notation_conversion(move[1])
                    movement(tempMove, self.root_turn, tempBoard)
                    self.childern.append(decisionNode(tempBoard,flip_colour(root_turn), chessDecisionTree))
# other

class ChessMoveTree:

    def __init__(self, board, turn, depth=0):
        self.maxDepth = 1
        self.board = board
        self.current_evaluation = evaluation(board)
        self.turn = turn
        self.legal_moves = []

        #self.oppenent_legal_moves = None
        if depth < self.maxDepth:

            for move in check_legal_moves(turn):
                tempBoard = copy.deepcopy(board)
                tempMove = str(board[move]) + reverse_notation_conversion(move[0]) + reverse_notation_conversion(move[1])
                movement(tempMove, self.turn, tempBoard)

                self.legal_moves.append(ChessBot(tempBoard,flip_colour(turn)))


    def __int__(self):
        return int(self.current_evaluation)

    def __str__(self):
        return printBoard(self.board)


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

x = ChessBot(testBoard,'black')
print(str(x))
print(int(x))
print(x.legal_moves,"\n")
"""