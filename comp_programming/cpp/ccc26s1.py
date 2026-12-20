import math
a= int(input())
b= int(input())
k= int(input())
t = int(input())
d = abs(b-a)
f = math.floor(d/k)+d%k
s = math.floor(d/k)+1+(k-d%k) # there is no way this is not optimial min(f,s)
b = math.floor(d/k)+d%k
c = math.floor(d/k)-1+k+d%k # back 1


if(d%k==0): s=d//k+2
if(t==1):print(min(f,s,c))
else: print(max(f,s))