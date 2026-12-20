m = input()
n=int(input())
arr = [input() for i in range(n)]
freq = [0]*26
for i in arr: freq[ord(i[0])-ord('a')] += 1

b="?"
for i in arr:
    if(i[0] == m[-1]):
        if(b=="?"): b=i
        # print((freq[ord(i[-1])-ord('a')],i[-1]))
        if(freq[ord(i[-1])-ord('a')] == 0 or freq[ord(i[-1])-ord('a')] == 1 and i[0]==i[-1]):
            b = i+"!"
            break
print(b)