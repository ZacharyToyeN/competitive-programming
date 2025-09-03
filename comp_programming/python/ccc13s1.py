# https://dmoj.ca/problem/ccc13s1
# Should be easy
# Absolute garbage brute force solution though
n = int(input()) + 1
digits = set()
for i in str(n):
    digits.add(i)
while len(str(n)) > len(digits):
    n += 1
    digits = set()
    for i in str(n):
        digits.add(i)

print(n)