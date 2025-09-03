# Codeforces is a lot harder. . .
T = int(input())
for i in range(T):
    N, M = tuple(map(int,input().split())) # n  =guest, m = tables
    pref_meal = list(map(int, input().split()))
    pref = {}
    for i in pref_meal:
        if i in pref:
            pref[i] += 1
        else:
            pref[i] = 1
    pref = sorted(pref.values(), reverse = True) # highest on top
    tables = sorted(list(map(int, input().split())), reverse = True)
    cnt = 0
    out = 0
    print("Pref",pref,"\nTables",tables)
    while cnt <= M - 1 and pref:
        print("Count", cnt)
        if pref[0] > tables[cnt]:
            print("Greater")
            out += (pref[0] - tables[cnt])
            pref[0] -= tables[cnt]

        elif pref[0] < tables[cnt]:
            print("Table Greater", pref, tables)
            tot = pref[0]
            out += pref[0]
            pref.pop(0)
            while tot <= tables[cnt] and tables[cnt] > 0 and pref: # Wrong table
                print("Wrong", tot, pref, tables)
                if tot + pref[-1] <= tables[cnt]:
                    tot += pref[-1]
                    tables[cnt] -= pref[-1]
                    pref.pop(-1)
                else: # Wrong table +
                    pref[-1] -= tables[cnt] - tot
                    tot = tables[cnt]
                    tables[cnt] = 0
        else: # equal
            print("Equal", pref[0], tables[cnt])
            out += pref[0]
            pref.pop(0)
        pref = sorted(pref, reverse = True) # Slow

        cnt += 1
    print(out)

"""
6
3 1
1 3 2
3

3 2
1 2 2
6 1

4 2
1 2 1 2
3 1

6 3
1 1 1 1 2 2
2 2 2

5 3
1 2 3 2 1
1 3 1

7 3
2 3 3 2 1 3 2
3 2 2

"""
