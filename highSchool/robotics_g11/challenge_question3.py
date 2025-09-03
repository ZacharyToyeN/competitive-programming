# Using bitwise operators only, determine if x and y are equal if they are print 0 if not print 1
#============================================
#|                                          |
#|           Challenge Question 3           |
#|         System's Programming (11)        |
#|             By Tai and Zach              |
#|                                          |
#============================================

# Works up to 4096, but is extendable
# Testing function included, without repeats.

import time
def equal(x: int,y: int) -> int:
    # for i in range(12):
    #     print(bin(((((x>>i) ^ (y>>i)) & 1)^ 1)))
    return(
        (((x ^ y) & 1)^ 1) &
        ((((x>>1) ^ (y>>1)) & 1)^ 1) &
        ((((x>>2) ^ (y>>2)) & 1)^ 1) &
        ((((x>>3) ^ (y>>3)) & 1)^ 1) &
        ((((x>>4) ^ (y>>4)) & 1)^ 1) &
        ((((x>>5) ^ (y>>5)) & 1)^ 1) &
        ((((x>>6) ^ (y>>6)) & 1)^ 1) &
        ((((x>>7) ^ (y>>7)) & 1)^ 1) &
        ((((x>>8) ^ (y>>8)) & 1)^ 1) &
        ((((x>>9) ^ (y>>9)) & 1)^ 1) &
        ((((x>>10) ^ (y>>10)) & 1)^ 1) &
        ((((x>>11) ^ (y>>11)) & 1)^ 1) &
        ((((x>>12) ^ (y>>12)) & 1)^ 1)
)^ 1

# Less characters so it's "optimized"
# Techinically there are less operations so the constant factor is lower therfor it's more optimized
def equal1(x: int,y: int) -> int:
    # for i in range(12):
    #     print(bin(((((x>>i) ^ (y>>i)) & 1)^ 1)))
    return(
        ((x ^ y) & 1) |
        (((x ^ y)>>1) & 1) |
        (((x ^ y)>>2) & 1) |
        (((x ^ y)>>3) & 1) |
        (((x ^ y)>>4) & 1) |
        (((x ^ y)>>5) & 1) |
        (((x ^ y)>>6) & 1) |
        (((x ^ y)>>7) & 1) |
        (((x ^ y)>>8) & 1) |
        (((x ^ y)>>9) & 1) |
        (((x ^ y)>>10) & 1) |
        (((x ^ y)>>11) & 1) |
        (((x ^ y)>>12) & 1)
)
# Tai
def equal2(x, y: int)-> int:

    #i wanted to do it in rust but zach doesnt know it so this is how we check its a u8 (python just has int D:)
    if x > 4095 or y > 4095:
      raise ValueError("Value too large")

    return ((x ^ y) & 1 | ( x >> 1 ^ y >> 1) & 1 | ( x >> 2 ^ y >> 2) & 1 | (x >> 3 ^ y >> 3) & 1 | (x >> 4 ^ y >> 4) & 1 | (x >> 5 ^ y >> 5) & 1 | (x >> 6 ^ y >> 6) & 1 | (x >> 7 ^ y >> 7) & 1 | (x >> 8 ^ y >> 8) & 1 | (x >> 9 ^ y >> 9) & 1 | (x >> 10 ^ y >> 10) & 1 | (x >> 11 ^ y >> 11) & 1 | (x >> 12 ^ y >> 12))

def equal3(x, y):
    return  ((x ^ y) | (x ^ y)>>1 | ((x ^ y)>>2) | ((x ^ y)>>3)  | ((x ^ y)>>4)  | ((x ^ y)>>5)  | ((x ^ y)>>6)  | ((x ^ y)>>7)  | ((x ^ y)>>8)  | ((x ^ y)>>9)  | ((x ^ y)>>10) | ((x ^ y)>>11) | ((x ^ y)>>12)) & 1
# Testing function, max is the max interger that it will test to, and func is the function
def test(max: int, func) -> bool:
    res = True
    for i in range(max):
        for j in range(i, max):
            result = func(i, j)
            if i == j and result != 0:
                print("Wrong equals: \t", i, j)
                res = False
            if i != j and result != 1:
                print("Wrong difference:\t ", i, j)
                res = False
    if res == True:
        print(f"AC x{sum(list(range(max)))}")
    return res



# print(equal1(1048574,1048576))
# print(equal1(1048576,1048576)) # 2^20
print("Testing Tai's function")
start_time = time.time()
test(4096, equal2)
print(f"--- {(time.time() - start_time)} seconds ---\n")

print("Testing Tai's function slightly optimized")
start_time = time.time()
test(4096, equal1)
print(f"--- {(time.time() - start_time)} seconds ---\n")

print("Testing Tai's function even more optimized")
start_time = time.time()
test(4096, equal3)
print(f"--- {(time.time() - start_time)} seconds ---\n")

print("Testing Zach's function")
start_time = time.time()
test(4096, equal)
print(f"--- {(time.time() - start_time)} seconds ---\n")