# Back to it
import sys
sys.path.append('args\advent_of_code\2025\session.py')
from session import *
from aocd import get_data
text = [i.split("\n") for i in get_data(session=session, day=1, year=2025).split("\n")]
text = [text[i][0] for i in range(len(text))]
# print(text)
