z=list(map(int, input().split()))
c= list(input())
z=  sorted(z)
if(c[0] == 'A'): print(z[0], end=" ")
if(c[0] == 'B'): print(z[1], end=" ")
if(c[0] == 'C'): print(z[2], end=" ")

if(c[1] == 'A'): print(z[0], end=" ")
if(c[1] == 'B'): print(z[1], end=" ")
if(c[1] == 'C'): print(z[2], end=" ")


if(c[2] == 'A'): print(z[0])
if(c[2] == 'B'): print(z[1])
if(c[2] == 'C'): print(z[2])
