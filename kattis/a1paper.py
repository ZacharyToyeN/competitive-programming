n = int(input())
a = list(map(int, input().split()))
need = 2
tape = 0
length = 2 ** (-3/4)

for x in a:
    tape += (need // 2) * length
    need = max(0, need - x) * 2

    if need == 0:
        break

    length /= 2 ** 0.5

if(need == 0): print(tape)
else: print("impossible")