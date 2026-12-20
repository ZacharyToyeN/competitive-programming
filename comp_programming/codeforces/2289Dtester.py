import random
t=[]
inputs = [10, 9, -18, 29, -31, 5,-4,1]
print("inputs sum:",sum(inputs))
# inputs = [5, -3, -2, 4]
MN = len(inputs)
for i in range(MN):
    a = [0]*MN
    a[i] = inputs[i]
    t.append(a)
key = random.randrange(1, MN)
mi = MN+10
ma = 0
fmin = True; fmax=True
passed = 0
# for r in range(100000):
#     for i in range(len(t[key])):
#         t[key-1][i] += t[key][i]
#         if(key != len(t)-1): t[key+1][i] += t[key][i]
#         t[key][i] *= -1
#     # key += 1
#     # if(key == 4): key = 1
#     key = random.randrange(1, MN)
#     # print("Round",r,":",t, sum(sum(i) for i in t))
#     s=sum(sum(i) for i in t)
#     ma = max(ma, s)
#     mi = min(mi, s)
#     # if fmin and s==1:
#     #     fmin=False
#     #     print("MINI", t)
#     # if fmax and s==MN and r>100:
#     #     fmax=False
#     #     print("MAXI",t)
#     passes = True
#     for i in t: 
#         if(sum(i)<0): 
#             passes = False
#     if(passes): 
#         passed += 1
#         print("passed", t)
# print("min:",mi,"max:",ma,"passed:",passed)

steps=0
print("t",[sum(i) for i in t])
for r in range(100000):
    fneg = -1
    for i in range(1,MN):
        if(sum(t[i])<0):
            fneg = i
            for i in range(len(t[fneg])):
                t[fneg-1][i] += t[fneg][i]
                if(fneg != len(t)-1): t[fneg+1][i] += t[fneg][i]
                t[fneg][i] *= -1
            steps+=1
    print("R",r,"t",[sum(i) for i in t])
    if(fneg==-1 and sum(t[0])>=0):
        print("steps",steps,"works",t)
        break
    
    