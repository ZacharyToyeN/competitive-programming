word2 = "ABCDEFGHIJKLMNOPQRSTUVWXYZ 0123456789"
word1 = "N4FMOALE3KP52D1BQ6G7S80 RZCY9JXTHWUVI"
encryption = input("Enter a message: ")
decryption = ''
for i in encryption:
    if i in word1:
        index = word1.index(i)
        decryption = decryption + word2[index]
print(decryption)