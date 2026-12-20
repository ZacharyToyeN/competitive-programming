# Back to it
import sys
sys.path.append('args\advent_of_code\2025\session.py')
from session import *
from aocd import get_data
text = [i.split("\n") for i in get_data(session=session, day=1, year=2025).split("\n")]
text = [text[i][0] for i in range(len(text))]
# print(text)

# text = ["L68","L30","R48","L5","R60","L55","L1","L99","R14","L82","R1000"]

ans = 0
l = 50
for i in range(len(text)):
    n = int(text[i][1:])
    if(text[i][0] == "L"):
        n *= -1
    l = (l + n + 100) % 100
    if(l == 0): ans += 1
print(ans)



ans = 0
l = 50
for i in range(len(text)):
    n = int(text[i][1:])
    ans += n//100
    if(text[i][0] == "L"):
        if(l==0): ans-=1
        n = (n//100)*(100)-n
    else:
        n = n-(n//100)*(100)
    l+=n
    if(l==0 and n != 0): 
        ans += 1
    while (l >= 100): 
        l -= 100
        ans += 1
    while (l < 0):
        l += 100
        ans += 1
print(ans)