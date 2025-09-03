# All the classes of the players and enemies
#

import random
from termcolor import colored
from darkestStSCards import *


# Eating memory is what I do
#             - class Player (and this whole file)

class Player: # Could refactor to make this a sub class of entity
    def __init__(self, name, max_hp, block, crit_chance, crit_mult, eva, acc, spd, defense, res, max_mana):
        self.name = name

        self.max_hp = max_hp # The player's max hit points
        self.current_hp = max_hp # The player's current hit points
        self.base_max_hp = max_hp # The player's BASE max hp (yes I'm ripping off GI "oNlY aFfEcTs bAsE aTk *cough*")

        self.all_block = block
        self.normal_block = 0
        self.arts_block = 0
        self.total_block = block

        self.critical_chance = crit_chance # The chance of landing a critical hit / healing
        self.base_critical_chance = crit_chance
        self.critical_multiplier = crit_mult # The multiplier when landing a critical hit / healing
        self.base_critical_multiplier = crit_mult

        self.evasion = eva # The player's base evasion # dodging attacks
        self.base_evasion = eva
        self.accuracy = acc # The player's base accuracy # Chance to hit
        self.base_accuracy = acc


        self.initiative = spd # How fast the player is. Determines who goes first in combat
        self.base_initiative = spd

        self.defense = defense
        self.base_defense = defense
        self.resistance = res
        self.base_resistance = res


        self.effects = [] # Status effects that the player has each element is ['effect', int(duration)]
        self.immunities = [] # Status effects that the player is immune to
        self.effect_switch_base = { # from text to val
            'max_hp': self.base_max_hp,
            'critical_chance': self.base_critical_chance,
            'critical_multiplier': self.base_critical_multiplier,
            'evasion': self.base_evasion,
            'accuracy': self.base_accuracy,
            'initiative': self.base_initiative,
            'defense': self.base_defense,
            'resistance': self.base_resistance,
        }
        self.effect_switch = {
            'max_hp': self.max_hp,
            'critical_chance': self.critical_chance,
            'critical_multiplier': self.critical_multiplier,
            'evasion': self.evasion,
            'accuracy': self.accuracy,
            'initiative': self.initiative,
            'defense': self.defense,
            'resistance': self.resistance,
        }

        # The players mana pool, they use mana to cast cards and use abilities
        # Mana stuff
        self.max_mana = max_mana
        self.current_mana = max_mana
        self.max_dark_mana = 0
        self.current_dark_mana = 0



    def lose_mana(self, amount):
        self.current -= amount

    def gain_mana(self,amount): # Gain mana but don't go over the cap
        self.current +=  amount
        if self.current > self.max_mana:
            self.current = self.max_mana

    def gain_mana_uncapped(self, amount):
        self.current += amount

    def mana(self):
        return self.current

    # End of mana stuff


    def printer(self):
        head = '  o /'
        body = '/ |  '
        legs = ' / \ '
        return [head, body, legs]

    def take_damage(self, amount, type):
        self.current_hp -= amount
        if self.current_hp <= 0:
            print("Your hp has dropped below 0")
        pass

    # Effects should be [[EFFECT NAME, DURATION,[[EFFECT 1, LEVEL], [EFFECT 2, LEVEL]],[[EFFECT 3, LEVEL]] ], . ..     ]
    # Effect name is the name of the efffect
    # Duration is how long is lasts for
    # Effect is what stat it affects
    # Level is how much it affects said stat
    # Mod is + or *, for multiplier or flat
    # E is 1 effect
    # effects[E][0] = name
    # effects[E][1] = duration
    # effects[E][2][0. . . N][0] = stat effected, [1] = amount, These are multiplicative
    # effects[E][3][0 . . .N][0] = stat effected, [1] = amount, These are additive
    # This is because if multiplicative was put randomly or after additive, then additive bonuses would be op
    def effect_duration_down(self) -> None:
        for effect in range(len(self.effects)):
            self.effects[effect][1] -= 1
            self.recalc_stats() # This does the poping
            # if self.effects[effect][1] <= 0:
            #     self.effects.pop(effect) # Duration is over so remove it

    def recalc_stats(self) -> None:
        for effect in range(len(self.effects)):
            effect_name = self.effects[effect][0] # unused but good to know
            effect_duration = self.effects[effect][1]
            if effect_duration <= 0:
                self.effects.pop(effect) # Duration is over so remove it
            for multiplier_buff in range(len(self.effects[effect][2])):
                affected = self.effects[effect][2][multiplier_buff][0].lower()
                amount = self.effects[effect][2][multiplier_buff][1]
                setattr(self, affected, self.effect_switch[affected] + (self.effect_switch_base[affected] * (amount - 1))) # effect_switch is a dict, multiplied is added to base
            for additive_buff in range(len(self.effects[effect][3])):
                affected = self.effects[effect][3][additive_buff][0].lower()
                amount = self.effects[effect][3][additive_buff][1]
                print(affected,self.effects[effect][3][additive_buff])
                setattr(self, affected, self.effect_switch[affected] + amount) # effect_switch is a dict


