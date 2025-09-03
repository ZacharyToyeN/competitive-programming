from math import dist, sqrt
from chess_pieces import *
from termcolor import cprint, colored


# Takes in a letter number combo (like 'e4'), and converts it into a number for it's square on the chessboard
def notation_conversion(notation):
    row = ord(notation[0]) - 97
    column = int(notation[1])-1
    square = column * 8 + int(row)
    return square

# Takes a number (0 - 63) and converts it to piece notation
def reverse_notation_conversion(number):
    letter = chr(number % 8 + 97)
    notation_number = number // 8 + 1
    return letter + str(notation_number)

# Checks if a pawn should be promoted, auto promos to a queen for the bot
def promotion_check(turn, board, bot = False):
    print("Checking for promotions")
    promo_pieces = {'k' : knight, 'b' : bishop, 'r' : rook, 'q' : queen}
    if turn == 'white':
        squares = list(x + 56 for x in range(8))
    else:
        squares = list(x for x in range(8))

    for square in squares:
        if isinstance(board[square],pawn) and board[square].colour == turn:
            if bot == False:
                piece_promotion = promo_pieces[input("Which piece would you like to promote your pawn to (letter)? ").lower()]
            else:
                piece_promotion = queen
            board[square], board[square].moved = piece_promotion(turn), True


# Check if 2 pieces have the same color or if they are different colors
def colour_check(piece1, piece2):
    #print("Colour check:", piece1, piece2, piece1.colour == piece2.colour)
    return piece1.colour == piece2.colour

# Prints the board with the format
def printBoard(board):
    output = '      8\t|'
    for row in range(7, -1, -1):
        for column in range(0, 8):
            output += ' ' + board[row * 8 + column].printer() + ' '
        output += f'\n      {row}\t|'
    output = output[:-3] + '\t------------------------\n\t  a  b  c  d  e  f  g  h'
    return output

# Simple function to change white to black and black to white
def flip_colour(turn):
    if turn == 'white':
        return 'black'
    else:
        return 'white'

