# https://dmoj.ca/problem/ccc15s2
import sys
input = sys.stdin.readline
J = int(input())
A = int(input())
# Pre allocating space for slight speed boost
j = [-1 for i in range(J)] # jerseys 1=s, 2=m, 3=l
total = 0
change = {'S': 1, 'M': 2, 'L': 3}
for i in range(J):
    j[i] = change[input()[0]] 
for i in range(A):
    size, num = input().split()
    size, num = change[size], int(num)
    num -= 1
    if num < J:
        if j[num] >= size:
            j[num] = 0
            total += 1

print(total)
"""
4
3
M
S
S
L
L 3
S 3
L 1

"""