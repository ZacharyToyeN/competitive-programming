# This is where the scene is set, objets for the field both sides
from time import sleep # Sleep
from os import system # Lets me clear screen
from inputimeout import inputimeout, TimeoutOccurred # Timer input (eg. you have 2 seconds to input)
from darkestStSClasses import *
from darkestStSFunctions import *
from darkestStSCards import *

# Also holds GUI Now
backgroundTop = [
                "          _____/=====================\__________________________________/\_____    " ,
                "     /──────────────────────────────────────────────────────────────────────────\\" ,
                "    /                                                                            \\"]
backgroundLeft = [
    "   /",
    "  /|",
    " / |",
    "/--|",
    "|__|",
]

backgroundRight = [
    "|",
    "|\ ",
    "| \ ",
    "|--\ ",
    "|__|",
]
backgroundBottom = [
    "──────────────────────────────────────────────────────────────────────────────────────────",
    "|                                                                                        |",

]
# Takes in the players list, the enemies list, top background, leftbackground, right background, and bottom background
# Returns a list that can be printed for display to the player
def printScreen(players, enemies, Tbg, Lbg, Rbg, Bbg):
    output = []
    p0 = players[0] if players[0] else False
    p1 = players[1] if players[1] else False
    p2 = players[2] if players[2] else False
    p3 = players[3] if players[3] else False
    space = ['    ','     ','    ']
    e0 = enemies[0] if enemies[0] else False
    e1 = enemies[1] if enemies[1] else False
    e2 = enemies[2] if enemies[2] else False
    e3 = enemies[3] if enemies[3] else False

    # Print the top background
    for piece in Tbg:
        output.append(piece)

    # printing the names
    unfinished_line = "".ljust(5)
    for entity in [p0,p1,p2,p3,None,e0,e1,e2,e3]:
        if not entity:
            unfinished_line += "\t"
            continue
        unfinished_line += (entity.name.center(10))
    output.append(unfinished_line)

    # prints the left, right backgrounds, and the players/enemies
    for row in range(3):
        unfinished_line = ""
        unfinished_line += Lbg[row].ljust(5)
        for entity in [p0,p1,p2,p3,space,e0,e1,e2,e3]:
            if entity and entity != space:
                unfinished_line += entity.printer()[row].center(10)
            else:
                unfinished_line += "\t"
        unfinished_line +=  ('\t  ' + Rbg[row].rjust(0))
        output.append(unfinished_line)


    unfinished_line = "".ljust(5)
    # Prints out the health
    for entity in [p0,p1,p2,p3,None,e0,e1,e2,e3]:
        if not entity:
            unfinished_line += "\t"
            continue
        if entity.current_hp >= entity.max_hp/10*8: # Above 80% Make it green
            unfinished_line += colored((str(entity.current_hp) + '/' + str(entity.max_hp) + ' hp').center(10),'green')
        elif entity.current_hp >= entity.max_hp/10*4: # Above 40% yellow
            unfinished_line += colored((str(entity.current_hp) + '/' + str(entity.max_hp) + ' hp').center(10),'yellow')
        else: # Below 40% make it red
            unfinished_line += colored((str(entity.current_hp) + '/' + str(entity.max_hp) + ' hp').center(10),'red')

    output.append(unfinished_line)


    output.extend(Bbg) # Adds the bottom background
    return output

# Wrapper func for printScreen
def printScreenEZ(players, enemies) -> list:
    screen = printScreen(players, enemies, backgroundTop, backgroundLeft, backgroundRight, backgroundBottom)
    for line in screen: print(line) # Printing the screen
    return screen

# Takes in a list of cards (normally the players deck from the playerDeck object)
# Returns a list that can be printed for display for the player

# Coloring scheme
# white for common,
def display_cards(cards):
    num_cards = len(cards)
    output = []
    # Adding the tops on the cards
    output.append(''.join(['─' * CARD_WIDTH + ' ' for i in range(num_cards)]))
    # Adding the names
    output.append(''.join(['|' + card.name.center(CARD_WIDTH - 2) + '| ' for card in cards]))
    output.append(''.join([('|' + '-' * (CARD_WIDTH - 2) + '| ') for card in cards])) # New line
    unfinished_line = ''
    for i in range(CARD_HEIGHT):
        unfinished_line = ''
        for card in cards:
            if i <  len(text_parser(card.info, CARD_WIDTH - 3, CARD_HEIGHT)):
                unfinished_line += ('| ' + text_parser(card.info, CARD_WIDTH - 3, CARD_HEIGHT)[i].ljust(CARD_WIDTH - 3) +'| ')
            else:
                unfinished_line += ('|' + ' ' * (CARD_WIDTH - 2) + '| ')
        output.append(unfinished_line)
    # Adding on the bottom
    output.append(''.join(['─' * CARD_WIDTH + ' ' for i in range(num_cards)]))
    return output
# Wrapper part 2
def display_cardsEZ(deck_obj) -> list:
    cards = display_cards(deck_obj.hand)
    for i in cards: print(i)
    return cards



#=================================================================================================
#                                                                                                |
#                           Time for hosting! This is the main driver code                       |
#                                                                                                |
#=================================================================================================


# hp, block, crit %, crit dmg, eva, acc, spd, def, res, max mana
base_player = Player('player', 20, 0, 0, 0, 5, 5, 5, 0, 0, 5)
# What cards the player has in their deck
player_deck = PlayerDeck(BladeDance(),BladeDance(),BladeDance(),Block(), BladeDance(), TurretFire())
player_deck.draw(4) # Draw 4 cards into hand
players = [None, None, base_player, None] # Friendlies side
# enemies = [None, None, None, None]
enemies = [Soldier(), None, None, None] # Enemies side
enemies = [Soldier(), Soldier(), Soldier(), Soldier()]
enitities = []

# Player is used to determine if combat ends
def combat(player, friendlies, enemies):
    print(
        "\nCombat Starting"+
        "\n====================================="+
        "\n|                                   |"+
        "\n|                                   |"+
        "\n=====================================\n"
    )
    sleep(3) # Let the user see what happened for 3 seconds
    system('clear')
    while player.current_hp > 0 and enemies: # While the player's hp is higher than 0 and enemies still exist continue combat
        for i in friendlies:
            if i:
                enitities.append([i,'friendly'])
        for i in enemies:
            if i:
                enitities.append([i,'enemy'])
        signed_order = get_initiative_order_signed(enitities)

        # for i in signed_order: print(i[0].name, i[0].initiative,i[1])
        for entity, sign in signed_order:
            if not isinstance(entity, Player): # Not a player
                if sign == 'friendly':
                    entity.take_turn(players[::-1], enemies) # Players is always reverse for functions because I made a stupid design choice at the start
                if sign == 'enemy':
                    entity.take_turn(enemies, players[::-1]) # I put it in the order so that it was readable not thinking about coding it
                printScreenEZ(players,enemies) # Prints the screen
                display_cardsEZ(player_deck) # Prints the cards in hand
                sleep(3) # Let the user see what happened for 3 seconds
                system('clear') # Clear to make it look like animation and reduce lag

            else: # Player's turn
                printScreenEZ(players,enemies)
                display_cardsEZ(player_deck)
                player_turn(player_deck, base_player, players[::-1], enemies) # Function in dstsfunc, let's the player play cards
if __name__ == '__main__': # Just for saftety
    combat(base_player, players, enemies)
    pass



