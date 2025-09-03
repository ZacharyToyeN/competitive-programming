total = 0
counter = 0
while True:
    word = input("Word:  ")
    if word == 'zzz':
        break
    total += len(word)
    counter += 1
print("Average word length is",total/counter)
