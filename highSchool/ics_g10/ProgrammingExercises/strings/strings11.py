counter = 1
word = input("Word: ")
letter = input("Letter: ")
for i in word:
    if i == letter:
        print(counter)
        break
    elif counter == len(word)-1:
        print("0")
        break
    counter = counter + 1