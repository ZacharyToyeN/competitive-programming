import random
from termcolor import colored, cprint

unrevealed = '□' # the symbol for unrevealed tiles
dead_square = '' # LATER for if I want to make different looking boards
flagged_square = colored('F','green')
# Classes for mine and empty tile
class Mine:
    def __init__(self, revealed = False):
        self.revealed = revealed
        self.value = None # This is the value as in the number of a normal tile
        self.symbol = colored('©', 'red') # Just for show
        self.flagged = False

    def printTile(self):
        if self.flagged == True:
            return flagged_square
        if self.revealed == False:
            return unrevealed
        return self.symbol


class Tile:
    def __init__(self, revealed = False, value = None):
        self.revealed = revealed
        self.value = value
        self.flagged = False


    def printTile(self):
        if self.flagged == True:
            return flagged_square
        if self.revealed == False:
            return unrevealed
        return self.value # Else return the number that the tile is

# Create 1d array that repesents a 2d plane
class Board:
    def __init__(self, rows, columns):
        self.rows = rows
        self.columns = columns
        self.board = [Tile() for i in range(rows * columns)]

# This prints the board that you see, including timer, flags, and lettered/numbered rows and columns
alphabet = 'a  b  c  d  e  f  g  h  i  j  k  l  m  n  o  p  q  r  s  t  u  v  w  x  y  z  A  B  C  D  E  F  G  H  I  J  K  L  M  N  O  P  Q  R  S  T  U  V  W  X  Y  Z'
def print_board(rows, columns, board, time, flags_used): # rows = 3, columns = 2
    output = ''
    output += str(flags_used) + '⚑' + ('TIME ' + str(round(time, 2))).rjust(3*columns + 8 - len(str(flags_used)) - 1) # +8 for the tab, and 3 * columns because there are 2 spaces between each tile, to keep it in line, - 1 for the flag symbol, and -the len of the amount of mines
    for row in range(0, rows ):
        output += f'\n     {row}\t|'
        for column in range(0, columns):
            output += ' ' + str(board[row * columns + column].printTile()) + ' '
    output = output + '\n\t-' + ('---' * columns) + '\n\t  ' + alphabet[:columns*3]
    return output

# might need to deep copy the board and then return it, hopefully this works.
def populate_mines(board, amount):
    # Takes all places in the board and randomly picks 'amount' of them without repeats
    tiles_for_mining = random.sample(range(0, len(board)), amount) # mining as in planting landmines on, not mining for diamonds
    #DEBUG print(tiles_for_mining)
    for tile in tiles_for_mining:
        #DEBUG print("mined",tile,board[tile])
        board[tile] = Mine()

    pass

# Working, it takes in the board object and a tile you want to check
# Then it returns a string or False (if not an edge tile) that tells you what kind of edge tile it is.
def is_edge_tile(board_obj, tile): # tile number
    rows = board_obj.rows
    columns = board_obj.columns

    if tile < 0 or tile > len(board_obj.board):
        raise Exception("Skill Issue + bad code + TILE NOT IN BOARD + go debug + cope harder + procrastinator")

    # Corners -> 3 adjecent tiles
    if tile == 0: return "cornerTL" # Top Left
    if tile == columns - 1: return "cornerTR" # Top right (-1 because it starts at 0)
    if tile == len(board_obj.board) - 1: return "cornerBR" # Bottom Right
    if tile == columns * (rows - 1): return "cornerBL" # bottom Left # rows - 1 because it gives the second last row but its the first element of the last row because the inde starts at 0

    # Edges -> 5 adjecent tiles | don't have to worry about corners because if so they already returned a value
    if tile < columns: # Not <= because starts at 0
        return "top"
    if tile > columns * (rows - 1):
        return "bottom"
    if tile % columns == 0:
        return "left"
    if tile % columns == columns - 1:
        return "right"
    return False
    raise Exception("Skill Issue + bad code + NOT A EDGE TILE + go debug + cope harder + procrastinator")
"""
Rows = 3
Columns = 5
0  1  2  3  4
5  6  7  8  9
10 11 12 13 14

For 7 -> adj = [-columns - 1, -columns, -columns + 1, -1, 1, columns - 1, columns, columns + 1]
                    1              2        3          6  8      11          12        13
7 - 5 - 1
7 + 5 + 1
"""
# adds the number to the tiles makes use of the is_edge_tile function
# Working
def number_tiles(board_obj): # Takes in the board object and makes all of the
    rows = board_obj.rows
    columns = board_obj.columns
    for tile_num, tile in enumerate(board_obj.board):
        if isinstance(tile, Tile):
            nearby_mines = 0 # Running total, of the number of nearby mines
            nearby_tiles = { # This is what you need to add to the tile number to find the adjecent 8 tiles
                False       : [-columns - 1, -columns, -columns + 1, -1, 1, columns - 1, columns, columns + 1],
                "cornerTL"  : [1, columns, columns + 1],
                "cornerTR"  : [-1, columns - 1, columns],
                "cornerBL"  : [-columns, -columns + 1, 1],
                "cornerBR"  : [-columns - 1, -columns, -1],
                "top"       : [-1, 1, columns - 1, columns, columns + 1],
                "right"     : [-columns - 1, -columns, -1, columns - 1, columns,],
                "bottom"    : [-columns - 1, -columns, -columns + 1, -1, 1],
                "left"      : [ -columns, -columns + 1, 1, columns, columns + 1],
            }
            adj_tiles = nearby_tiles[is_edge_tile(board_obj, tile_num)]
            #DEBUG print(adj_tiles)
            for i in adj_tiles: # All 8 adjecent tiles
                if i + tile_num < len(board_obj.board):
                    if isinstance(board_obj.board[i + tile_num], Mine): # If it is a mine then nearby_mines ++;
                        nearby_mines += 1
            if nearby_mines == 1:
                tile.value = colored(nearby_mines, 'blue')
            elif nearby_mines == 2:
                tile.value = colored(nearby_mines, 'cyan')
            elif nearby_mines == 3:
                tile.value = colored(nearby_mines, 'magenta')
            elif nearby_mines == 4:
                tile.value = colored(nearby_mines, 'yellow')
            else:
                tile.value = nearby_mines
            #DEBUG print(tile.value)
    pass