# Untested
class PlayerDeck:
    def __init__(self,*agrs):
        self.deck = [i for i in agrs]
        if self.deck: random.shuffle(self.deck) # Shuffles the deck
        self.hand = [] # Current Hand
        self.discard_pile = [] # Discard pile
        self.permanent_discard = [] # Exile in magic terms

    def play_card(self, number): # Moves a card from hand to discard_pile, input is the number (place in hand)
        if number in range(len(self.hand)):
            card = self.hand[number]
            self.hand.pop(number)
            self.discard_pile.append(card)

    def play_card_perma_discard(self, number): # Moves a card from hand to permanet_discard
        if number in range(len(self.hand)):
            card = self.hand[number]
            self.hand.pop(number)
            self.permanent_discard.append(card)

    def remove_card(self, number): # Just removes the card
        self.hand.pop(number)

    def draw(self, amount): # Draw cards for amount
        for i in range(amount):
            if not self.deck:
                if not self.discard_pile:
                    return # No cards in deck, none in discard_pile, there is nothing to draw
                self.deck.extend(self.discard_pile) # Makes the draw pile the discard_pile
                random.shuffle(self.deck) # Shuffle
                self.discard_pile = []
            self.hand.append(self.deck[0]) # adds the first element of the deck to the hand
            self.deck.pop(0) # Removes the first elemnt of the deck

    def shuffle(self):
        if self.deck:
            random.shuffle(self.deck)

    def move_discard_to_deck(self):
        self.deck.extend(self.discard_pile) # Makes the draw pile the discard_pile
        random.shuffle(self.deck) # Shuffle
        self.discard_pile = [] # Empty the discard pile



class Inventory:
    def __init__(self):
        self.inventory = []
        self.weapons = [] # Weapons add cards to the deck.
        self.abilities = [] # Abilities aren't card but can be used with mana to do special effects. Eg.(draw 2, deal x damage to x enemies)
        self.max_size = 10
        self.full = False

    def change_size(self,size):
        self.max_size = size
        if self.max_size > len(self.inventory):
            print("Error: Inventory overfull, please fix! (Force player to drop items until not full.)")











