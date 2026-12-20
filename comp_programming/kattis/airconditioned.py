n = int(input())
a = [list(map(int, input().split())) for _ in range(n)]
a.sort()
right = a[0][1]
ans = 1
for i in range(1, n):
    # print(right, a[i][0], i)
    if a[i][0] > right:
        ans += 1
        right = a[i][1]
        # print("New room on ",a[i])
    else:
        right = min(a[i][1], right)
print(ans)

# 123456780
# --
#   ---
#    ---
#       
#