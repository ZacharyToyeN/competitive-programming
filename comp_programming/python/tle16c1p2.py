# https://dmoj.ca/problem/tle16c1p2
n = int(input())
arr = []

for i in range(n):
    arr.append(int(input()))
arr.sort()

med = arr[len(arr)//2]
if(len(arr)%2==0): med = (arr[len(arr)//2]+arr[len(arr)//2+1])/2
mean = sum(arr)/len(arr)
median = dict()
t = 0
for i in arr:
    if i in median:
        median[i] += 1
    else:
        median[i] = 1
b = 0
v = 0
for i in median:
    if(median[i] > b):
        b = median[i]
        v = i
    elif(median[i] == b):
        # print(median[i], i)
        v = -1
if v == -1: v = mean
    
bb = min(v, mean, med)
# print("look",v,mean,med)
tot = 0
for i in arr:
    if i <= bb:
        tot+=1
print(tot)
