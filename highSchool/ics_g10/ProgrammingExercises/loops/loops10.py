output = ''
factorize = int(input("Enter an integer between 1 and 100 "))
for i in range(factorize):
    if factorize % (i+1) == 0:
        output = output + str(i+1) + ", "
print('The factors of', factorize, 'are',output[:len(output)-2])