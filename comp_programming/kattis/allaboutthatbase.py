# https://open.kattis.com/contests/i59dq2/problems/allaboutthatbase
# bf impl!

def toi(n):
    if(ord(n) >= ord('a') and ord(n) <= ord('z')): return ord(n)-ord('a')+10
    else: return int(n)

def toc(n):
    if(n==36): return "0"
    if n < 10: return str(n)
    else: return chr( ord('a')+n-10)

def tod(n, b):
    a = 0
    n=n[::-1]
    p=1
    for i in n:
        a += toi(i)*p
        p*=b
    return a

def tob(n, b):
    a = ""
    p = 1
    while(p < n): p*=b
    while(p):
        temp = toc(n//p)
        if not(not a and temp=="0"): a += temp
        n -= n//p * p
        p //= b
    return a

def tooLarge(n,b):
    for i in n:
        if(b > 1 and b <= toi(i)): 
            # print(i, b)
            return True
        if(b == 1 and i != "1"): return True
    return False

for _ in range(int(input())):
    arr = input().split()
    out = ""
    a=len(arr[0]);b=len(arr[2])
    if not (tooLarge(arr[0],1) or tooLarge(arr[0],1)):
        if(arr[1] == '+'): 
            if(a+b==len(arr[4])): out += "1"
        if(arr[1] == '-'): 
            if(a-b==len(arr[4])): out += "1"
        if(arr[1] == '/'): 
            if not (a/b).is_integer(): continue
            if(a//b==len(arr[4])): out += "1"
        if(arr[1] == '*'): 
            if(a*b==len(arr[4])): out += "1"

    for i in range(1,36):
        if(tooLarge(arr[0],i+1) or tooLarge(arr[0],i+1)): continue
        # print("valid",i,ar r)
        a = tod(arr[0],i+1);b = tod(arr[2],i+1)
        if(arr[1] == '+'): 
            if(tob(a+b,i+1)==arr[4]): out += toc(i+1)
        if(arr[1] == '-'): 
            if(tob(a-b,i+1)==arr[4]): out += toc(i+1)
        if(arr[1] == '/'): 
            if not (a/b).is_integer(): continue
            if(tob(a//b,i+1)==arr[4]): out += toc(i+1)
        if(arr[1] == '*'): 
            if(tob(a*b,i+1)==arr[4]): out += toc(i+1)
    if(out): print(out)
    else: print("invalid")
