import sys
input = sys.stdin.readline

N = int(input())
fireLine = input()[:-1]

my_ammo = op_ammo = 0
my_score = op_score = 0
for action in fireLine:
    if action == "B": # Reload when they block
        print("R",end='')
        my_ammo += 1
    if action == "R":
        op_ammo += 1
        if my_ammo == 0: # No ammo? reload
            print("R",end='')
            my_ammo += 1
        else: # Ammo? FIREEEE
            print("F",end='')
            my_ammo -= 1
            my_score += 1
    if action == "F": # I block to not lose score

        if op_ammo == 0: # They have no ammo
            if my_ammo == 0: # No ammo? reload
                print("R",end='')
                my_ammo += 1
            else: # Ammo? FIREEEE
                print("F",end='')
                my_ammo -= 1
                my_score += 1
        else:
            op_ammo -= 1
print()
print(my_score)