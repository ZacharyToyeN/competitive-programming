# Testing
N = int(input())
for i in range(N):
    word = input()
    if len(word) <= 10:
        print(word)
    else:
        print(word[0] + str(len(word) - 2) + word[-1])
""" 
word
localization
internationalization
pneumonoultramicroscopicsilicovolcanoconiosis

"""
# dic = {'AH': 11, 'AG': 11}
# hand = dic
# hand = [[{'AH': 11}, {'AG': 11}]]
# if hand[0][1] == hand[0][0]:
#     split = input("Want to split??")
#     if split == 'yes':
#         hand = [dic[0][0]]
#         hand += (list(dic[0][1]))
# print(hand)


# rows = 5
# columns = 2
# board =[
#         0,  1,  2,  3,  4,
#         5,  6,  7,  8,  9,
#         10, 11, 12, 13, 14
#         ]

# adj = [-rows - 1, -rows, -rows + 1, -1, 1, rows - 1, rows, rows + 1]
# square = 7
# for i in adj:
#     print(square + i)


#[<minesweeper_functions.Tile object at 0x7fec9a80fd30>, <minesweeper_functions.Tile object at 0x7fec9a883d00>, <minesweeper_functions.Tile object at 0x7fec9a880280>, <minesweeper_functions.Tile object at 0x7fec9a8802e0>, <minesweeper_functions.Tile object at 0x7fec9a880340>, <minesweeper_functions.Tile object at 0x7fec9a8803a0>, <minesweeper_functions.Tile object at 0x7fec9a880400>, <minesweeper_functions.Tile object at 0x7fec9a880460>, <minesweeper_functions.Tile object at 0x7fec9a8804c0>, <minesweeper_functions.Tile object at 0x7fec9a880520>, <minesweeper_functions.Tile object at 0x7fec9a881180>, <minesweeper_functions.Tile object at 0x7fec9a8811e0>, <minesweeper_functions.Tile object at 0x7fec9a881240>, <minesweeper_functions.Tile object at 0x7fec9a8812a0>, <minesweeper_functions.Tile object at 0x7fec9a881300>, <minesweeper_functions.Tile object at 0x7fec9a881360>, <minesweeper_functions.Tile object at 0x7fec9a8813c0>, <minesweeper_functions.Tile object at 0x7fec9a881420>, <minesweeper_functions.Mine object at 0x7fec9a8816c0>, <minesweeper_functions.Tile object at 0x7fec9a8814e0>, <minesweeper_functions.Tile object at 0x7fec9a881540>, <minesweeper_functions.Tile object at 0x7fec9a8815a0>, <minesweeper_functions.Tile object at 0x7fec9a881600>, <minesweeper_functions.Tile object at 0x7fec9a881660>, <minesweeper_functions.Mine object at 0x7fec9a883100>, <minesweeper_functions.Mine object at 0x7fec9a881480>, <minesweeper_functions.Tile object at 0x7fec9a882f80>, <minesweeper_functions.Tile object at 0x7fec9a882fe0>, <minesweeper_functions.Tile object at 0x7fec9a883040>, <minesweeper_functions.Tile object at 0x7fec9a8830a0>, <minesweeper_functions.Mine object at 0x7fec9a883340>, <minesweeper_functions.Tile object at 0x7fec9a883160>, <minesweeper_functions.Tile object at 0x7fec9a8831c0>, <minesweeper_functions.Tile object at 0x7fec9a883220>, <minesweeper_functions.Tile object at 0x7fec9a8832b0>, <minesweeper_functions.Mine object at 0x7fec9a883e80>, <minesweeper_functions.Tile object at 0x7fec9a8833a0>, <minesweeper_functions.Tile object at 0x7fec9a883430>, <minesweeper_functions.Tile object at 0x7fec9a883490>, <minesweeper_functions.Tile object at 0x7fec9a8834f0>]

"""
a = {x: chr(x + ord('a')) for x in range(26)}
b = {num: num*num for num in range(1, 11)}
print(a)




















x = 7

x, x = 8, 9
print(x)

from termcolor import cprint, colored

L = [colored("Bonjour!",'red','on_green'),colored("Bonjour!",'red','on_white'),colored("Bonjour!",'red','on_yellow'),colored("Bonjour!",'red','on_cyan')]


cprint("Hello World!",'red','on_green')
output = ''
for i in L:
    output += i
"""










"""


import matplotlib.pyplot as plt
import numpy as np

x = list(i for i in range(-10,10))
y = list(i*i for i in range(-10,10))

plt.plot(x,y)
plt.show()



plt.style.use('_mpl-gallery')

# make data
x = np.linspace(0, 10, 100)
y = 4 + 2 * np.sin(2 * x)

# plot
fig, ax = plt.subplots()

ax.plot(x, y, linewidth=2.0)

ax.set(xlim=(0, 8), xticks=np.arange(1, 8),
       ylim=(0, 8), yticks=np.arange(1, 8))

plt.show()
"""




"""
lane = 'h'
if lane.isdigit():
    lane_list = ((int(lane) - 1) * 8 + x for x in range(8))
else:
    lane_list = ((ord(lane) - 97) + x * 8 for x in range(8))
print(next(lane_list))
print(next(lane_list))
print(next(lane_list))
print(next(lane_list))
print(next(lane_list))
print(next(lane_list))
print(next(lane_list))
print(next(lane_list))
print(next(lane_list))
print(next(lane_list))
print(next(lane_list))
print(next(lane_list))
print(next(lane_list))
"""















# chessBoard =    [
#                 rook('white'),knight('white'),bishop('white'),queen('white'),king('white'),bishop('white'),knight('white'),rook('white'),
#                 pawn('white'),pawn('white'),pawn('white'),pawn('white'),pawn('white'),pawn('white'),pawn('white'),pawn('white'),
#                 empty(),empty(),empty(),empty(),empty(),empty(),empty(),empty(),
#                 empty(),empty(),empty(),empty(),empty(),empty(),empty(),empty(),
#                 empty(),empty(),empty(),empty(),empty(),empty(),empty(),empty(),
#                 empty(),empty(),empty(),empty(),empty(),empty(),empty(),empty(),
#                 pawn('black'),pawn('black'),pawn('black'),pawn('black'),pawn('black'),pawn('black'),pawn('black'),pawn('black'),
#                 rook('black'),knight('black'),bishop('black'),queen('black'),king('black'),bishop('black'),knight('black'),rook('black')
#                 ]
