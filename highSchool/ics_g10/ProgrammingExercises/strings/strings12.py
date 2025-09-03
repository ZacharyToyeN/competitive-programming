word1 = "ABCDEF"
word2 = "CEFABD"
letter = input("Letter: ")
if letter in word1:
    index = word1.index(letter)
    print(word2[index])