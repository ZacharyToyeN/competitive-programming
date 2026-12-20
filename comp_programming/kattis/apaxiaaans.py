s = input()
ans = s[0]
last = s[0]
for i in range(1, len(s)):
    if s[i] == last: continue
    ans += s[i]
    last = s[i]
print(ans)