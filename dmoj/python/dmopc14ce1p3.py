# https://dmoj.ca/problem/dmopc14ce1p3
# Using an adjaceny list ? idk

# debugging old problems that i failed
import sys
"""
Average bond energies (kJ/mol):
C-H 413
C-C 346
C=C 615
"""

input = sys.stdin.readline
N = int(input())
M = int(input())
adj = [[] for i in range(N + 1)]
atom = [-1 for i in range(N + 1)] # 0 for hydrogen, 1 for carbon, -1 for unknown yet
output = ''
for i in range(M):
    x, y = map(int,input().split())
    adj[x].append(y)
    adj[y].append(x)
for c, i in enumerate(adj[1:], 1): # Must be 4 bonds (carbon) or 1 bond (Hydrogen)
    if len(i) == 4:
        atom[c] = 1
    elif len(i) == 1:
        atom[c] = 0
    else:
        output = "Impossible"
# Determine the energy of EVERY bond then divide by 2, because inputted every edge twice
energy = 0
for count, i in enumerate(adj):
    seen = []
    doubly_seen = []
    for j in i:
        if j not in seen:
            seen.append(j)
            if atom[j] == 1 and atom[count] == 1: # the atom is a carbon so add that bond energy
                energy += 346
            else: # It's a hydrogen so add that bond energy
                energy += 413
        elif j not in doubly_seen: # seen once
            doubly_seen.append(j)
            energy += 615 - 346 # Add energy to make it double bond
        else: # Triple bond
            output = "Impossible"


energy = int(energy / 2) # should always be a int
hydrogen = len([0 for i in atom if i == 0])
carbon = N - hydrogen

if output == "Impossible":
    print(output)
else:
    print(energy)
    # There is a better way to do this
    if carbon == 1:
        print(f"CH{hydrogen}")
    elif hydrogen == 1:
        print(f"C{carbon}H")
    elif carbon == 1 and hydrogen == 1:
        print(f"CH")
    else:
        print(f"C{carbon}H{hydrogen}")

"""
debugging old problems that i failed

6
6
1 2
5 2
3 2
3 4
6 3
2 3

"""