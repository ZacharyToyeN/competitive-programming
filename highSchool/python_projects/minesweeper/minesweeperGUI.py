from minesweeper_functions import *
from termcolor import colored, cprint

coloredMines = colored('mines', 'red')
coloredFlag = colored("flag", 'green')
cflagged = colored("flagged", 'green')
def minesweeperIntro():
    print("Welcome to Egypt ".center(80),"\n","There are 23,000,000 active landmines here".center(80),"\n",end='')
    print("How to Play:\n- Indicate a tile using it's letter followed by the number (b4)\n- [TILE] reveals the indicated tile\n- f [TILE] flags the indicated tile\n- uf [TILE] unflags a the indicated tile")
    print(f"\nAvoid Revealing {coloredMines}, if you do you die (IRL)")
    print(f"Use Flags to {coloredFlag} the mines to avoid blowing up")
    print("Winning isn't allowed")


def minesweeperLose(board_obj, time):
    revealed_tile_count = 0
    for tile in board_obj.board:
        if tile.revealed == True and not isinstance(tile, Mine):
            revealed_tile_count += 1
    percentage_revealed = revealed_tile_count / (board_obj.columns * board_obj.rows) * 100
    print(f"You revealed {revealed_tile_count} tiles before blowing up, that's {percentage_revealed}% which isn't 100%. . . ")
    print(f"You spent {round(time,2)} seconds alive")

def minesweeperWin(board_obj, time):
    revealed_tile_count = 0
    flagged_count = 0
    for tile in board_obj.board:
        if tile.revealed == True and not isinstance(tile, Mine):
            revealed_tile_count += 1
        if tile.flagged == True and isinstance(tile, Mine): # Just double checking, not needed because subtract the revealed tiles from the total tiles
            flagged_count += 1
    avg_time_per_tile = time / revealed_tile_count
    print(f"You revealed {revealed_tile_count} tiles and {cflagged} {flagged_count} mines successfully in {round(time, 2)} seconds")
    print(f"You average time to reveal 1 tile was {round(avg_time_per_tile, 2)}\n")
    print("=====You win!=====".center(80))
    print("for now".center(80))



if __name__ == '__main__':
    minesweeperIntro()
