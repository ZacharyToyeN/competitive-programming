# https://dmoj.ca/problem/ccc17s3
# Is it math? or an observation

# Thinking too much
import sys
input = sys.stdin.readline
N = int(input())
count = [0 for i in range(2005)] # <= 2000
board = [0 for i in range(4010)] # extra just incase
for i in list(map(int, input().split())): # count sort?
    count[i] += 1

for i in range(0, 2001):
    for j in range(i, 2001):
        if i != j:
            board[i + j] += min(count[i],count[j]) # cant make boards
        else:
            board[i * 2] += count[i] >> 1 # because equal div by 2 to make, wow bitshift
print(max(board), board.count(max(board)))
