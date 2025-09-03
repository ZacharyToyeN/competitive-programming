# https://dmoj.ca/problem/ccc12s2
import sys
input = sys.stdin.readline

roman = {'I':1,'V':5,'X':10,'L':50,'C':100,'D':500,'M':1000} # dict for converting roman to numerals
total = 0
aromatic = input()[:-1]
# i = the number, i+1 = the roman numeral
for i in range(0, len(aromatic), 2): # Always a number (1 digit max) letter pair
    val = int(aromatic[i]) * roman[aromatic[i+1]]
    if i+3 < len(aromatic): # +1 for the roman, then +2 for the NEXT roman
        if roman[aromatic[i+1]] < roman[aromatic[i+3]]:
            val *= -1
    total += val
print(total) 