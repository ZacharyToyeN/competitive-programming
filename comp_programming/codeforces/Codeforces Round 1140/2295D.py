#  OMG ITS NOT GEOMETERY
# only pass over on going back and forth cause next step len > all prev steps
# reading is hard 
import math
for _ in range(int(input())):
    n = int(input())
    s = input()
    d = {'U':'D', 'D':'U','R':'L','L':'R'}
    t=0
    pm = 0
    hr = True
    for i in range(0,n):
        # print(pm,"pm")
        if i and d[s[i]]==s[i-1]:
            # print("adding",pm)
            t+= pm
            pm += 1
        else:
            if(hr):
                if(s[i] == 'D' or s[i] == 'U'):
                    pm = 1
                    hr = False
                else:
                    pm += 1

            elif(not hr):
                if (s[i] == 'L' or s[i] == 'R'):
                    pm = 1
                    hr = True
                else: 
                    pm+=1

    print(int(t))

'''
1
5
LLRRL

'''