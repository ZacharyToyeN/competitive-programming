# https://dmoj.ca/problem/coci08c1p1
a,b,c=list(map(int, input().split()))
print(max(max(b-a, c-b)-1, 0))