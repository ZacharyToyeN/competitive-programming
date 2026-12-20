# https://dmoj.ca/problem/nccc12s2
n = int(input())
arr = []
for i in range(n):
    arr.append(int(input()))
arr.sort()



# # 6 total numbers
# # Nvm there must be a pattern where a+b>c, b+c>a, . . ..
# # Ah man
# # Keep a qu, if num is greater than the bottom number pop it, and append new number
# # O(N*logN) because N numbers, and priority queue push takes O(logN)
# import sys
# import heapq as hq
# input = sys.stdin.readline
# t = int(input())
# pq = []
# if t < 6: # Not 2 triangles
#     for i in range(t): hq.heappush(pq, int(input()))
#     print(0)

# else: # 2 triangles
#     for i in range(6):
#         hq.heappush(pq, int(input())) # Highest 6 numbers
#     for i in range(t - 6):
#         n = int(input())
#         print("Bottom",pq[0])
#         if n > pq[0]:
#             hq.heappop(pq)
#             hq.heappush(pq, n)
#         print(pq)
# print(sum(pq))