message = input("Message: ")
output = ""
for letter in message:
    output = output + chr(ord(letter)-3)
print(output)