# Seems to Work. O(1)
# Memory -> 5 variables
# Speed -> 8? idk no for loops
def notation_to_number(board_obj, notation): # Takes in a letter followed by the row number, converts it to tile by index
    rows = board_obj.rows
    columns = board_obj.columns
    letter = notation[0]

    if ord(letter) <= ord('Z'):
        letter = ord(letter) - ord('A') + 26
    elif ord(letter) <= ord('z'):
        letter = ord(letter) - ord('a')
    else:
        raise Exception("Skill Issue + bad code + LETTER NOT A LETTER + go debug + cope harder + procrastinator")
    # DEBUG print("Notation",notation)
    number = int(notation[1:])
    if letter > columns or number > rows:
        raise Exception("Skill Issue + bad code + OUT OF BOUNDS / BOARD IN NOTATION TO NUMBER  + go debug + cope harder + procrastinator")
    tile = (number) * columns + letter
    # DEBUG print(chr(letter + ord('A')), letter, number, tile)
    return tile


# Finally works
# O(1)
def number_to_notation(board_obj, number): # Takes in the
    rows = board_obj.rows
    columns = board_obj.columns
    if number > rows * columns - 1:
        raise Exception("Skill Issue + bad code + NUMBER OUT OF BOUNDS + go debug + cope harder + procrastinator")
    column_letter = (number) % columns # un-broke
    row_number = (number) // columns # Good
    if column_letter <= 26:
        column_letter = chr(column_letter + ord('a'))
    elif column_letter <= 52:
        column_letter = chr(column_letter + ord('A') - 26) # - 26 because the number is +26 from the notation to number function
    else:
        raise Exception("Skill Issue + bad code + WHY THE FRICK IS YOUR BOARD BIGGER THAN 52 ???? + go debug + cope harder + procrastinator")
    return column_letter + str(row_number)

# Takes in the board object, the tile number, and if it shoudl do multi reveal
def reveal_tile(board_obj, tile, do_multi = True):
    rows = board_obj.rows
    columns = board_obj.columns
    board = board_obj.board
    if board[tile].revealed == True:
        return "You idot you already looked here"
    if board[tile].flagged == True:
        return "This tile is FLAGGED plz unflag"
    if board[tile].value == 0 and do_multi == True:
        multireveal(board_obj, tile)
    board[tile].revealed = True
    if isinstance(board_obj.board[tile], Mine): # If its a mine return true that it is a mine
        return True
    else:
        return False




def multireveal(board_obj, tile): # If the tile is a 0 reveal all surronding tiles
    rows = board_obj.rows
    columns = board_obj.columns
    board = board_obj.board
    if board[tile].value != 0:
        return "no multi for you"
    nearby_tiles = { # This is what you need to add to the tile number to find the adjecent 8 tiles
        False       : [-columns - 1, -columns, -columns + 1, -1, 1, columns - 1, columns, columns + 1],
        "cornerTL"  : [1, columns, columns + 1],
        "cornerTR"  : [-1, columns - 1, columns],
        "cornerBL"  : [-columns, -columns + 1, 1],
        "cornerBR"  : [-columns - 1, -columns, -1],
        "top"       : [-1, 1, columns - 1, columns, columns + 1],
        "right"     : [-columns - 1, -columns, -1, columns - 1, columns,],
        "bottom"    : [-columns - 1, -columns, -columns + 1, -1, 1],
        "left"      : [ -columns, -columns + 1, 1, columns, columns + 1],
    }
    adj_tiles = nearby_tiles[is_edge_tile(board_obj, tile)]
    for adj_tile in adj_tiles:
        if board[adj_tile + tile].revealed != True:
            board[adj_tile + tile].revealed = True
            multireveal(board_obj, adj_tile + tile)
    pass


# To flag a tile
def flag(board_obj, tile):
    board = board_obj.board
    if board[tile].revealed == True:
        return "This tile is already revealed"
    board_obj.board[tile].flagged = True
    # DEBUG print(tile, board[tile].flagged)


def deflag(board_obj, tile):
    board_obj.board[tile].flagged = False


