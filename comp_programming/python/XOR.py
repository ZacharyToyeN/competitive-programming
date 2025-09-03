# Testing Chat GPT
# Bloody hell it doesn't work
# Using associative and commutative properties
# It's possible to group the XORs. . . why can this be O(1)

# If s is even PATTERN
# s

# 1
# s + 3
# 0
# term 3 + 1
# REPEAT

# If s is odd PATTERN
# IF f is EVEN, ITS s ^ f
# every 4 terms (starting at 1) is s
# every 4 terms (starting at 3) is s - 1
# every 2 terms (starting at 2) is kinda random
def bruteXOR(s, f):
    result = s
    for i in range(s + 1, f + 1):
        # print(result)
        result ^= i
    return result

# OH WTF THERE IS PATTERN just print it
def mathXOR(s, f):
    if s % 2 == 1:
        if (f - s) % 4 == 3:
            return (s^f) - 1
        if (f - s) % 4 == 1:
            return s ^ f
        if (f - s) % 4 == 0:
            return s ^ f ^ (f - 1) + 1
        if (f - s) % 4 == 2:
            return s ^ f ^ (f - 1)

    if s % 2 == 0:
        if (f - s) % 4 == 3:
            return 0
        if (f - s) % 4 == 1:
            return 1
        if (f - s) % 4 == 0:
            return f
        if (f - s) % 4 == 2:
            return f + 1

T =  int(input())
for num in range(T):
    s, f = tuple(map(int, input().split()))
    print(mathXOR(s, f))


"""
60
1
63
0
64
1
67
0
68
1
71
0
72
1
75
0
76
1
79
0
80
1
83
0
84
1
87
0
88
1
"""