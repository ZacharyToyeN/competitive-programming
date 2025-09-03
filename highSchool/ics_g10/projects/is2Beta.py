import random
hope = 6

hp = 3
def getStuff():
    global hope
    output = ''
    vouchers = []
    classes = ["Caster", "Defender", "Guard", "Medic", "Sniper", "Specialist", "Supporter", "Vanguard"]
    hopeAmount = random.randint(1,3)
    hope += hopeAmount
    output = output + str(hopeAmount) + ' Hope'
    voucherAmount = random.randint(0,2)
    for vouchers in range(voucherAmount):
        voucher = classes[random.randint(0,7)]
        output = output + '\n' + voucher + ' voucher'
    print(f"\n\n\n\n{output}\nYou have {hope} left.\n")

def getInput():
    global hp, hope
    nothing = input("")
    hpLost = int(input("Mission accomplished! \nHp lost "))
    hp = hp - hpLost
    if hp <= 0:
        print("===========\nSignal Lost\n===========")
        exit()
    hopeSpent = int(input(f"Hope spent? "))
    if hopeSpent > 0:
        hope -= hopeSpent
        print(f"You have {hope} left")
    getStuff()

while True:
    getInput()