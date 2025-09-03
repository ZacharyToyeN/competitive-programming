output = ''
message = input("Message: ")
message = message[::-1]
for char in message:
    if ord(char) % 2 == 1:
        output = output + chr(ord(char)+1)
    elif ord(char) % 2 == 0:
        output = output + chr(ord(char)-1)
print(output)
