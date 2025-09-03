# https://dmoj.ca/problem/halloween14p4
# How did I get here?
# 100 000 means that I have at most NlogN? N^2 = 10^10 so that can't work
# Let's go for 50% ? 10p
# Not sure about dp applications but I see sorted + adjacency list
# Is that not NlogN ?
# Sort then if the anime hasn't been seen, make it and all connections "seen"
# then if it's already seen already skip it
# Sorted() NlogN + queue N + make adj array takes N
# NlogN, Maybe I can't do time complexity well but eh
# Probably I can't

# That's why it's dp. because you can see a more expensive anime to recommend a whole bunch at once
import sys
input = sys.stdin.readline

N = int(input())
times = list((c, time) for c, time in enumerate(map(int, input().split()))) # (index, time)
adj = [[] for i in range(N)]
connection = list(map(lambda x: int(x) - 1, input().split())) # Indexing reasons
for c, connect in enumerate(connection):
    adj[c].append(connect)
    adj[connect].append(c)
seen = [False for i in range(N)]
times = sorted(times, key=lambda x: x[1]) # Sort it based on time
total = 0
for index, time in times:
    if seen[index] == True: # Already seen/recommend
        continue
    total += time # Take the time to watch it
    seen[index] = True # Seen the anime
    for recommend in adj[index]: # Recommend it
        seen[recommend] = True
print(total)
