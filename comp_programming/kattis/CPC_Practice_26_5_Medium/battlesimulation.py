# https://open.kattis.com/contests/cxybgo/problems/battlesimulation
s = input()
r=b=l=0
out = []
i=0
ctr = {'R': 'S', 'B': 'K', 'L': 'H'}
cd = 0
while i < len(s):
    if(i < len(s)+2 and set(s[i:i+3]) == {'R','B','L'}):
        out.append("C")
        i+=3
    else:
        out.append(ctr[s[i]])
        i+=1
print(''.join(out))



# BLBLBLRLBLBR
# ||||C  ||C
# BLRRLBBRLRLBLRB
# CCCCC