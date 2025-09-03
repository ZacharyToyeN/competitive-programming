from chess_pieces import *
from chess_functions import *
from king_attack import king_attack_check

# Move is the move that you want to do, turn is who's turn it is ('white' or 'black'), board is which board to do the move on
# It's chess_moves.py BUT IT CAN USE king_attack.py so it makes you only make legal moves
def true_movement(move, turn, board):

    # Cleans up move

    # Removes x and +
    move.replace('x','')
    move.replace('+','')
    # If it's a 5 len move that is a pawn move, just pass it as a len 2 move
    if len(move) == 5 and move[0] == 'P':
        move = move[3:5]


    # Checks to see if you have moved yet
    moved = False
    # First number is the square the piece comes from
    available_moves = king_attack_check(check_legal_moves(turn),turn)

    # Prints other colour's moves because order of print statments
    #print(available_moves)

    # King Side Castling | BRUTE FORCE time
    if move.upper() == 'O-O':
        do_move = False
        if (4, 6) in available_moves:
                do_move = True
                king_pos = 4
        elif (60, 63) in available_moves:
                do_move = True
                king_pos = 60
        if do_move == True:
            board[king_pos + 1], board[king_pos + 1].moved = rook(board[king_pos + 3].colour), True
            board[king_pos + 2], board[king_pos + 2].moved = king(board[king_pos].colour), True
            board[king_pos], board[king_pos + 3] = empty(), empty()
            moved = True
    # Queen side castling
    elif move.upper() == 'O-O-O':
        do_move = False
        if (4, 2) in available_moves:
                do_move = True
                king_pos = 4
        elif (60, 58) in available_moves:
                do_move = True
                king_pos = 60
        if do_move == True:
            board[king_pos - 1], board[king_pos - 1].moved = rook(board[king_pos - 4].colour), True
            board[king_pos - 2], board[king_pos - 2].moved = king(board[king_pos].colour), True
            board[king_pos], board[king_pos - 4] = empty(), empty()
            moved = True

    # Notation of len 2 is always a pawn move
    elif len(move) == 2:
        square = notation_conversion(move)
        # Gets every tuple in the legal moves of the current turns colour
        for possible_move in available_moves:
            # DEBUG     print("poss",str(board[possible_move[0]]), possible_move[1] == square)
            # Checks if the square that the piece is coming from is a pawn and that it can move to the square.
            if str(board[possible_move[0]]) == 'P' and possible_move[1] == square:
                #print("1",isinstance(board[possible_move[1]], empty), enpassant_pawn_check(possible_move[0],possible_move[1]))
                if isinstance(board[possible_move[1]], empty) and enpassant_pawn_check(possible_move[0],possible_move[1]):
                    #print("2")
                    remove_piece = -8
                    if turn == 'black':
                        remove_piece += 16
                    #print(board[possible_move[1] + remove_piece])
                    board[possible_move[1] + remove_piece] = empty()
                # Then set the square that it's moving to as a pawn with the same colour and remove the old one
                # DEBUG     print(board[square], square, board[possible_move[0]], possible_move[0])
                board[square] = pawn(board[possible_move[0]].colour)
                board[square].moved = True
                board[possible_move[0]] = empty()
                moved = True

                # If double jumped set pawns on either side to passant = True letting them do Enpassant
                if abs(possible_move[0] - possible_move[1]) == 16:
                    # DEBUG print("\n\n\nFound EnPassant")
                    for i in [-1,1]:
                        if isinstance(board[square + i], pawn):
                            if board[square + i].colour != turn: # NEW LINE UNTESTED
                                print("passant == True")
                                board[square + i].passant = True
                                moved = True
                break




    elif len(move) == 3:
        # Get the piece and square
        piece = move[0]
        square = notation_conversion(move[1:3])
        # DEBUG     print(piece,square)

        for possible_move in available_moves:
            # DEBUG     print(str(board[possible_move[0]]), piece, possible_move[1] == square)
            # Checks if the square that the piece is coming from is the piece and that it can move to the square.
            if str(board[possible_move[0]]) == piece and possible_move[1] == square:
                # DEBUG     print("Check")
                # Then set the square that it's moving to as the moved piece with the same colour and remove the old one
                # DEBUG     print(board[square], square, board[possible_move[0]], possible_move[0])
                # I . . . didnt know that this would work but ok ig
                letter_to_piece = {'P': pawn, 'N': knight, 'B': bishop, 'R': rook, 'Q': queen, 'K': king}
                piece = letter_to_piece[piece]
                board[square] = piece(board[possible_move[0]].colour)
                board[square].moved = True
                board[possible_move[0]] = empty()
                moved = True
        pass

    # Going to try to account for ppl using x for takes in their input even though i don't want it
    elif len(move) == 4:

        lane = move[1]
        # Column
        if lane.isdigit():
            lane_list = list((int(lane) - 1) * 8 + x for x in range(8))
        else:
            lane_list = list((ord(lane) - 97) + x * 8 for x in range(8))


        # Get the piece and square
        piece = move[0]
        square = notation_conversion(move[2:4])
        # DEBUG     print(piece, square)

        for possible_move in available_moves:
            # DEBUG     print(possible_move, str(board[possible_move[0]]) == piece, possible_move[1] == square)
            # DEBUG     print(str(board[possible_move[0]]), piece, possible_move[1] == square)
            # Checks if the square that the piece is coming from is the piece and that it can move to the square.
            for i in lane_list:
                if possible_move[0] == i:
                    if str(board[possible_move[0]]) == piece and possible_move[1] == square:
                        # DEBUG     print("Working")
                        # DEBUG     print(i,possible_move[0])
                        # Then set the square that it's moving to as the moved piece with the same colour and remove the old one
                        # DEBUG     print(board[square], square, board[possible_move[0]], possible_move[0])
                        # I . . . didnt know that this would work but ok ig
                        letter_to_piece = {'P': pawn, 'N': knight, 'B': bishop, 'R': rook, 'Q': queen, 'K': king}
                        piece = letter_to_piece[piece]
                        board[square] = piece(board[possible_move[0]].colour)
                        board[square].moved = True
                        board[possible_move[0]] = empty()
                        moved = True
        pass


    # Piece, square it's on, square you want to move it to

    # Pawns
    # Needs functionality because the scripts only do len 5 moves (Piece, from square, to square)
    elif len(move) == 5:
        piece = move[0]
        from_square = notation_conversion(move[1:3])
        to_square = notation_conversion(move[3:5])
        for possible_move in available_moves:
            if str(board[possible_move[0]]) == piece and possible_move[1] == to_square and possible_move[0] == from_square:
                board[to_square] = board[from_square]
                board[to_square].moved = True
                board[from_square] = empty()
                moved = True
        if move in ['Ke1g1','Ke1c1','Ke8g8','Ke8c8']:
            if move == ['Ke1g1','Ke8g8']:
                do_move = False
                if (4, 6) in available_moves:
                        do_move = True
                        king_pos = 4
                elif (60, 63) in available_moves:
                        do_move = True
                        king_pos = 60
                if do_move == True:
                    board[king_pos + 1], board[king_pos + 1].moved = rook(board[king_pos + 3].colour), True
                    board[king_pos + 2], board[king_pos + 2].moved = king(board[king_pos].colour), True
                    board[king_pos], board[king_pos + 3] = empty(), empty()
                    moved = True
            # Queen side castling
            elif move == ['Ke1c1', 'Ke8c8']:
                do_move = False
                if (4, 2) in available_moves:
                        do_move = True
                        king_pos = 4
                elif (60, 58) in available_moves:
                        do_move = True
                        king_pos = 60
                if do_move == True:
                    board[king_pos - 1], board[king_pos - 1].moved = rook(board[king_pos - 4].colour), True
                    board[king_pos - 2], board[king_pos - 2].moved = king(board[king_pos].colour), True
                    board[king_pos], board[king_pos - 4] = empty(), empty()
                    moved = True

    # Ending code, if moved = False then you haven't moved yet so called the function again

    if moved == True:
        return True
    return False

