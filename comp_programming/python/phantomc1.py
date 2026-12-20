# https://dmoj.ca/problem/phantomc1

# [n:=int(input()),p:=[1]*n,[[p[i]*(i*i<=n)and p.__setitem__(slice(i*i,n,i),[0]*(n//i-i+(n%i>0))),p[i-2]*i>3 and print(str(i-2)+((p[i]+p[i-4])*i>4)*'*')]for i in range(2,n)]]

# n = int(input())
# p = [1]*n
# for i in range(2,n):
#     if p[i]*(i*i<=n):
#         """ n//i-i+(n%i>0)
#          n//i-i+1(n%i<0)
#          n//i-i+1-0**(n%i) 
#          print(i,n,i*i,n//i-i+(n%i>0), len(p[i*i:n:i]))
#          """
#         p[i*i:n:i] = [0]*(n//i-i+(n%i>0))
#     if p[i-2]*i>3:
#         print(str(i-2)+((p[i]+p[i-4])*i>4)*'*')

# [n:=int(input()),p:=[1]*n,[p.__setitem__(j,0)for i in range(2,n)if p[i]*(i*i<=n)for j in range(i*i,n,i)],[print((str(i-2)+((p[i]or p[i-4]))*'*'))for i in range(2,n)if p[i-2]*(i>3)]]
[n:=int(input()),p:=[1]*n,[[(i*i<=n)*p[i]and[p.__setitem__(j,0)for j in range(i*i,n,i)]]for i in range(2,n)],[p[i]and print(str(i)+((p[i+2]+p[i-2])*i>2)*'*')for i in range(2,n)]]
# print(*[o:=[],n:=int(input()),p:=[1]*n,[[p[i]*(i*i<=n)and[p.__setitem__(j,0)for j in range(i*i,n,i)],p[i-2]*i>3 and o.append(str(i-2)+((p[i]+p[i-4])*i>4)*'*')]for i in range(2,n)],o][-1],sep="\n")

""" If else? more like AND!! """

# [n:=int(input()),p:=[1]*n,[[[p.__setitem__(j,0)for j in range(i*i,n,i)]if p[i]*(i*i<=n)else"",print(str(i-2)+((p[i]+p[i-4])*i>4)*'*')if p[i-2]*i>3 else""]for i in range(2,n)]]
""" Single loop! """

# n = int(input())
# p = [1]*n
# for i in range(2,n):
#     if p[i]*(i*i<=n):
#         for j in range(i*i,n,i):
#             p[j]=0
#     if p[i-2]*i>3:
#         print(str(i-2)+((p[i]or p[i-4]))*'*')

# n = int(input())
# p = [1]*n
# for i in range(2, n):
#     if p[i]:
#         for j in range(i*i, n,i):
#             p[j]=0
#     print((str(i-2)+((p[i]+p[i-4])*i>4)*'*')*p[i-2]*i>3)


# [n:=int(input()),p:=[1]*n,[p.__setitem__(j,0)for i in range(2,n)if p[i]*(i*i<=n)for j in range(i*i,n,i)],[print((str(i-2)+((p[i]+p[i-4])*i>4)*'*'))for i in range(2,n)if p[i-2]*(i>3)]]


# [r:=range,n:=int(input()),p:=[1]*n,[p.__setitem__(j,0)for i in r(2,int(n**.5)+1)if p[i]for j in r(i*i,n,i)],[print(str(i)+((p[i+2]+p[i-2])*i>2)*'*'*p[i]) for i in r(2,n)if p[i]]]
""" Updates
 Remove (n+3) -> n because never check over
 r:=range
 true & false -> 1 & 0
"""

# n = int(input())
# p = [True] * (n+3)
# for i in range(2, int(n**0.5)+1):
#     if p[i]:
#         for j in range(i*i, n,i):
#             p[j] = False

# for i in range(2, n):
#     if(p[i]):
#         print(str(i)+(p[i+2] or p[i-2] and i!=2)*'*')



