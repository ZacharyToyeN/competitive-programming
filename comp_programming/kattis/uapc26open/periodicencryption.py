n, k = list(map(int, input().split()))
s = input()
ans = ""
place = 0
for i in range(n):
    place += k-1
    while(place >= len(s)): place = place - len(s)
    ans += s[place]
    if(place != len(s)-1): s = s[:place] + s[place+1:]
    else: s = s[:place]
print(ans)