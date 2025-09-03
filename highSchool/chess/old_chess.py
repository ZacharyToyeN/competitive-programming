### From chess.py

#chessBoard = []
"""
chessBoard = [
    ["R","H","B","Q","K","B","H","R"],
    ["P","P","P","P","P","P","P","P"],
    [" "," "," "," "," "," "," "," "],
    [" "," "," "," "," "," "," "," "],
    [" "," "," "," "," "," "," "," "],
    [" "," "," "," "," "," "," "," "],
    ["p","p","p","p","p","p","p","p"],
    ["r","h","b","k","q","b","h","r"],
]

def printBoard():
    output = ''
    count = 1
    for piece in chessBoard:
        output = output + ' ' + str(piece) + ' '
        if count == 8:
            count = 0
            output += '\n'
        count += 1
    return output
"""
# Prints the board BUT flips it vertically so that stuff works.


# Chess notation
# Upper case, for a piece
# x for takes
# lower case letter + number for square moved to
# + for check

# Difference for white and black pieces? Make diff classes maybe
"""
def check_move(move):

    pieces_list = ['P', 'N', 'B', 'R', 'Q', 'K']


    if len(move) == 5:
        from_square = notation_conversion(move[1:3])
        to_square = notation_conversion(move[3:5])
        piece = move[0]
        if str(chessBoard[from_square]) == piece:
            chessBoard[to_square] = chessBoard[from_square]
            chessBoard[from_square] = empty()


    if len(move) == 2:
        square = notation_conversion(move)
        #row = ord(move[0]) - 97
        #column = int(move[1])-1
        #square = column * 8 + int(row)

        if square > 64 or square < 0:
            print("Error: Position not on board")
            return "Error: Position not on board"

        #print("Row", row, "\tColumn", column, "\tSquare", square, "\tPiece", str(chessBoard[square]))
        #print("Row", row, "\tColumn", column-1, "\tSquare", square-8, "\tPiece", str(chessBoard[square-8]),str(chessBoard[square-8])=='P')

        if str(chessBoard[square - 8]) == 'P':
            chessBoard[square] = pawn(chessBoard[square - 8].colour)
            chessBoard[square].moved = True
            chessBoard[square - 8] = empty()
            print(printBoard())

        elif str(chessBoard[square + 8]) == 'P':
            chessBoard[square] = pawn(chessBoard[square + 8].colour)
            chessBoard[square].moved = True
            chessBoard[square + 8] = empty()

        target = chessBoard[square]

        i = 8
        #if chessBoard[square].colour == 'black':
        #    i = i * -1
        if square + i > 0 and square + i < 64:
            if colour_check(chessBoard[square+i], target) == False:
                chessBoard[square] = pawn(chessBoard[square + i].colour)
                chessBoard[square].moved = True
                chessBoard[square + i] = empty()

    elif len(move) == 3:

        row = ord(move[1]) - 97
        column = int(move[2]) - 1
        square = column * 8 + row

        if square > 64 or square < 0:
            print("Error: Position not on board")
            return "Error: Position not on board"



        print("Row", row, "\tColumn", column, "\tSquare", square, "\tPiece", str(chessBoard[square]),str(chessBoard[square - 17]),str(chessBoard[square - 17])=='N') # Debug for Nc3
        if move[0] in pieces_list:
            # knight moves are -6, -10, -15, -17, 6, 10, 15, 17
            if move[0] == 'N':
                target = chessBoard[square]
                for i in [-6, -10, -15, -17, 6, 10, 15, 17]:
                    if 0 <= square+i and square+i <= 64:
                        if not colour_check(chessBoard[square+i], target) and str(chessBoard[square+i]) == 'N' and knight_move_check(square,square+i):
                            chessBoard[square] = knight(chessBoard[square+i].colour)
                            chessBoard[square+i] = empty()
                            # Break so for now if there are 2 knights going to the same square it removes only 1
                            break
            # Old
            # Rook moves are always square*(8*(-7 to 7) ) or row + (-7 to 7) |This is to find a rook|

            # Rook new using rays, this has cause me way too much mental pain.
            if move[0] == 'R':
                target = chessBoard[square]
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
                    print(check1_stop,check2_stop,check3_stop,check4_stop)
                    #print(f"Check 1: {check1}, {chessBoard[check1]} \tCheck 2: {check2}, {chessBoard[check2]}\tCheck 3: {check3}, {chessBoard[check3]} \tCheck 4: {check4}, {chessBoard[check4]}")
                    print(f"Check 1: {check1} \tCheck 2: {check2} \tCheck 3: {check3} \tCheck 4: {check4} \t Square: {square}") # Debug
                    print(check1, current_row * 8, (current_row + 1) * 8, current_row * 8 < check1 and check1 < (current_row + 1) * 8) # Debug

                    if current_row * 8 <= check1 and check1 < (current_row + 1) * 8 and check1_stop == False: # Could probably remove 1 of those and statements but too lazy to fix the like 20 bugs
                        print(f"Check 1: {check1}, {chessBoard[check1]}")
                        if str(chessBoard[check1]) == 'R' and colour_check(chessBoard[check1], target) == False:
                            chessBoard[square] = rook(chessBoard[check1].colour)
                            chessBoard[check1] = empty()
                            break

                        if str(chessBoard[check1]) != str(empty()):
                            print("Check 1 STOPPED:",chessBoard[check1])
                            check1_stop = True
                    print(check2, current_row * 8, (current_row + 1) * 8, current_row * 8 < check2 and check2 < (current_row + 1) * 8)

                    if current_row * 8 <= check2 and check2 < (current_row + 1) * 8 and check2_stop == False: # Could probably remove 1 of those and statements but too lazy to fix the like 20 bugs
                        print(f"Check 2: {check2}, {chessBoard[check2]}")
                        if str(chessBoard[check2]) == 'R' and colour_check(chessBoard[check2], target) == False:
                            print("working")
                            # Move
                            chessBoard[square] = rook(chessBoard[check2].colour)
                            # Delete
                            chessBoard[check2] = empty()
                            break

                        if str(chessBoard[check2]) != str(empty()):
                            print("Check 2 STOPPED:",chessBoard[check2])
                            check2_stop = True

                    if 0 < check3 and check3 < 64 and check3_stop == False: # Could probably remove 1 of those and statements but too lazy to fix the like 20 bugs
                        print(check3)
                        #print(f"Check 3: {check3}, {chessBoard[check3]}")
                        if str(chessBoard[check3]) == 'R' and colour_check(chessBoard[check3], target) == False:
                            chessBoard[square] = rook(chessBoard[check3].colour)
                            chessBoard[check3] = empty()
                            break

                        if str(chessBoard[check3]) != str(empty()):
                            print("Check 3 STOPPED:",chessBoard[check3])
                            check3_stop = True
                    if 0 <= check4 and check4 <= 64 and check4_stop == False: # Could probably remove 1 of those and statements but too lazy to fix the like 20 bugs
                        print(f"Check 4: {check4}, {chessBoard[check4]}")
                        if str(chessBoard[check4]) == 'R' and colour_check(chessBoard[check4], target) == False:
                            chessBoard[square] = rook(chessBoard[check4].colour)
                            chessBoard[check4] = empty()
                            break
                        if str(chessBoard[check4]) != str(empty()):
                            print("Check 4 STOPPED:",chessBoard[check4])
                            check4_stop = True






            # King moves 1 square any direction
            if move[0] == 'K':
                for i in [-9, -8, -7, -1, 1, 7, 8, 9]:
                    if square + i >= 0 and square + i <= 64:
                        if str(chessBoard[square+i]) == 'K' and colour_check(chessBoard[square+i], target) == False:
                            chessBoard[square] = king(chessBoard[square+i].colour)
                            chessBoard[square+i] = empty()
                        break
            # New bishop using rays
            if move[0] == 'B':
                target = chessBoard[square]
                current_row = square // 8
                # Varibles to be used to stop the checks for the ray if it hits a piece
                check1_stop,check2_stop,check3_stop,check4_stop = False,False,False,False
                # from 1 - 7 because thats the max move len in a 8 by 8 chessboard
                for i in range(1,8):
                    # up left / down left
                    check1 = square + i * 7
                    check2 = square - i * 7
                    # up right / down right
                    check3 = square + i * 9
                    check4 = square - i * 9
                    # Current row checking for up and down
                    up_current_row, down_current_row = current_row + i, current_row - i

                    print(f"Check 1: {check1} \tCheck 2: {check2}")
                    if up_current_row * 8 <= check1 and check1 < (up_current_row + 1) * 8 and check1_stop == False:
                        if str(chessBoard[check1]) == 'B' and colour_check(chessBoard[check1], target) == False:
                            chessBoard[square] = bishop(chessBoard[check1].colour)
                            chessBoard[check1] = empty()
                            break
                        if str(chessBoard[check1]) != str(empty()):
                            check1_stop = True

                    if down_current_row * 8 <= check2 and check2 < (down_current_row + 1) * 8 and check2_stop == False:
                        if str(chessBoard[check2]) == 'B' and colour_check(chessBoard[check2], target) == False:
                            chessBoard[square] = bishop(chessBoard[check2].colour)
                            chessBoard[check2] = empty()
                            break
                        if str(chessBoard[check2]) != str(empty()):
                            check2_stop = True

                    if up_current_row * 8 <= check3 and check3 < (up_current_row + 1) * 8 and check3_stop == False:
                        if str(chessBoard[check3]) == 'B' and colour_check(chessBoard[check3], target) == False:
                            chessBoard[square] = bishop(chessBoard[check3].colour)
                            chessBoard[check3] = empty()
                            break
                        if str(chessBoard[check3]) != str(empty()):
                            check3_stop = True

                    if down_current_row * 8 <= check4 and check4 < (down_current_row + 1) * 8 and check4_stop == False:
                        if str(chessBoard[check4]) == 'B' and colour_check(chessBoard[check4], target) == False:
                            chessBoard[square] = bishop(chessBoard[check4].colour)
                            chessBoard[check4] = empty()
                            break
                        if str(chessBoard[check4]) != str(empty()):
                            check4_stop = True
                    pass

            if move[0] == 'Q':
                target = chessBoard[square]
                current_row = square // 8
                # Variables to be used to stop the checks for the ray if it hits a piece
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
                        if str(chessBoard[check1]) == 'Q' and colour_check(chessBoard[check1], target) == False:
                            chessBoard[square] = queen(chessBoard[check1].colour)
                            chessBoard[check1] = empty()
                            break
                        if str(chessBoard[check1]) != str(empty()):
                            check1_stop = True

                    if current_row * 8 <= check2 and check2 < (current_row + 1) * 8 and check2_stop == False: # Could probably remove 1 of those and statements but too lazy to fix the like 20 bugs
                        if str(chessBoard[check2]) == 'Q' and colour_check(chessBoard[check2], target) == False:
                            chessBoard[square] = queen(chessBoard[check2].colour)
                            chessBoard[check2] = empty()
                            break
                        if str(chessBoard[check2]) != str(empty()):
                            check2_stop = True

                    if 0 < check3 and check3 < 64 and check3_stop == False: # Could probably remove 1 of those and statements but too lazy to fix the like 20 bugs
                        if str(chessBoard[check3]) == 'Q' and colour_check(chessBoard[check3], target) == False:
                            chessBoard[square] = queen(chessBoard[check3].colour)
                            chessBoard[check3] = empty()
                            break
                        if str(chessBoard[check3]) != str(empty()):
                            check3_stop = True

                    if 0 <= check4 and check4 <= 64 and check4_stop == False: # Could probably remove 1 of those and statements but too lazy to fix the like 20 bugs
                        if str(chessBoard[check4]) == 'Q' and colour_check(chessBoard[check4], target) == False:
                            chessBoard[square] = queen(chessBoard[check4].colour)
                            chessBoard[check4] = empty()
                            break
                        if str(chessBoard[check4]) != str(empty()):
                            check4_stop = True
                    # Bishop part
                    if up_current_row * 8 <= check5 and check5 < (up_current_row + 1) * 8 and check5_stop == False:
                        if str(chessBoard[check5]) == 'Q' and colour_check(chessBoard[check5], target) == False:
                            chessBoard[square] = bishop(chessBoard[check5].colour)
                            chessBoard[check5] = queen()
                            break
                        if str(chessBoard[check5]) != str(empty()):
                            check5_stop = True

                    if down_current_row * 8 <= check6 and check6 < (down_current_row + 1) * 8 and check6_stop == False:
                        if str(chessBoard[check6]) == 'Q' and colour_check(chessBoard[check6], target) == False:
                            chessBoard[square] = queen(chessBoard[check6].colour)
                            chessBoard[check6] = empty()
                            break
                        if str(chessBoard[check6]) != str(empty()):
                            check6_stop = True

                    if up_current_row * 8 <= check7 and check7 < (up_current_row + 1) * 8 and check7_stop == False:
                        if str(chessBoard[check7]) == 'Q' and colour_check(chessBoard[check7], target) == False:
                            chessBoard[square] = queen(chessBoard[check7].colour)
                            chessBoard[check7] = empty()
                            break
                        if str(chessBoard[check7]) != str(empty()):
                            check7_stop = True

                    if down_current_row * 8 <= check8 and check8 < (down_current_row + 1) * 8 and check8_stop == False:
                        if str(chessBoard[check8]) == 'Q' and colour_check(chessBoard[check8], target) == False:
                            chessBoard[square] = queen(chessBoard[check8].colour)
                            chessBoard[check8] = empty()
                            break
                        if str(chessBoard[check8]) != str(empty()):
                            check8_stop = True
        pass
"""

### From king_attack.py

"""
    for count,move in enumerate(current_legal_moves):
        print(count)
        print("The  NEW len of current_legal_moves is",len(current_legal_moves))
        # Creates a test board
        testBoard = copy.deepcopy(chessBoard)
        move_notation = str(testBoard[move[0]]) + reverse_notation_conversion(move[0]) + reverse_notation_conversion(move[1])
        movement(move_notation, turn, testBoard)
        #print(printBoard(testBoard))

        # Only goes through ever other move
        print(move)
        for other_colour_move in check_legal_moves(flipped_colour):
            if other_colour_move[1] == king_pos:
                #print(f" Attacking piece: {str(chessBoard[other_colour_move[0]]), other_colour_move[0], other_colour_move[1]}  King Pos {king_pos} Invaild Move: {str(chessBoard[move[0]]),move}")
                #print("\n\n\nITS WORKING!!!!\n\n\n")
                current_legal_moves.remove(move)
                break
            #else:
            #    print(f"Vaild Move: {str(chessBoard[move[0]]),move,king_pos,other_colour_move[1]}")
            # Resets chessBoard


    return current_legal_moves
"""

