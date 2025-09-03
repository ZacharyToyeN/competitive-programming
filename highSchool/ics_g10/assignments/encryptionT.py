# Teacher
message = input("message: ")
counter = 0
while counter < len(message) : 
    if counter % 2 == 0: 
        print(chr(ord(message[counter:counter + 1]) + 1))
    else:
        print(chr(ord(message[counter:counter + 1])-1))
    
    counter += 1
"""
output = ''
message = input("Message: ")
for char in message:
    print(char,ord(char))
    if ord(char) % 2 == 1:
        output = output + chr(ord(char)-1)
    elif ord(char) % 2 == 0:
        output = output + chr(ord(char)+1)
print(output)
"""