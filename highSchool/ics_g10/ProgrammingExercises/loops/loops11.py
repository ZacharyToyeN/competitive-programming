import random
output = ''
for i in range(10):
    output = output + str(random.randint(1,500)) + ', '
print(output[:len(output)-2])