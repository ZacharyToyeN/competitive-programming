from aocd import get_data
import sys
sys.path.append('args\advent_of_code\2025\session.py')
from session import session
text = get_data(session=session, day=2, year=2025).split(",")
text = '11-22,95-115,998-1012,1188511880-1188511890,222220-222224,1698522-1698528,446443-446449,38593856-38593862,565653-565659,824824821-824824827,2121212118-2121212124'.split(",")
text = [text[i].split("-") for i in range(len(text))]

print(text)

ans = 0
ans2 = 0
for i in range(len(text)):
    # print(text[i])
    for j in range(int(text[i][0]), int(text[i][1])+1):
        # print(j, str(j)[0:len(str(j))//2], str(j)[len(str(j))//2:])
        good = False
        for k in range(1, len(str(j))):
            if(len(str(j)) % k != 0): continue
            # print("here")
            tester = True
            for l in range(k):
                if(str(j)[0:len(str(j))//k] != str(j)[(len(str(j))//k)*l:(l+1)*(len(str(j))//k)]):
                    tester = False
                    print("subwin", j, len(str(j)), text[i])
            if tester:
                good = True
        if good:
            ans2 += j
            print("win", j,len(str(j)),text[i])
            # print(l)
            continue

        if(len(str(j)) % 2 == 1): continue
        if str(j)[0:len(str(j))//2] == str(j)[len(str(j))//2:]:
            ans += j
            # print(text[i][0], text[i][1], j)
print(ans)
print(ans2)
# 22176419843 too high