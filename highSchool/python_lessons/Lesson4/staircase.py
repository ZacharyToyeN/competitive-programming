# there is a staircase that you can climb to the top of
# by either going one step at a time, or skipping a step and going by two at each step
# write a fucntion num_of_unique_climbs(num_of_steps) that returns the total distinct ways
# the staircase can be climbed if it has num_of_steps steps.




"""
# eg:
# n = 5    f(n) = 8
11111,1112,1121,1211,2111,122,212,221
------abcdefgh
------a cdef
------ab de gh
------abc efg
------abcd   h

# eg:
# n = 4    f(n) = 5
1111,112,121,211,22
------abcde
------a cd
------ab de
------abc

# n = 3   f(n) =

"""

def num_of_unique_climbs(steps):
    if steps < 3:
        return steps
    return num_of_unique_climbs(steps - 1) + num_of_unique_climbs(steps - 2)




def num_of_unique_climbs_dynamic_programming(steps):
    a = 1
    b = 2
    i = 2
    while i < steps:
        tmp = a
        a = b
        b += tmp
        i += 1
    return b


# print(num_of_unique_climbs(45)) # 1836311903

# print(num_of_unique_climbs(5))
print(num_of_unique_climbs_dynamic_programming(200))



