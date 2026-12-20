# https://dmoj.ca/problem/ccc14s2

# https://dmoj.ca/problem/ds3
# ds3 brings pain, sure it's possible with like half brute force and half not.
#  This isn't ds3 because im dying inside

N = int(input()) # students
list1 = input().split()
list2 = input().split()
matched = {}
broken = False
for i in range(len(list1)):
    if list1[i] == list2[i]: # If there is a self partner.
        broken = True
        break
    matched[list1[i]] = list2[i] # add to matched

    if list2[i] in matched: # If list2[i] is in matched then that person has a partner
        if list1[i] != matched[list2[i]]: # If the partner isn't correct print bad
            broken = True
            break

if broken == True:
    print("bad")
else:
    print("good")

"""
4
Ada Alan Grace John
John Grace Alan Ada
"""