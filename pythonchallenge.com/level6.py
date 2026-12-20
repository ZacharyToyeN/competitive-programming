# http://www.pythonchallenge.com/pc/def/channel.html
# Use zip function. . . but it needs 2 itertators ?
# Nope change it to a zip file http://www.pythonchallenge.com/pc/def/channel.html which downloads a zip files with a linked list of files. . .
# start at 90052
'''
import re

current_nothing = 90052
while True:
    cur_file = '/workspaces/104638755/args/pythonchallenge.com/level6_channel/' + str(current_nothing) + '.txt'
    with open (cur_file) as f:
        data = f.readlines()[0].split()
    print(data, current_nothing)
    if data[0] != 'Next' and data[1] != 'nothing': # Not perfect but stfu
        print("ANSWER: " + ' '.join(data))
        break
    current_nothing = data[-1]

# Collect the comments. . .
'''

import zipfile
import re

current_nothing = 90052
archive = zipfile.ZipFile('/workspaces/104638755/args/pythonchallenge.com/level6_channel.zip', 'r')
answer = []
while True:
    cur_file = '/workspaces/104638755/args/pythonchallenge.com/level6_channel/' + str(current_nothing) + '.txt'
    with open (cur_file) as f:
        data = f.readlines()[0].split()
    answer.append(archive.getinfo(str(current_nothing) + '.txt').comment.decode("utf-8"))
    if data[0] != 'Next' and data[1] != 'nothing': # Not perfect but stfu
        print("ANSWER: " + ' '.join(data))
        break
    current_nothing = data[-1]
for char in answer:
    print(char,end='')
# Answer = hockey
#http://www.pythonchallenge.com/pc/def/hockey.html
# it's in the air. . . -> oxygen



