output = ''
english = input("Enter a string ")
vowels = [ord('a'),ord('e'),ord('i'),ord('o'),ord('u')]
for char in english:
    character = ord(char.lower())
    if char == 'a' or char == 'e' or char == 'i' or char == 'o' or char == 'u' or char == ' ':
        output = output + char
    elif 97 <= character <= 122:
        lowest = 100
        nextVowel = ''
        for vowel in vowels:
            if lowest > abs(character - vowel):
                lowest = abs(character - vowel)
                nextVowel = chr(vowel)
        if character+1 in vowels:
            nextChar = chr(character+2)
        else:
            nextChar = chr(character+1)
        output = output + chr(character) + nextVowel + nextChar
print(output)