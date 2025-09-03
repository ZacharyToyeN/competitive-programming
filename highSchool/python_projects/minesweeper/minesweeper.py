import os
import time
"""
# My brain is gone so. ..
ROWS = horizontally
COLUMNS = vertically
1 2 3 4
5 6 7 8
Rows = 2
Columns = 4
"""

from minesweeper_functions import *
from minesweeperGUI import *

clear = lambda: os.system('clear')

if __name__ == '__main__':
    Board = Board(5, 4) # Creates a 5 x 5 board
    TOTAL_FLAGS = round(Board.rows * Board.columns / 5)
    populate_mines(Board.board, TOTAL_FLAGS)
    number_tiles(Board)
    flagged_mines = 0
    flagged_wrong = 0



    minesweeperIntro() # Plays the intro
    start_time = time.time()
    while 1:
        cur_time = time.time() - start_time
        print(print_board(Board.rows, Board.columns, Board.board, cur_time, TOTAL_FLAGS - flagged_mines - flagged_wrong))
        check_tile = input("Enter tile to reveal: ")
        action, letter, number = None, None, None

        # User can end the program by typing certain keywords.
        if check_tile.lower() in ["quit", "q", "exit"]:
            print("Terminating Program. . . ")
            exit()

        # Making sure that the input is valid ([letter][number]) or (f [letter][number])or (uf [letter][number])
        if len(check_tile) < 2 or len(check_tile) > 4 + len(str(Board.rows)): # Makes sure that the input is a possible length is because 4 from [uf [LETTER]] and then the max len of the number.
            print("Invalid Input! NOT RIGHT LENGTH")
            continue
        if check_tile [:2] == 'f ':
            action = 'flag'
            letter, number = check_tile[2], check_tile[3:]
        elif len(check_tile) >= 3:
            if check_tile[:3] == 'uf ':
                action = 'unflag'
                letter, number = check_tile[3], check_tile[4:]

        else:
            letter, number = check_tile[0], check_tile[1:]
        try:
            number = int(number)
        except:
            print("NOT INT")
            print("Invalid Input! ")
            continue
        # DEBUG print(action, letter, number, Board.rows )
        # Make sure that the letter is a letter and the number is in range
        if (letter.isalpha() == False) or (number >= Board.rows):
            print("Invalid Input! NOT ALPHA OR NUMBER TOO BIG")
            continue
        # Make sure that the letter is in range
        if ord(letter) <= ord('Z'):
            valletter = ord(letter) - ord('A') + 26 # valletter stands for Validate Letter
        elif ord(letter) <= ord('z'):
            valletter = ord(letter) - ord('a')
        if valletter >= Board.columns:
            print("Invalid Input! Letter not in board ")
            continue
        # Done validating input


        # Make sure input is valid first the first char of input must but isalpha()
        # Second if f isn't the
        if check_tile[:2] == 'f ':
            flag_increase = True
            tile_number = notation_to_number(Board, check_tile[2:])
            if Board.board[tile_number].revealed == True or Board.board[tile_number].flagged == True:
                flag_increase = False
            flag(Board, tile_number) # FLAGs the tile
            if flag_increase == True:
                if isinstance(Board.board[tile_number], Mine):
                    flagged_mines += 1
                else:
                    flagged_wrong += 1

        elif check_tile[:3] == 'uf ':
            flag_increase = True
            tile_number = notation_to_number(Board, check_tile[3:])
            if Board.board[tile_number].revealed == True or Board.board[tile_number].flagged == False:
                flag_increase = False
            deflag(Board, tile_number) # unflags the tile
            if flag_increase == True:
                if isinstance(Board.board[tile_number], Mine):
                    flagged_mines -= 1
                else:
                    flagged_wrong -= 1

        else:
            blowup = reveal_tile(Board, notation_to_number(Board, check_tile)) # Reveals the tile
            # DEBUG print(blowup)
            if blowup == True: # If the reveal_tile function returns true the the tile is a mine,
                print(print_board(Board.rows, Board.columns, Board.board, time.time() - start_time, TOTAL_FLAGS - flagged_mines - flagged_wrong))
                minesweeperLose(Board, time.time() - start_time)
                exit() # End the game
        if flagged_mines == TOTAL_FLAGS and flagged_wrong == 0:
            minesweeperWin(Board, time.time() - start_time)
            exit()
        os.system('clear') # Clears the screen


# x  = notation_to_number(Board, 'a0')
# print(x)
# print(number_to_notation(Board, x))

