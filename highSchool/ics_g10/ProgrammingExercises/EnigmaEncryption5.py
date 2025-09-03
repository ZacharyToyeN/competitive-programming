keyboard = "ABCDEF"

rotorLabel = "ABCDEF"
rotor = "CDFEBA"

reflectorLabel = "ABCDEF"
reflector = "DFEACB"

letter = ""
position = -1

letter = input("Letter ")

position = int(keyboard.index(letter))
letter = rotor[position]

position = int(rotorLabel.index(letter))
letter = reflector[position]

position = int(reflectorLabel.index(letter))
letter = rotorLabel[position]

position = int(rotor.index(letter))
letter = keyboard[position]

print(position,letter)