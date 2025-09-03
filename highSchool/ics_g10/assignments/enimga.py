keyboard       = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 .?,!$"
label1         = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 .?,!$"
rotor1         = "IAFSJNCYTOHBQDLVKEUZWPRGXM8470539126$,! .?"
reflectorLabel = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 .?,!$"
reflector      = "KQEFCDLUOYAGRPINBMXVHTZSJW7381549026?! $.,"

# Getting the starting setting from the user and rotating the rotor and label to the correct setting
setting = input("Setting: ")
position = label1.find(setting)
label1 = label1[position:] + label1[0:position]
rotor1 = rotor1[position:] + rotor1[0:position]

message = input("Message: ").upper()
counter = 0
while counter < len(message):
    letter = message[counter]

    # Find letter in keyboard and encrypt through rotor1
    position = keyboard.find(letter)
    letter = rotor1[position]

    # Find letter in the label1 and encrypt through reflector
    position = label1.find(letter)
    letter = reflector[position]

    # Find letter in reflectorLabel and encrypt through label1 on the way back
    position = reflectorLabel.find(letter)
    letter = label1[position]

    # Find letter in rotor1 and encrypt through keyboard on the way back
    position = rotor1.find(letter)
    letter = keyboard[position]

    print(letter, end="")

    label1 = label1[1:] + label1[0:1]
    rotor1 = rotor1[1:] + rotor1[0:1]


    counter += 1
print("\n")

"""
# Old code
position = keyboard.find(letter)
letter = rotor1[position:position+1]

position = reflectorLabel.find(letter)
letter = reflector[position:position+1]

position = reflectorLabel.find(letter)
letter = rotor1[position:position + 1]


print(letter)
"""