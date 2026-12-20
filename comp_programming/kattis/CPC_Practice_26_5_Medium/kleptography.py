n, m = list(map(int, input().split()))
c = input()
l = input()
def o(a): return ord(a)-ord('a')
ks = [0]*n
ofs = m-n
for i in range(n):
    print(ofs+i)
    ks[i] = (o(l[ofs+i])-o(c[i]) + 26) % 26
a=""
l = l[::-1]
for i in range(m):
    a += chr((o(l[i])-ks[i%n]+26)%26+ord('a'))
print(a)