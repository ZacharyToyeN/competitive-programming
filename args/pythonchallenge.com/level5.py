# http://www.pythonchallenge.com/pc/def/peak.html
# Need to use pickling to get the answer
# WTF is pickle?
import pickle
# level5.txt Found at http://www.pythonchallenge.com/pc/def/banner.p
# with open('/workspaces/104638755/args/pythonchallenge.com/level5.txt', "r") as f:
#     lines = [line.rstrip() for line in f]
"""loser = ["You're mom", "dad", "phone"]
loser = pickle.dumps(loser)
print(loser)
print(pickle.loads(loser))
#print(lines)
print(str(pickle.dumps("adfdfa")))
total_lines = ''
for line in lines:
    total_lines += line
bytes_type = str.encode(total_lines)
#print(bytes_type)"""
f = open('/workspaces/104638755/args/pythonchallenge.com/level5.txt', "rb")
my_unpickle = pickle.load(f)
longstr = ''
for i in my_unpickle:
    for j in i:
        longstr += j[0]*j[1]
counter = 0
for i in longstr:
    print(i,end="")
    counter += 1
    if counter == 95:
        print()
        counter = 0
#print(my_unpickle)
# It's ascii art using spaces and hashtags -> channel