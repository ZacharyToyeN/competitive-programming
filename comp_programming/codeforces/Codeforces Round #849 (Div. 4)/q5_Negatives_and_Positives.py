# https://codeforces.com/contest/1791/problem/E

t = int(input())
for i in range(t):
    n = int(input())
    nums = list(map(int,input().split()))
    neg = 0
    for c, num in enumerate(nums):
        if num < 0:
            neg ^= 1 # XOR being useful
        nums[c] = abs(nums[c])
    if neg:
        print(sum(nums) - min(nums) * 2)
    else:
        print(sum(nums))