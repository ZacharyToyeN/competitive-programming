n = int(input())
vs = input().split()
vs = [0 if i == 'F' else 1 for i in vs ]
arr = input().split()
for i in range(len(arr)):
    if arr[i] >= 'A' and arr[i] <= 'Z': arr[i] = vs[ord(arr[i])-ord('A')]
arr = arr[::-1]


while(len(arr)!=1):
    # print(arr)
    r1=False
    for i in range(len(arr)):
        a=arr[i]
        b=arr[i+1]
        c=arr[i+2]
        if((b==0 or b==1) and (c==1 or c==0)):
            # print('hi',a,b,c,i)
            if(a=='*'):
                if(len(arr)>i+3): arr=arr[:i]+[b&c]+arr[i+3:]
                else: arr=arr[:i]+[b&c]
            elif(a=='+'):
                if(len(arr)>i+3): arr=arr[:i]+[b|c]+arr[i+3:]
                else: arr=arr[:i]+[b|c]
            r1=True
        elif(a=='-' and b==0 or b==1 ):
            if(len(arr)>i+2): arr=arr[:i]+[b^1]+arr[i+2:]
            else: arr=arr[:i]+b^1
            r1=True
        if r1: break
if(arr[0]==0): print('F')
else: print('T')



# n = int(input())
# truth = [1 if x == "T" else 0 for x in input().split()]
# circ = input().split()
# stack = []

# for c in circ:
#     if c == "*":
#         stack.append(stack.pop() & stack.pop())
#     elif c == "+":
#         stack.append(stack.pop() | stack.pop())
#     elif c == "-":
#         stack[-1] ^= 1
#     else:
#         stack.append(truth[ord(c) - 65])

# print("T" if stack[0] else "F")