# All attributes that all entities should have
class Entity():
    def __init__(self):
        self.name = ''

        self.max_hp = 0 # The player's max hit points
        self.current_hp = 0 # The player's current hit points
        self.base_max_hp = 0 # The player's BASE max hp (yes I'm ripping off GI "oNlY aFfEcTs bAsE aTk *cough*")

        self.all_block = 0
        self.normal_block = 0
        self.arts_block = 0
        self.total_block = 0

        self.critical_chance = 0 # The chance of landing a critical hit / healing
        self.base_critical_chance = 0
        self.critical_multiplier = 0 # The multiplier when landing a critical hit / healing
        self.base_critical_multiplier = 0

        self.evasion = 0 # The player's base evasion # dodging attacks
        self.base_evasion = 0
        self.accuracy = 0 # The player's base accuracy # Chance to hit
        self.base_accuracy = 0

        self.initiative = 0 # How fast the player is. Determines who goes first in combat
        self.base_initiative = 0

        self.defense = 0
        self.base_defense = 0
        self.resistance = 0
        self.base_resistance = 0

        self.effects = [] # Status effects that the player has each element is ['effect', int(duration)]
        self.immunities = [] # Status effects that the player is immune to
        self.effect_switch_base = { # from text to val
            'max_hp': self.base_max_hp,
            'critical_chance': self.base_critical_chance,
            'critical_multiplier': self.base_critical_multiplier,
            'evasion': self.base_evasion,
            'accuracy': self.base_accuracy,
            'initiative': self.base_initiative,
            'defense': self.base_defense,
            'resistance': self.base_resistance,
        }
        self.effect_switch = {
            'max_hp': self.max_hp,
            'critical_chance': self.critical_chance,
            'critical_multiplier': self.critical_multiplier,
            'evasion': self.evasion,
            'accuracy': self.accuracy,
            'initiative': self.initiative,
            'defense': self.defense,
            'resistance': self.resistance,
        }


    def effect_duration_down(self) -> None:
        for effect in range(len(self.effects)):
            self.effects[effect][1] -= 1
            self.recalc_stats() # This does the poping
            # if self.effects[effect][1] <= 0:
            #     self.effects.pop(effect) # Duration is over so remove it

    def recalc_stats(self) -> None:
        for effect in range(len(self.effects)):
            effect_name = self.effects[effect][0] # unused but good to know
            effect_duration = self.effects[effect][1]
            if effect_duration <= 0:
                self.effects.pop(effect) # Duration is over so remove it
            for multiplier_buff in range(len(self.effects[effect][2])):
                affected = self.effects[effect][2][multiplier_buff][0].lower()
                amount = self.effects[effect][2][multiplier_buff][1]
                setattr(self, affected, self.effect_switch[affected] + (self.effect_switch_base[affected] * (amount - 1))) # effect_switch is a dict, multiplied is added to base
            for additive_buff in range(len(self.effects[effect][3])):
                affected = self.effects[effect][3][additive_buff][0].lower()
                amount = self.effects[effect][3][additive_buff][1]
                print(affected,self.effects[effect][3][additive_buff])
                setattr(self, affected, self.effect_switch[affected] + amount) # effect_switch is a dict


    def printer(self):
        pass


    def take_damage(self, amount, dmg_type, def_ingore=0, res_ingore=0):
        if dmg_type == 'normal':
            if self.defense - def_ingore > 0:
                amount -= (self.defense - def_ingore)
        if dmg_type == 'arts':
            if self.resistance - res_ingore > 0:
                amount *= ((100 - (self.resistance - res_ingore)) / 100) # Percentage
        self.current_hp -= amount
        if self.current_hp >= 0:
            print(f"{self.name} hp has dropped below 0")
        pass


    def take_turn(self):
        pass





# Summons starting here
class BasicTurret(Entity):
    def __init__(self, max_hp_multiplier = 1, base_crit_chance = 0, base_crit_mult = 0, evasion_multiplier = 1, accuracy_multiplier = 1, spd_multi = 1, skillset_addition = None, rotation = None,  effects = [], immunities = []):
        self.max_hp = 10 * max_hp_multiplier # Max hit points
        self.current_hp = self.max_hp # Current hit points
        self.base_critical_chance = base_crit_chance # The chance of landing a critical hit / healing
        self.base_critical_multiplier = base_crit_mult # The multiplier when landing a critical hit / healing
        self.evasion = 0 * evasion_multiplier # Chance to dodge a attack
        self.accuracy = 75 * accuracy_multiplier # Chance of hitting with a attack
        self.initiative = 2 * spd_multi # How fast the enemy is. Determines who goes first in combat
        self.effects = effects # Status Effects the enemy has (eg. posion 4, strength, vulnerability)
        self.immunities = immunities # Status effects it's immune to
        self.skillset = [TurretFire()] if not skillset_addition else [TurretFire()].extend(skillset_addition) # The different skills that the enemy can use
        self.rotation = [0] if not rotation else rotation # What rotation does the enemy use? AI
        self.rotation_place = 0 if rotation else None # Where the enemy is in it's rotation
        self.name = 'turret'

    def printer(self): # 10 chars per row max
        head = colored(' |_=___', 'red')
        body =         ' /|)   '
        legs =         ' | \ '
        return [head, body, legs]
    def take_turn(self, friendlies, enemies):
        self.rotation[self.rotation_place].use(enemies) # Use the card
        self.rotation_place += 1 # Rotate
        if self.rotation_place >= len(self.rotation): # Rotate
            self.rotation_place = 0




