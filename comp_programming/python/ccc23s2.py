# https://dmoj.ca/problem/ccc23s2
# 10:20 pm

N = int(input())
arr = [int(i) for i in input().split()]
best = [(int)(5e8 + 4) for i in range(N+1)]

# all mid points
for i in range(0, N):
    odd = 0
    for j in range(1, min(i+1,N-i)):
        odd += abs(arr[i - j] - arr[i + j])
        # print(f"Mid: {i} up to {j} is {odd}")
        best[j*2 + 1] = min(best[j*2 + 1], odd)

for i in range(0, N-1):
    even = abs(arr[i] - arr[i+1])
    best[2] = min(best[2], even)
    for j in range(1, min(i+1,N-i-1)):
        even += abs(arr[i-j] - arr[i + j + 1])
        best[j*2+2] = min(best[j*2+2], even)

print(0, end = " ")
for i in range(2, N+1):
    print(best[i], end = " ")
print()