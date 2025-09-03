# import sys
# input = sys.stdin.readline
# # Just going for the 5 points, not 15
# # Preprocessing I think
# # I swear there is some mathmatical algorthim that just solves it but I can't find it
# # Find all primes
# primes = [True if i%2 else False for i in range(10**5)]
# max = 316 # sqrt of 10**5
# for i in range(3, 317, 2):
#     if primes[i]:
#         counter = i*2
#         while counter < 10**5:
#             primes[counter] = False
#             counter += i
# for i in range(9): # single digits can't be a compsite number for some reason
#     primes[i] = True
# # could brute force fib but how do i know if
# num_numbers =  int(input())
# for i in range(num_numbers):
#     num = int(input())
#     if primes[num] == True:
#         print("NO")
#     else:
#         print("YES")





# ======================= #
""" From nccc12s1.py """
# ======================= #

import sys
from math import sqrt
input = sys.stdin.readline

fibs = [1, 1]
# fibs = [1, 1, 2, 3, 5, 8, 13, 21, 34, 55, 89, 144, 233, 377, 610, 987, 1597, 2584, 4181, 6765, 10946, 17711, 28657, 46368, 75025, 121393]
while fibs[-1] < int(1e5 + 1):
    fibs.append(fibs[-2] + fibs[-1])
new_fibs = []

for i in fibs: # composite numbers only
    for j in range(2, int(sqrt(i)+1)):
        if i%j == 0:
            new_fibs.append(i)
            break


for i in range(int(input())):
    n = int(input())
    if n in new_fibs:
        print("YES")
    else:
        print("NO")
