# All of the cards and moves that the player and enemies can use
from darkestStSFunctions import *
from darkestStSClasses import *
class Card:
    def __init__(self):
        self.block = 0
        self.block_type = [] # What kind of block
        self.damage = 0
        self.damage_type = [] # First, (ranged or melee) Second, (normal or arts)
        self.critical_chance = 0 # Chance to deal a critial hit
        self.critical_multiplier = 0 # Damage increase if a critial hit is dealt
        self.heal = 0 # Amount healed
        self.over_crit_rate = 0 # Over crit
        self.over_critical_multiplier = 0 # over crit multiplier
        self.draw = 0 # Amount of cards drawn when played
        self.add_to_hand = [] # When played add these cards to your hand
        self.discard_to_deck = False # Put the cards from the discard pile into the deck
        self.effects = []
        self.targeting = False
        self.target = [[False,False,False,False], 0, False] # First item is the squares it can hit, then targets, then does it require targetting ('first means hits the first enemy')
        self.targetable = [True,True,True,True] # Where you can hit with the card
        self.use_from = [True,True,True,True] # Where you can use the card from (like darkest dungeon)
        self.card_type = [] # Attack, defense, support(deck manipulation), buff/debuff
        self.mana_cost = 0

        self.single_use = False # Remove the card from the game afterits used

        self.name = '' # Card's title name
        self.display_name = ''
        self.info = '' # Card's short info that is written on the card
        self.info_long = '' # Long info, displayed with info command
        self.rarity = 'common'
        self.attrs = [] # eg. Card type eg(Crossbow) for cards that buff crossbow type cards

        pass
    # Wrapper function for use, and discard
    def use_card(self):
        pass

    def use(self, *args): # Effects that happen when the card is used
        pass

    def discard(self): # Takes in the PlayerDeck objects and move the card from hand to discard/perma_discard or just removes it from existance
        pass

    def round_start_effects(self): # What happens at the start of the round, if the card is in hand
        pass




# Player cards start here
class BladeDance(Card):
    def __init__(self):
        super().__init__()
        self.damage = 10
        self.damage_type = ['melee','normal']
        self.critical_chance = 5
        self.critical_multiplier = 50
        self.mana_cost = 2

        self.name = 'Blade Dance' # Card's title name
        self.display_name = 'Blade Dance'
        self.info = f'Slash all enemies dealing, {self.damage} damage' # Card's short info that is written on the card
        self.info_long = f'Blade Dance hits all visible enemies dealing high pyhsical damage once.' # Long info, displayed with info command
        self.rarity = 'uncommon'


    # Wrapper function for use, and discard
    def use_card(self, user, friendlies, enemies, deck_obj, card_number):
        self.use(user,enemies,deck_obj)
        self.discard(deck_obj, card_number)
        pass

    def use(self, user, targets, deck_obj = None): # Effects that happen when the card is used
        # All enemies take all damage
        if deck_obj: # Enemies don't have a mana pool
            if not (user.current_mana >= self.mana_cost):
                return False # You don't have enough mana to cast the spell
            user.current_mana -= self.mana_cost # Remove the mana that was used

        for target in targets:
            tot_damage = dmg_calculation(target, self.damage, self.damage_type[1])
            crit = does_crit(self.critical_chance + user.critical_chance)
            if crit == True: # If it does a critial hit then deal crit damage
                tot_damage = tot_damage * ((100 + self.critical_multiplier + user.critical_multiplier) / 100)
            target.take_damage(tot_damage, self.damage)
        pass

    def discard(self, deck_obj, card_number): # Takes in the PlayerDeck objects and move the card from hand to discard/perma_discard or just removes it from existance
        deck_obj.play_card(card_number)
        pass

    def round_start_effects(self): # What happens at the start of the round, if the card is in hand
        pass






# Summon Exlucsive skills
class TurretFire(Card): # for Basic Turret
    def __init__(self):
        super().__init__()
        self.damage = 4
        self.damage_type = ['ranged', 'normal']
        self.critical_chance = 1
        self.critical_multiplier = 50
        self.effects = []
        self.target = [[True,True,True,True], 1, 'first'] # First item is the squares it can hit, then targets, then does it require targetting ('first means hits the first enemy')
        self.card_type = ['attack']
        self.name = 'Turret Fire'
        self.info = f'This turret has a gun, deal {self.damage} damage to the first enemy'

    def use(self, targets): # targets is the array of targets (eg. the enemies array)
        target = None
        for count, entity in enumerate(targets):
            if entity:
                target = count # Finds a target, based on first enemy
                break

        targets[target].take_damage(self.damage, self.damage) # Makes the target run the take_damage formula







# Enemies skills start here

class Slash(Card):
    def __init__(self):
        super().__init__()
        self.damage = 4
        self.damage_type = ['melee', 'normal']
        self.critical_chance = 1
        self.critical_multiplier = 50
        self.target = [[True,True,True,True], 1, True] # First item is the squares it can hit, then targets, then does it require targetting
        self.card_type = ['attack']

        self.name = 'Slash'
        self.info = f'A basic attack using a sword, {self.damage} damage'

    def use(self, user, friendlies, targets, target):
        tot_damage = dmg_calculation(targets[target], self.damage, self.damage_type[1])
        crit = does_crit(self.critical_chance + user.critical_chance)
        if crit == True: # If it does a critial hit then deal crit damage
            tot_damage = tot_damage * ((100 + self.critical_multiplier + user.critical_multiplier) / 100)
        targets[target].take_damage(tot_damage, self.damage)




class Block(Card):
    def __init__(self):
        super().__init__()
        self.block = 4
        self.block_type = ['normal']
        self.target = [[True, True, True, True], 'self', False] # First item is the squares it can hit, then targets, then does it require targetting  (self means targets self)
        self.card_type = ['defense']

        self.name = 'Block'
        self.info = f'Deflect attacks using a shield, gain {self.block} block'

    def use(self, user, friendlies = None, targets = None, target = None):
        user.block += self.block