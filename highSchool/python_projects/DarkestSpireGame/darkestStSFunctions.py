# Functions that the program will use to run
# This where most of the code will be
import random
from darkestStSSettings import *
# Don't import GUI because it creates a import cycle
 
# This handeds the players turn and them playing cards
def player_turn(player_deck_obj, player, friendlies, enemies):
    hand_cards = [card.name.lower() for card in player_deck_obj.hand]
    enemy_names = [enemy.name.lower() for enemy in enemies]
    print(hand_cards)
    print("Your Turn Begins\n━━━━━━━━━")
    while True:
        action = input("> ").lower()
        print("Action is",action)
        if action in EXIT_WORDS:
            print("Exiting program. . . "); exit()

        if action in hand_cards:
            place = hand_cards.index(action)
            print(place)
            if player_deck_obj.hand[place].targeting == True:
                target = None
                while target == None:
                    target = input("Target? ").lower()
                    if target in enemy_names and target != 'none':
                        target = enemy_names.index(target)
                    elif isnumeric(target): # They entered the
                        if enemies[target + 1] != None:
                            target += 1 # Most people index starting at 1 so yea
                    else:
                        target = None # Else invalid
                        print("Invalid target! Enter a name or number ")
                # Target is the index in enemies that the target is at.
                player_deck_obj.hand[place].use_card(player, friendlies, enemies, player_deck_obj, place, target) # Uses the card
                break
            else:
                player_deck_obj.hand[place].use_card(player, friendlies, enemies, player_deck_obj, place) # Uses the card
                break

        action = action.split()
        if len(action) <= 0: # There is no input, so continue
            print("Invaild Input"); continue

        if action[0] not in ACTION_WORDS:
            print("Invaild Input"); continue

        if len(action) >= 2:
            if action[0] == 'use': # Use a card action
                card_name = ' '.join(action[1:]).lower()
                for count, card in enumerate(player_deck_obj.hand): # If there is a card of the same name in the hand then take the first one and use it
                    if card_name == card.name.lower():
                        card_num = count
                        break
                else:
                    print(f"You have no card called {card_name} in your hand."); continue

                player_deck_obj.hand[card_num].use_card(player, enemies, player_deck_obj, card_num) # Uses the card
            if action[0] == 'info': # Get info about a card
                card_name = ''.join(action[1:]).lower()

                # Call the function


def use_card():
    pass

# This takes in a list of player and enemies classes
# It orders them based on initiative/spd stat, determining who's turn it is first
# It will return the sorted list
def get_initiative_order(entities):
    random.shuffle(entities)
    order = []
    for entity in entities:
        for count, entity_placed in enumerate(order):
            if entity.initiative > entity_placed.initiative:
                order.insert(count, entity)
                break
        else:
            order.append(entity)
    return order
# Same thing but every entities also holds if it's a friendly or enemy to the player
def get_initiative_order_signed(entities):
    random.shuffle(entities)
    order = entities
    order = sorted(order,key=lambda x:x[0].initiative, reverse=True)
    return order
# Takes in the attackers accuracy, and the defenders evasion
# Returns wether or not the defender evades the attack
def attempt_evasion(self, accuracy, evasion):
    total_accuracy = accuracy - evasion
    if total_accuracy <= 0: # Always there is a chance to hit, never 0
        total_accuracy = MIN_ACCURACY
    total_accuracy = round(total_accuracy * 10) # This lets the accuracy have 1 decimal point
    random_seed = random.rand(range(1, 1000)) # 100 * 10
    if total_accuracy >= random_seed: # If the tot acc is more than the random number then the attack hits
        return True # Attack hits
    return False # Attack misses

# Does the damage crit?
def does_crit(crit_rate):
    total_accuracy = round(crit_rate * 10) # This lets the accuracy have 1 decimal point
    random_seed = random.randint(1,1000) # 100 * 10
    if total_accuracy >= random_seed: # If the tot acc is more than the random number then the attack hits
        return True # Attack hits
    return False # Attack misses




# A function to calculate damage dealt, accounts for damage type, and res/def
def dmg_calculation(defender, damage, dmg_type):
    final_dmg = 0
    if dmg_type not in ['normal','arts','true','elemental']:
        return False # The damage type is not valid so return nothing
    if dmg_type == 'normal': # Normal damage is a flat reduction in damage taken -
        final_dmg = damage - defender.defense
    if dmg_type == 'arts': # Arts damage is reduced based on resistance and its a percentage reduction eg. 10 res means you take -10% dmg
        final_dmg =  damage - (damage * (defender.resistance / 100)) # damage - percent of damage resisted by resistance
    if dmg_type == 'true':
        final_dmg = damage

    if final_dmg < damage * 0.05: # If the final damage is less than 5% of original damage, make it 5%
        if final_dmg < DMG_NULL_POINT: # If the damage is below the nullification point, it's 0
            final_dmg = 0
        final_dmg = damage * 0.05

    return round(final_dmg, 1) # Only dealing with 1 decimal point, because I don't like reading to many numbers






# A function to choose a random enemy to attack
# Takes in a list of enemies, and returns
def choose_rand_target(targets):
    possible_targets = [i for i in range(len(targets)) if targets[i] is not None] # A list of numbers where each index is a enemy
    target = random.choice(possible_targets)
    return target




# Splits up the text into a list based on length for printing on the cards as to not break them
# Takes a string of text, the max len in characters for each line and the max amount of lines
def text_parser(text, max_len, max_rows):
    max_len += 1 # For the space
    output = [] # Output a array
    unfinished = ''
    text = text.split() # Split up the text
    for word in text:
        if OMIT_WORDS_IF_TOO_LONG: # if the word is too long don't include it
            if len(word) >= max_len: # or = because of same len words but i added + 1
                continue
        if len(unfinished) + len(word) + 1 > max_len: # If the word will make the line too long, new line
            if unfinished[-1] == ' ':
                unfinished = unfinished[:-1] # Remove the space at the end if it is there
            output.append(unfinished)
            unfinished = ''
        unfinished += (word + ' ') # Add a space because I removed them
    if unfinished: # clean up loose ends
        if unfinished[-1] == ' ':
            unfinished = unfinished[:-1]
            output.append(unfinished)

    if len(output) > max_rows: # Too much text for the card
        output = output[:max_rows]

    return output



if __name__ == '__main__':
    print(text_parser('ag asdf das fas gag e sda be tbe wva fg wae fga fdga dga gadsaf asd faf d sf dsa fas df sdf adsf asf f adsadfwadfsngj wewrjkgejfaj adkslfj l alsdkfjadsklfj assadf sadfjlkasdf joelsgjfwalsfasjflsdjf l sadl kfasdjfkldsf aflds sldf asdklfja;fla skjdfak;lasjf ds;jlfk asdf jadfjwierjgogqhrgbwte4u5jgw4tout05 tj2qguww0 3t4u 40t4303i4 353 523 5  32    4 43 5 3t 433 5 435 34 532 45 325 342 532 464 543yh t5y243hebtrt rgwbtr hwergegb gr tg e rg e g weqg wrs afas  afager hegae ',20,2000))