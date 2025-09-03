# Hope this ccc's S1 is this easy
# Why did I fail this?

word1 = [0 for i in range(26)]
word2 = [0 for i in range(26)]
stars = 0
for letter in input():
    word1[ord(letter) - ord('a')] += 1

for letter in input(): # word2
    if letter == '*':
        stars += 1
    else:
        word2[ord(letter) - ord('a')] += 1
br = False
for i in range(26):
    if word1[i] < word2[i]:
        br = True
        break
    word1[i] -= word2[i]

diff = sum(word1)

if br == True:
    diff = float('inf')
if diff == stars:
    print("A")
else:
    print("N")