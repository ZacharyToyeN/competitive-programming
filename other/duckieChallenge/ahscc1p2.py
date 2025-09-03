# Duckie Challenge
n, m = list(map(int, input().split()))

if(n == 1 and m == 1): print(1)
elif(n==1 or m == 1): print(2)
else: print(4)

if m == 1:
    for i in range(n):
        print(1+(i%2==1))
else:
    for i in range(n):
        for j in range(m):
            print(1+(j%2==1)+2*(i%2==1),end=" ")
        print()



# 1 2 1 2 1 2 1
# 3 4 3 4 3 4 3
# 1 2 1 2 1 2 1
# 3 4 3 4 3 4 3
# 1 2 1 2 1 2 1