class Gunner(Entity):
    def __init__(self):
        super().__init__()
        self.name = 'Bob'

    def printer(self):
        head = ''
        body = ''
        legs = '( -_•)╦̵̵̿╤─'
        return [head, body, legs]

    def take_damage(self, amount, type):
        self.current_hp -= amount
        if self.current_hp <= 0:
            print("Bob's hp has dropped below 0")
        pass






# Enemies are below here!
class Enemies(Entity): # All things that enemies will have
    def __init__(self):
        super().__init__()
        self.skillset = [] # The different skills that the enemy can use
        self.rotation = [] # What rotation does the enemy use? AI
        self.rotation_place = 0 # Where the enemy is in the rotation

    def printer(self): # Prints what the enemies looks like
        pass

    def enemy_turn(self):
        # Use the skill
        #   - Attacks (the player)
        #   - Buffs (self)
        #   - Defense (blocks)
        #   - Debuffs
        # Then rotate
        if self.rotation_place == len(self.rotation):
            self.rotation_place = 0
        else:
            self.rotation_place += 1



class Soldier(Enemies):
    def __init__(self, max_hp_multiplier = 1, base_crit_chance = 0, base_crit_mult = 0, evasion_multiplier = 1, accuracy_multiplier = 1, spd_multi = 1, skillset_addition = None, rotation = [0,0,1],  effects = [], immunities = []):
        super().__init__()
        self.max_hp = 15 * max_hp_multiplier # Max hit points
        self.current_hp = self.max_hp # Current hit points
        self.critical_chance = base_crit_chance # The chance of landing a critical hit / healing
        self.critical_multiplier = base_crit_mult # The multiplier when landing a critical hit / healing
        self.evasion = 0 * evasion_multiplier # Chance to dodge a attack
        self.accuracy = 75 * accuracy_multiplier # Chance of hitting with a attack
        self.initiative = 5 * spd_multi # How fast the enemy is. Determines who goes first in combat
        self.effects = effects # Status Effects the enemy has (eg. posion 4, strength, vulnerability)
        self.immunities = immunities # Status effects it's immune to
        self.skillset = [Slash(), Block()] if not skillset_addition else [Slash(), Block()].extend(skillset_addition) # The different skills that the enemy can use
        self.rotation = [0, 0, 1] if not rotation else rotation # What rotation does the enemy use? AI
        self.rotation_place = 0 if rotation else None # Where the enemy is in it's rotation
        self.name = 'Solider'

    def printer(self):
        head = '  o  '
        body = '/ █ \ ' # String literal or something
        legs = ' / \ '
        return [head, body, legs]

    def take_turn(self, friendlies, targets):
        print(self.rotation)
        skill_to_use = self.skillset[self.rotation[self.rotation_place]]
        target = choose_rand_target(targets)
        # User, friendlies, enemies, target
        skill_to_use.use(self, friendlies, targets, target)
        self.rotation_place += 1 # Rotate
        if self.rotation_place >= len(self.rotation): # Rotate
            self.rotation_place = 0


if __name__ =='__main__':
    bob = Player('bob', 20, 0, 0, 0, 5, 5, 5, 0, 0, 5)
    bob.effects = []
    bob.effects = [['revlation', 3, [['max_hp', 0.5],['evasion', 23]], [['evasion', 235]] ]]
    print(bob.max_hp)
    bob.recalc_stats()
    print(bob.max_hp)
