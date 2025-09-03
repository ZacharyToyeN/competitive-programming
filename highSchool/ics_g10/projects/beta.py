# still not sure when i need __init__ and self. or not
import random
from pprint import pprint

# Stolen code, it's bad code though Let's input be taken, makes the whole thing work
def get_input():
    command = input(": ").split()
    # if the command is blank it doesn't crash
    if len(command) == 0:
        print("You didn't enter anything")
        return
    verb_word = command[0]
    # If the command is exit, stop the program
    if verb_word.lower() == 'exit':
        exit("Exiting. . .")
    elif verb_word in verb_dict:
        verb = verb_dict[verb_word]
    else:
        print("Unknown Command {}".format(verb_word))
        return
    # my code, if the command is say let it say the whole message
    if len(command) >= 2:
        sayString = ''
        noun_word = command[1]
        if verb == say:
            for word in range(len(command) - 1):
                sayString = sayString + command[word + 1] + " "
            print(verb(sayString[:len(sayString) - 1]).strip())
        elif verb == examine and noun_word == 'self':
            print("Failure, Disappointment, disgrace")
        else:
            print(verb(noun_word))
    else:
        print(verb("nothing"))


# The player
class player:
    name = "Player"
    desc = "Failure, Disappointment, disgrace"
    maxHealth = 10
    health = 10
    magicPower = 100
    armourClass = 13
    position = 0


# You inventory
class inventory:
    sword = 1
    shotgun = 0
    shotgunShells = 10
    apple = 0
    gold = 0


# Let's game objects be created with a name, description and objects
class GameObject:
    class_name = ""
    desc = ""
    objects = {}
    maxHealth = ""
    health = ""
    atkBonus = ""
    maxDamage = ""

    def __init__(self, name, definer):
        self.name = name
        self.definer = definer
        GameObject.objects[self.definer] = self

    def get_desc(self):
        return self.class_name + "\n" + self.desc


# Let goblins be created
class Goblin(GameObject):
    def __init__(self, name, definer):
        self.class_name = "goblin"
        self.maxHealth = 3
        self.health = 3
        self._desc = "Despite having unappealing looks, goblins are beings\nhaving human characteristics. It has big ears and a nose,\nwith filthy, yellow, crooked teeth."
        self.atkBonus = 0
        self.maxDamage = 1
        super().__init__(name, definer)

        if self.health == 2:
            if random.randint(1, 20) > player.armourClass:
                player.health -= 1
                print("The goblin hits you for 1 damage")
            else:
                print("The goblin misses you")

    @property
    def desc(self):
        if self.health >= 3:
            return self._desc
        elif self.health == 2:
            health_line = "It has a wound on its knee."
        elif self.health == 1:
            health_line = "Its left arm has been cut off!"
        elif self.health <= 0:
            health_line = "It is dead."
        return self._desc + "\n" + health_line

    @desc.setter
    def desc(self, value):
        self._desc = value


# Lets trolls be created
class Troll(GameObject):
    def __init__(self, name, definer):
        self.class_name = "troll"
        self.maxHealth = 60
        self.health = 60
        self._desc = "It's a troll are you blind?"
        self.atkBonus = 0
        self.maxDamage = 1
        super().__init__(name, definer)

    @property
    def desc(self):
        if self.health >= 60:
            return self._desc
        elif 60 > self.health >= 45:
            health_line = "It has a wound on its knee."
        elif 45 > self.health >= 30:
            health_line = "Its left arm is gone!"
        elif 30 > self.health >= 15:
            health_line = "It's heavily wounded."
        elif self.health <= 0:
            health_line = "It is dead."
        return self._desc + "\n" + health_line

    @desc.setter
    def desc(self, value):
        self._desc = value


# Function to check if the goblin was hit, then let it parry
# Currently MAKES all enemies try to parry always


def valueChecker(creature, check):
    if creature in checking:
        print("working")
        creature = checking[creature]
        if check != creature:
            pass  # Stuff to do if the var hasn't changed
        if check == creature:
            # Stuff to do if the var has changed
            hitCheck(creature)
            check -= 1  # changes the check var
    else:
        print("Not working")

