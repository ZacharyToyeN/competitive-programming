# https://cses.fi/problemset/task/1753

# easier than the first question
# Not sure how to work with strings in c++ 20, like does char even work for hashing?
# Rabin-Karp Algorithm
#   - Sliding window combiened with a polynomial hash

# A rolling polynomial hash
total = 0
string = input()
pattern = input()

x = 4575843
MOD = 1000000005721
curHash = 0
neededHash = 0

for i in range(len(pattern)):
    curHash += (ord(string[i]) * (x ** (len(pattern) - i-1))) % MOD
for i in range(len(pattern)):
    neededHash += (ord(pattern[i]) * (x ** (len(pattern) - i-1))) % MOD
if curHash == neededHash: total += 1

# print("The current Hash is", curHash, "Wanted hash ", neededHash)

for i in range(len(pattern), len(string)):
    # I swear I look away for 1 second and it becomes all math
    # print("The current Hash is", curHash, "Wanted hash ", neededHash)
    curHash = ((((curHash - (ord(string[i - len(pattern)]) * x ** (len(pattern)-1)) % MOD) * x) % MOD) + ord(string[i])) % MOD
    # print("New hash is ", curHash)
    if (curHash == neededHash): total += 1
    # print(total)

print(total)

'''
joeuljjo
jo

'''