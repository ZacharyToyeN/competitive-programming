message = input("Message: ")
output = ""
for letter in message:
    output = output + chr(ord(letter)+1)
print(output)