# This checks the creatures health against its past health, if it's health has changed then let it attack
class checks:
    creatureHealthCheck = 3
    def hitCheck(noun, check):
        if noun in GameObject.objects:
            creature = GameObject.objects[noun]
            print(creature.health < check, f"creature health is {creature.health}, check value is {check}")
            #move hit check in here
            if check > creature.health:
                if random.randint(1, 20) + creature.atkBonus > player.armourClass:
                    damage = random.randint(1, creature.maxDamage)
                    player.health -= damage
                    print(creature.name, "the", creature.class_name, "parrys and then hits you for", damage, "damage")
                else:
                    print(creature.name, "The", creature.class_name, "misses you")

                # Doesn't change. . . if only i could get this to work
                check = creature.health - 1
            else:
                print("no parry")
            if creature.health <= 0:
                print('You killed the', creature.name)
                GameObject.objects.pop(creature)
                return "L + ratio"
        else:
            print(f'There is no {noun} in GameObject.objects')
            return f'There is no {noun} in GameObject.objects'


def playercheck():
    if player.health <= 1:
        print("You died.")
        exit("You died lmao idiot")


# Stolen code, but like I made it better
def hit(noun):
    hitDamage = 1
    if noun in GameObject.objects:
        thing = GameObject.objects[noun]
        thing.health = thing.health - hitDamage
        if thing.health <= 0:
            msg = "You killed the {}!".format(thing.class_name)
        else:
            msg = "You hit the {} named {}".format(thing.class_name, thing.name)
    else:
        msg = "There is no {} here.".format(noun)
    return msg


# Let's you shoot
def shoot(noun):
    if inventory.shotgun >= 1:
        if inventory.shotgunShells >= 1:
            inventory.shotgunShells -= 1
            shootDamage = 3
            if noun in GameObject.objects:
                thing = GameObject.objects[noun]
                thing.health = thing.health - shootDamage
                if thing.health <= 0:
                    msg = "You killed the {}".format(thing.class_name)
                else:
                    msg = "You shot the {}".format(thing.class_name)
            else:
                msg = "There is no {} here to shoot.".format(noun)
        else:
            msg = "You don't have any shotgun shells."
    else:
        msg = "You don't have a gun to shoot."
    return msg


def say(noun):
    return 'You said "{}"'.format(noun)


def examine(noun):
    if noun in GameObject.objects:
        return GameObject.objects[noun].get_desc()
    elif noun in view:
        return "You see a {} on the ground".format(noun)
    else:
        return "There is no {} here.".format(noun)


def pickup(noun):
    if noun in view:
        # removed from what you can see
        view.remove(noun)
        # Adds it to inventory
        thing = getattr(inventory, noun)
        setattr(inventory, noun, thing+1)
        return 'You picked up a {}'.format(noun)
    else:
        return "there is no {} to pick up.".format(noun)


def move(amount):
    try:
        amount = round(float(amount))
        player.position += amount
        if amount == 1:
            return "You moved {} meter right".format(amount)
        elif amount == -1:
            return "You moved {} meter left".format(amount * -1)
        elif amount > 0:
            return "You moved {} meters right".format(amount)
        else:
            return "You moved {} meters left".format(amount * -1)
    except:
        return "That's not a number"


def checkInventory(notNeeded):
    attrs = vars(inventory)
    print(', '.join("%s: %s" % item for item in attrs.items()))
    print(inventory)
    pprint(inventory)


def lookAround(notNeeded):
    see = ''
    for thing in view:
        see = see + ' You see a ' + thing + "."
    for thing in GameObject.objects:
        see = see + ' You see a ' + thing + "."
    return see[1:]

def lookAtMap(notNeeded):
    printMap = '_ _😀_ _ _ _ _ _ _ _'
    for objects in GameObject.objects:
        printMap = printMap + '😡_'
    return printMap
    


verb_dict = {
    "say": say,
    "examine": examine,
    "hit": hit,
    "shoot": shoot,
    "pickup": pickup,
    "move": move,
    "inventory": checkInventory,
    "look": lookAround,
    "map": lookAtMap,
    "exit": exit,

}

# For hit checker
checking = {

}
# Enemies

goblinA = Goblin("goblinA", "goblinA")
checking[goblinA.name] = goblinA.health
goblinAHealthCheck = 3#goblinA.health

goblinB = Goblin("Gobbly", "Gobbly")
checking[goblinB.name] = goblinB.health
goblinBHealthCheck = 3#goblinB.health

trollA = Troll("trollA", "trollA")
checking[trollA.name] = trollA.health

trollB = Troll("Raymond", "troll")
checking[trollB.name] = trollB.health

# What you can see and pickup
view = ['shotgun', 'apple', 'map', 'gold']
# Start up, and explain
print("Commands\n====================\nSay\nExamine\nHit\nShoot\nMove\nInventory\nLook\nExit")

# Always running get_input function
while True:
    playercheck()
    get_input()
    # Checks if goblin is alive
    checks.hitCheck('goblinA', goblinAHealthCheck)
    #if trollA.health > 0:
    #    hitCheck('trollA')
