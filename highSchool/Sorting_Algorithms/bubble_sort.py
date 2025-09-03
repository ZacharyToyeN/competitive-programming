import random
# Time complexity is O(n^2)
# Space is O(1)
# i see
random_numbers = list(random.randint(1,100) for i in range(100))

def bubble_sort(numbers):
    for i in range(len(numbers)):
        for j in range(len(numbers)-1):
            #ok ok
            if numbers[i] < numbers[j]:
                #holding = numbers[i]
                #numbers[i] = numbers[j]
                #numbers[j] = holding
                numbers[i],numbers[j] = numbers[j],numbers[i] # works!

    return numbers


print(random_numbers)
print(bubble_sort(random_numbers))