d = {}
while True:
    a = input()
    if(a==""): break
    a,b = a.split()
    d[b] = a

while True:
    try:
        a = input()
        if(not a in d):
            print("eh")
        else:
            print(d[a])
    except:
        break