# Takes in the current_square and future square of the knight and makes sure that they are sqrt(5) distance
def knight_move_check(current_square,next_square):
    current_cords = (current_square % 8,current_square // 8)
    next_cords = (next_square % 8, next_square // 8)
    distance = dist(current_cords,next_cords)
    if distance == sqrt(5):
        return True
    return False

# Checks if the king moved 2 square, used as part of len(5) chess moves
def did_king_castle_check(current_square,next_square):
    current_cords = (current_square % 8,current_square // 8)
    next_cords = (next_square % 8, next_square // 8)
    distance = dist(current_cords,next_cords)
    if distance == 2:
        return True
    return False
# Checks if enpassant should be true
def enpassant_pawn_check(current_square,next_square):
    current_cords = (current_square % 8,current_square // 8)
    next_cords = (next_square % 8, next_square // 8)
    distance = dist(current_cords,next_cords)
    if distance == sqrt(2):
        return True
    return False

# Checks if castling is a possible move
def castling_check(current_colour):
    avaliable_castles = []
    #print(f"Current Colour: {current_colour}")
    castling_failed = False
    king_pos, rook_pos, queen_side_rook = 4, 7, 0
    if current_colour == 'black':
        king_pos += 56
        rook_pos += 56
        queen_side_rook += 56

    if current_colour == 'white':
        flipped_colour = 'black'
    else:
        flipped_colour = 'white'

    # King side castling
    if str(chessBoard[king_pos]) == 'K' and str(chessBoard[rook_pos]) == 'R':
        if chessBoard[king_pos].moved == False and chessBoard[rook_pos].moved == False:
            if isinstance(chessBoard[king_pos + 1], empty) and isinstance(chessBoard[king_pos + 2], empty):

                # Finds if it's castling through check
                other_moves = check_legal_moves(flipped_colour, True)
                for move in other_moves:
                    if move[1] == chessBoard[king_pos + 1] or move[1] == chessBoard[king_pos + 2] or move[1] == chessBoard[king_pos]:
                        # Castling failed
                        castling_failed = True
                        break


                if castling_failed == False:
                    avaliable_castles.append((king_pos, king_pos + 2))


    if str(chessBoard[king_pos]) == 'K' and str(chessBoard[queen_side_rook]) == 'R':
        if chessBoard[king_pos].moved == False and chessBoard[queen_side_rook].moved == False:
            if isinstance(chessBoard[king_pos - 1], empty) and isinstance(chessBoard[king_pos - 2], empty) and isinstance(chessBoard[king_pos - 3], empty):
                # Finds if it's castling through check
                other_moves = check_legal_moves(flipped_colour, True)

                for move in other_moves:
                    if move[1] == chessBoard[king_pos - 1] or move[1] == chessBoard[king_pos - 2] or move[1] == chessBoard[king_pos - 3] or move[1] == chessBoard[king_pos]:
                        # Castling failed
                        castling_failed = True
                        break
                if castling_failed == False:
                    avaliable_castles.append((king_pos, king_pos - 2))

    return avaliable_castles



# Returns a list of all the legal moves
def check_legal_moves(colour, castle_done = False, board = chessBoard):
    # list of tuples of all legal moves (current, move to)
    legal_moves = []
    for square, thing in enumerate(board):
        if thing.colour == colour:
            piece = str(thing)
            if square > 64 or square < 0:
                print("Error: Position not on board")
                return "Error: Position not on board"

            if piece == 'P':
                target = board[square]
                # i is moves ahead, take1 is taking to the left, take2 is taking to the right
                i, take1, take2, = 8, 7, 9
                # Black pawns move the other way
                if colour == 'black':
                    i, take1, take2 = i * -1, take1 * -1, take2 * -1
                if square + i > 0 and square + i < 64:
                    if isinstance(board[square + i], empty):
                        legal_moves.append((square, square + i))

                # Double jump if not moved yet
                if board[square].moved == False:
                    i = i * 2
                    if square + i > 0 and square + i < 64:
                        if isinstance(board[square + i], empty) and isinstance(board[int(square+(i/2))],empty):
                            legal_moves.append((square, square + i))

                # Taking diagonally
                for i in [take1, take2]:
                    if 0 <= square+i and square+i < 64:
                        try:
                            if not isinstance(board[square + i],empty) and not colour_check(board[square+i], target):
                                legal_moves.append((square, square + i))

                            # En passant
                            if isinstance(board[square + i],empty) and thing.passant == True:
                                legal_moves.append((square,square + i))
                        except:
                            print("Index Error",square+i)

            # knight moves are -6, -10, -15, -17, 6, 10, 15, 17
            if piece == 'N':
                target = board[square]
                for i in [-6, -10, -15, -17, 6, 10, 15, 17]:
                    if 0 <= square+i and square+i <= 64:
                        if not colour_check(board[square + i], target) and knight_move_check(square,square+i):
                            legal_moves.append((square, square+i))

            # Rook new using rays, this has cause me way too much mental pain.
            if piece == 'R':
                target = board[square]
                # Varibles to be used to stop the checks for the ray if it hits a piece
                check1_stop,check2_stop,check3_stop,check4_stop = False,False,False,False

                for i in range(1, 8):
                    current_row = square // 8
                    # Left / right
                    check1 = square + i
                    check2 = square - i
                    # Up / Down
                    check3 = square + (i * 8)
                    check4 = square - (i * 8)

                    if current_row * 8 <= check1 and check1 < (current_row + 1) * 8 and check1_stop == False: # Could probably remove 1 of those and statements but too lazy to fix the like 20 bugs
                        if not colour_check(board[check1], target):
                            legal_moves.append((square, check1))

                        if str(board[check1]) != str(empty()):
                            check1_stop = True

                    if current_row * 8 <= check2 and check2 < (current_row + 1) * 8 and check2_stop == False: # Could probably remove 1 of those and statements but too lazy to fix the like 20 bugs
                        if not colour_check(board[check2], target):
                            legal_moves.append((square, check2))


                        if str(board[check2]) != str(empty()):
                            check2_stop = True

                    if 0 <= check3 and check3 < 64 and check3_stop == False: # Could probably remove 1 of those and statements but too lazy to fix the like 20 bugs
                        if not colour_check(board[check3], target):
                            legal_moves.append((square, check3))

                        if str(board[check3]) != str(empty()):
                            check3_stop = True

                    if 0 <= check4 and check4 <= 64 and check4_stop == False: # Could probably remove 1 of those and statements but too lazy to fix the like 20 bugs
                        if not colour_check(board[check4], target):
                            legal_moves.append((square, check4))

                        if str(board[check4]) != str(empty()):
                            check4_stop = True


            # King moves 1 square any direction
            if piece == 'K':
                target = board[square]
                for i in [-9, -8, -7, -1, 1, 7, 8, 9]:
                    if square + i >= 0 and square + i <= 64:
                        if colour_check(board[square+i], target) == False:
                            legal_moves.append((square, square + i))
                if not castle_done:
                    castle = False
                    castle = (castling_check(colour))
                    #print(castle, colour)
                    if castle:
                        legal_moves.extend(castle)

            # New bishop using rays
            if piece == 'B':
                current_row = square // 8
                target = board[square]
                # Varibles to be used to stop the checks for the ray if it hits a piece
                check1_stop,check2_stop,check3_stop,check4_stop = False,False,False,False
                # from 1 - 7 because thats the max move len in a 8 by 8 board
                for i in range(1,7):
                    # up left / down left
                    check1 = square + i * 7
                    check2 = square - i * 7
                    # up right / down right
                    check3 = square + i * 9
                    check4 = square - i * 9
                    # Current row checking for up and down
                    up_current_row, down_current_row = current_row + i, current_row - i
                    # DEBUG     print(f"Check 1: {check1} \tCheck 2: {check2} \tCheck 3: {check3} \tCheck 4: {check4} \tUp row: {up_current_row} \tdown row: {down_current_row}")
                    # DEBUG     print(up_current_row * 8, (up_current_row + 1) * 8, up_current_row * 8+1 < check1, check1 < (up_current_row + 1) * 8)
                    if up_current_row * 8 <= check1 and check1 < (up_current_row + 1) * 8 and check1_stop == False and 0 <= check1 and check1 < 64:

                        if not colour_check(board[check1], target):
                            legal_moves.append((square, check1))
                        if str(board[check1]) != str(empty()):
                            check1_stop = True

                    if down_current_row * 8 <= check2 and check2 < (down_current_row + 1) * 8 and check2_stop == False and 0 <= check2 and check2 < 64:
                        if not colour_check(board[check2], target):
                            legal_moves.append((square, check2))

                        if str(board[check2]) != str(empty()):
                            check2_stop = True

                    if up_current_row * 8 <= check3 and check3 < (up_current_row + 1) * 8 and check3_stop == False and 0 <= check3 and check3 < 64:
                        if not colour_check(board[check3], target):
                            legal_moves.append((square, check3))

                        if str(board[check3]) != str(empty()):
                            check3_stop = True

                    if down_current_row * 8 <= check4 and check4 < (down_current_row + 1) * 8 and check4_stop == False and 0 <= check4 and check4 < 64:
                        if not colour_check(board[check4], target):
                            legal_moves.append((square, check4))

                        if str(board[check4]) != str(empty()):
                            check4_stop = True


            if piece == 'Q':
                target = board[square]
                current_row = square // 8
                # Varibles to be used to stop the checks for the ray if it hits a piece
                check1_stop, check2_stop, check3_stop, check4_stop, check5_stop, check6_stop, check7_stop, check8_stop = False, False, False, False, False, False, False, False
                for i in range(1,8):
                    # Left / right
                    check1 = square + i
                    check2 = square - i
                    # Up / Down
                    check3 = square + (i * 8)
                    check4 = square - (i * 8)
                    # up left / down left
                    check5 = square + i * 7
                    check6 = square - i * 7
                    # up right / down right
                    check7 = square + i * 9
                    check8 = square - i * 9
                    # Variables to keep the bishop in the right row so its movement is only the diagonals
                    up_current_row, down_current_row = current_row + i, current_row - i

                    if current_row * 8 <= check1 and check1 < (current_row + 1) * 8 and check1_stop == False: # Could probably remove 1 of those and statements but too lazy to fix the like 20 bugs
                        if not colour_check(board[check1], target):
                            legal_moves.append((square, check1))

                        if str(board[check1]) != str(empty()):
                            check1_stop = True

                    if current_row * 8 <= check2 and check2 < (current_row + 1) * 8 and check2_stop == False: # Could probably remove 1 of those and statements but too lazy to fix the like 20 bugs
                        if not colour_check(board[check2], target):
                            legal_moves.append((square, check2))

                        if str(board[check2]) != str(empty()):
                            check2_stop = True

                    if 0 <= check3 and check3 < 64 and check3_stop == False: # Could probably remove 1 of those and statements but too lazy to fix the like 20 bugs
                        if not colour_check(board[check3], target):
                            legal_moves.append((square, check3))

                        if str(board[check3]) != str(empty()):
                            check3_stop = True

                    if 0 <= check4 and check4 <= 64 and check4_stop == False: # Could probably remove 1 of those and statements but too lazy to fix the like 20 bugs
                        if not colour_check(board[check4], target):
                            legal_moves.append((square, check4))

                        if str(board[check4]) != str(empty()):
                            check4_stop = True
                    # Bishop part
                    if up_current_row * 8 <= check5 and check5 < (up_current_row + 1) * 8 and check5_stop == False and 0 <= check5 and check5 < 64:
                        if not colour_check(board[check5], target):
                            legal_moves.append((square, check5))

                        if str(board[check5]) != str(empty()):
                            check5_stop = True

                    if down_current_row * 8 <= check6 and check6 < (down_current_row + 1) * 8 and check6_stop == False and 0 <= check6 and check6 < 64:
                        if not colour_check(board[check6], target):
                            legal_moves.append((square, check6))

                        if str(board[check6]) != str(empty()):
                            check6_stop = True

                    if up_current_row * 8 <= check7 and check7 < (up_current_row + 1) * 8 and check7_stop == False and 0 <= check7 and check7 < 64:
                        if not colour_check(board[check7], target):
                            legal_moves.append((square, check7))

                        if str(board[check7]) != str(empty()):
                            check7_stop = True

                    if down_current_row * 8 <= check8 and check8 < (down_current_row + 1) * 8 and check8_stop == False and 0 <= check8 and check8 < 64:
                        if not colour_check(board[check8], target):
                            legal_moves.append((square, check8))

                        if str(board[check8]) != str(empty()):
                            check8_stop = True



    return legal_moves

if __name__ == "__main__":
    print(check_legal_moves('white',False,[
                rook('white'),knight('white'),bishop('white'),queen('white'),king('white'),bishop('white'),knight('white'),rook('white'),
                pawn('white'),pawn('white'),pawn('white'),pawn('white'),pawn('white'),pawn('white'),pawn('white'),pawn('white'),
                empty(),empty(),empty(),empty(),empty(),empty(),empty(),empty(),
                empty(),empty(),empty(),empty(),empty(),empty(),empty(),empty(),
                empty(),empty(),empty(),empty(),empty(),empty(),empty(),empty(),
                empty(),empty(),empty(),empty(),empty(),empty(),empty(),empty(),
                pawn('black'),pawn('black'),pawn('black'),pawn('black'),pawn('black'),pawn('black'),pawn('black'),pawn('black'),
                rook('black'),knight('black'),bishop('black'),queen('black'),king('black'),bishop('black'),knight('black'),rook('black')
                ]))