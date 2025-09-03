# https://dmoj.ca/problem/ccc22s2
same_num = int(input())
same = {}
for _ in range(same_num):
    ppl = input().split()
    same[ppl[0]] = ppl[1]
    same[ppl[1]] = ppl[0]

diff_num = int(input())
diff = {}
for _ in range(diff_num):
    ppl = input().split()
    diff[ppl[0]] = ppl[1]
    diff[ppl[1]] = ppl[0]

violations = 0
G = int(input())
for _ in range(G):
    group = input().split() # 3 ppl each
    for i in group:
        tsame = same.pop(i, None) # Temp same
        if tsame != None:
            temp = same.pop(tsame, None)
            if tsame not in group:
                violations += 1

        if i in diff:
            tdiff = diff.pop(i, None)
            if tdiff != None:
                temp = diff.pop(tdiff, None)
                if tdiff in group:
                    violations += 1
print(violations)
"""
3
A B
G L
J K
2
D F
D G
4
A C G
B D F
E H I
J K L
"""