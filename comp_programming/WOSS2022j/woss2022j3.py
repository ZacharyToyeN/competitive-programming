
decipher = {}

tot_strings = int(input())
for i in ['A','B','C','D','E']:
    row_input = input().split()
    for j in range(1,6):
        decipher[i + str(j)] = row_input[j - 1]


for i in range(tot_strings):
    output = ''
    encoded = input()
    while encoded:
        if len(encoded) >= 2:
            if encoded[0].isupper() and encoded[0].isalpha() and encoded[1].isnumeric():
                output += decipher[encoded[:2]]
                encoded = encoded[2:]
            else:
                output += encoded[0]
                encoded = encoded[1:]
        else:
            output += encoded[0]
            encoded = encoded[1:]
    print(output)

"""
4
q w a r t
y u i o p
e s d f g
h j k l x
c v b n m
E3B3D3C1
E2B3C3C1B4C5A3E5C1
C2A2C1A3A5C1A4
E3zB3D3C1
"""