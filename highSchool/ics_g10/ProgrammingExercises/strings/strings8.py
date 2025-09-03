output = ""
text = input("Text: ")
for char in text:
    print(ord(char), "\t", ord(char)+1, "\t", chr(ord(char)+1),sep="")
    output = output + chr(ord(char)+1)
print(output)