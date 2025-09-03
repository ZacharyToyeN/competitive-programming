#--------------------------------
#    ! Unused, moved to host    |
#--------------------------------

# Everything you see on screen


# Our lord and saviour https://www.w3.org/TR/xml-entity-names/025.html
from darkestStSHost import *
from darkestStSSettings import *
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
    "l\ ",
    "| \ ",
    "|  \ ",
    "@@@@@@",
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




if __name__ == '__main__':
    screen = printScreen(players, enemies, backgroundTop, backgroundLeft, backgroundRight, backgroundBottom)
    for line in screen:
        print(line)
    cards = display_cards(player_deck.hand)
    for card_line in cards:  print(card_line)

