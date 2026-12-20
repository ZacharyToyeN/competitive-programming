# https://open.kattis.com/problems/parsinghex
# I'm silly

import sys
all_data = sys.stdin.read().split('\n')
# all_data = ["uyzrr0x5206aBCtrrwm0Xa8aD4poqwqr",
# "pqovx0x6d3e6-+ 230xB6fcgmmm","0x3967296i2jgfdga0x951"]
for line in all_data:
    h = ""
    r = False
    for i in range(1,len(line)):
        if r:
            if(('0' <= line[i] and line[i] <= '9') or (line[i].lower() >= 'a' and line[i].lower() <= 'f')) and len(h) < 10:
                h += line[i]
            else:
                if(h): 
                    print(h, int(h, 16))
                    r = False
                    h=""
        if(line[i-1:i+1].lower()=="0x"):
            r = True
            h=line[i-1:i+1]
    if(h): 
        print(h, int(h, 16))
    r = False
    h = ""
