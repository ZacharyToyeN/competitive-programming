# The settings of the game


# Darkest Slay the Spire Functions
MIN_ACCURACY = 1 # If the evasion exceeds the accuracy, this becomes the accuracy
EXIT_WORDS = ['exit','end','terminate'] # Words that will end the program
ACTION_WORDS = ['use', 'info', 'drink', 'inventory'] # Words that are actions (use - uses a card, info - gets info on a card, drink - drinks a potion, inventory - view your inventory)

DMG_NULL_POINT = 0.4 # If the damage is too low nullifiy it to 0 instead of 5% of orginal damage


OMIT_WORDS_IF_TOO_LONG = True # If a word is longer than the allow len the remove it from the text? Breaks formating when False
CUT_OFF_TEXT = True # Cut of text from the bottom of the card if the text is too long ? Breaks formating when False

# Darkest Slay the Spire GUI
CARD_WIDTH = 16 # How long are the cards, MUST be more than 2
CARD_HEIGHT = 8 # How tall the cards are + 2




