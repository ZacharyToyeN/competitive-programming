from aocd import get_data
text = [i.split("\n") for i in get_data(session="53616c7465645f5f2bce1af682117c0ac1625ea687dd1e8225309ed67d0fd9a8aa2761414afa1b5819b2830b49e42d948ced9f2d9c805bc8c61eebaa64911991", day=6, year=2025).split("\n")]
# text = [
#     "123 328  51 64" ,
#  "45 64  387 23" ,
#   "6 98  215 314",
# "*   +   *   + ",
# ]
text = [text[i][0].split() for i in range(len(text))]
# print(text)
ans = 0
for i in range(len(text[0])):
    t = 0
    if text[len(text)-1][i] == "*": t = 1
    for j in range(len(text)-1):
        # print(text[j][i], end=" ")
        if text[len(text)-1][i] == "*": t *= int(text[j][i])
        else: t += int(text[j][i])
    # print(t)
    ans += t
    # print()
print(ans)
# print(len(text), len(text[4]))



text = [i.split("\n") for i in get_data(session="53616c7465645f5f2bce1af682117c0ac1625ea687dd1e8225309ed67d0fd9a8aa2761414afa1b5819b2830b49e42d948ced9f2d9c805bc8c61eebaa64911991", day=6, year=2025).split("\n")]
# text = [
#     "123 328  51 64 " ,
#     " 45 64  387 23 " ,
#     "  6 98  215 314",
#     "*   +   *   +  ",
# ]
text = [text[i][0] for i in range(len(text))]
# text = [text[i][j:j+4] for j in range(0, (len(text[i]), 4)) for i in range(len(text))]
lens = []
p = 0
for i in range(1,len(text[4])):
    if text[4][i] == " ": p += 1
    else:
        lens.append(p)
        p = 0
lens.append(p+1)
# print(lens)
# print(sum(lens))
data = []
for i in range(len(text)):
    t = 0
    for j in range(len(lens)):
        data.append(text[i][t:t+lens[j]])
        t+=lens[j]+1
print(text)
data = [list(data[i:i+1000]) for i in range(0,5000,1000)]
print(data)

ans=0
for i in range(len(data[0])):
    t=0
    if(data[-1][i].count("*")!=0): t=1
    # print("cnt",data[-1][i].count("*"))
    for j in range(lens[i]): 
        n=0
        # print(data)
        mult=-1
        for k in range(len(data)-2,-1,-1):
            # print(data[k][i],j,k,data[k][i][j])
            if(data[k][i][j]==" "): continue
            else: mult+=1
            n+= int(data[k][i][j])*10**mult
            # print(n)
        if(n==0): continue
        if(data[-1][i].count("*")!=0): t*=n
        else: t+=n
        print("final n", n,lens[i])
    print(t)
    ans+=t
print(ans)
print(data[0][-1],data[1][-1],data[2][-1],data[3][-1],data[4][-1])
# 51227940880 too low
# 87436959014 too low
# 7669802156452