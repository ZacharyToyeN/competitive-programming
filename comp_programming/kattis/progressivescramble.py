# https://open.kattis.com/contests/i59dq2/problems/progressivescramble

def toc(v):
    if(v): return chr(ord('a')+v-1)
    else: return ' '

def tov(v):
    if(v==' '): return 0
    else: return ord(v)-ord('a')+1

for _ in range(int(input())):
    a = input().split(' ')
    m = a[0]
    s = ' '.join(a[1:])
    if m == 'e':
        ans = ""
        tot = 0
        for i in s:
            if(i!=' '): tot += ord(i)-ord('a')+1
            ans += toc(tot % 27)
    else:
        ans = ""
        tot = 0
        for i in s:
            # print(i, toc((tov(i)+tot) % 27), tot)
            ans += toc((tov(i)+tot) % 27)
            # print("updated tot using :",ans[-1], tov(ans[-1]),tot)
            tot -= tov(ans[-1])
            # print("2updated tot using :",ans[-1], tov(ans[-1]),tot)
            # if(tot < 0): tot += 27
    print(ans)

"""
1
d mkk in


2 
e my ppp
d mkk pe


"""